#!/usr/bin/env python3
"""Checks of how tools/image.py follows a %hi through the registers. Prints "IMAGE TEST OK" or what is wrong.

  test_image.py        a small function per form of branch, then the place in the main program that showed it
"""
import importlib
import os
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image  # noqa: E402

LUI, ADDIU, LOAD = 0x3C030045, 0x24030001, 0x8C620010          # lui $v1, 0x45; addiu $v1, $zero, 1; lw $v0, 0x10($v1)
BC1 = 0x45000000
LIKELY = {"beql": 0x50400000, "bnel": 0x54400000, "blezl": 0x58400000, "bgtzl": 0x5C400000, "bltzl": 0x04420000,
          "bgezl": 0x04430000, "bltzall": 0x04520000, "bgezall": 0x04530000, "bc1fl": BC1 | 2 << 16, "bc1tl": BC1 | 3 << 16}
PLAIN = {"beq": 0x10400000, "bne": 0x14400000, "blez": 0x18400000, "bgtz": 0x1C400000, "bltz": 0x04400000,
         "bgez": 0x04410000, "bc1f": BC1, "bc1t": BC1 | 1 << 16}


class Code:
    """Words at address 0, as much of an Image as the walk needs."""
    def __init__(self, words):
        self.words = words

    def word(self, a):
        return self.words[a // 4]

    def bases(self, passes=1):
        """{address of a load: address of the lui its base register comes from, or None}"""
        out = {}

        def visit(a, w, regs):
            if w >> 26 == 15:
                return a
            if w >> 26 == 35:
                out[a] = regs.get((w >> 21) & 31)
            return None
        back = {}
        for _ in range(passes):
            image.Image._walk_regs(self, 0, 4 * len(self.words), visit, back)
        return out


def main():
    bad = []

    def check(what, got, want):
        if got != want:
            bad.append("%s: %s, expected %s" % (what, got, want))

    # 0 branch to 0x14; 4 slot; 8 load; 0xC, 0x10 nop; 0x14 load
    for name, w in LIKELY.items():
        check("%s is likely" % name, image.is_likely(w | 4), True)
        check("%s, lui in the slot" % name, Code([w | 4, LUI, LOAD, 0, 0, LOAD]).bases(), {8: None, 0x14: 4})
        check("%s, the slot over an older lui" % name, Code([LUI, w | 4, LUI, LOAD, image.JR_RA, 0, LOAD]).bases(), {0xC: 0, 0x18: 8})
        check("%s, a slot that ends an older lui" % name, Code([LUI, w | 4, ADDIU, LOAD, image.JR_RA, 0, LOAD]).bases(), {0xC: 0, 0x18: None})
        check("%s backwards" % name, Code([0, w | 0xFFFE, LUI, LOAD]).bases(), {0xC: None})
    for name, w in PLAIN.items():
        check("%s is likely" % name, image.is_likely(w | 4), False)
        check("%s, lui in the slot" % name, Code([w | 4, LUI, LOAD, 0, 0, LOAD]).bases(), {8: 4, 0x14: 4})
    check("beql of a register with itself", Code([0x50000004, LUI, LOAD, 0, 0, LOAD]).bases(), {8: None, 0x14: 4})
    # 0 b to the test at 0x14; 8 padding; 0xC load, the body; 0x14 lui; 0x18 bnez back to 0xC: only the test leads to the body
    loop = [0x10000004, 0, 0, LOAD, 0, LUI, 0x1440FFFC, 0, LOAD]
    check("a loop entered at its test, one pass", Code(loop).bases(), {0xC: None, 0x20: 0x14})
    check("a loop entered at its test", Code(loop).bases(2), {0xC: 0x14, 0x20: 0x14})
    check("a loop entered from above", Code([ADDIU, 0, 0] + loop[3:]).bases(2), {0xC: None, 0x20: 0x14})
    # 0 lui; 4 the loop's head; 0x10 branch back to 4 with a second lui in its slot (0x14)
    def slot(body, branch=0x1440FFFC, first=LUI):
        """Target of the lui in the slot, when the uses in the body have the address that the lui in front gives."""
        c = Code([first] + body + [branch, LUI, LOAD])
        high = (first & 0xFFFF) << 16
        return image.Image._slot_target(c, 0x14, lambda x, v: v == high + (c.word(x) & 0xFFFF))
    call, back = 0x0C000100, 0x1000FFFC
    check("lui in the slot of a branch back", slot([LOAD, 0, 0]), 0x450010)
    check("the same, likely", slot([LOAD, 0, 0], 0x5440FFFC), 0x450010)
    check("the same, always taken", slot([LOAD, 0, 0], back), 0x450010)
    check("another address in front of the loop", slot([LOAD, 0, 0], first=LUI + 1), None)
    check("register written before its use", slot([ADDIU, LOAD, 0]), None)
    check("register lost in a call", slot([call, 0, LOAD]), None)
    check("used in the slot of a call", slot([call, LOAD, 0]), 0x450010)
    # where functions begin and end, in the game
    main_, r043 = image.load("main"), image.load("r043")
    check("a call in the middle of a function does not end it", (r043.func("R043Init__Fv").size, r043.func(0x1B4)), (0x44, None))
    check("no function begins in the slot of a jr", (main_.func(0x293120).size, main_.func(0x293128)), (12, None))
    check("use behind a jump", slot([0x10000004, 0, LOAD]), None)
    check("use only in the slot of a likely branch", slot([0x50400004, LOAD, 0]), None)
    check("use behind a likely branch", slot([0x50400004, 0, LOAD]), 0x450010)
    check("no use", slot([0, 0, 0]), None)
    check("a branch forwards", slot([LOAD, 0, 0], 0x14400004), None)
    # functions without any reference behind the last one that has some, at a multiple of 0x80
    ends = [(n, image.load(n)) for n in ("r001", "r400", "r406", "r507")]
    check("code to the end of the last template", [hex(m.sections[".text"][1]) for _, m in ends], ["0x1cc8", "0x5c8", "0xa48", "0x13e8"])
    check("no function's name in the data", [s.name for n in image.names() if n != "main" for m in [image.load(n)] for s in m.symbols
                                             if "lexicographical" in s.name and not m.func(s.addr)], [])
    # the templates of the library in the source: compared, and a wrong one is no match
    t = importlib.import_module("try")
    three = "__lexicographical_compare_3way__H2ZPCScZPCSc_X01X01X11X11_i"
    with open("include/stl_algobase.h", encoding="utf-8") as f:
        text = f.read()
    for what, new, want in (("the templates of the library", text, 6), ("a wrong template", text.replace("*first1 < *first2", "*first1 <= *first2"), 4)):
        with tempfile.TemporaryDirectory(dir="build") as d:
            p = os.path.join(d, "r400.cpp")
            with open("src/modules/r400.cpp", encoding="utf-8") as f, open(p, "w", encoding="utf-8") as g:
                g.write(f.read().replace("#include <stl_algobase.h>\n", new))
            flags = " ".join(t.cc.settings("src/modules/r400.cpp", image="r400")[2]["cflags"])
            res = t.evaluate(p, [], "r400", every=True, home="src/modules/r400.cpp", flags=flags)[1]
        check(what, (len(res), sum(r.match for r in res), three in [r.name for r in res]), (6, want, True))
    print("\n".join(bad + ["IMAGE TEST FAILED" if bad else "IMAGE TEST OK"]))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
