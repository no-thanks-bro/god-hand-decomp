#!/usr/bin/env python3
"""Tests of tools/link.py: tools/dk.sh python3 tools/test_link.py       (the names, places and addresses are the game's)"""
import contextlib
import glob
import importlib
import io
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import link  # noqa: E402
import objcmp  # noqa: E402

AS = "mips-ps2-decompals-as -EL -march=r5900 -mabi=eabi -G0 -no-pad-sections".split()


def main():
    bad = 0

    def check(what, ok, note=""):
        nonlocal bad
        bad += not ok
        print("%s %s%s" % ("ok  " if ok else "FAIL", what, "" if ok else ": %s" % (note,)))

    org = objcmp.Original("main")
    # a named function of the game that calls one with a name, for a call whose target the source calls by another name
    caller, at, target = next((f, a - f.addr, r[1]) for f in org.img.funcs if f.named and f.name in org.addr
                              for a, r in sorted(org.img.reloc_at.items()) if f.addr <= a < f.addr + f.size and r[0] == 2 and r[1] in org.at)
    free = next(f for f in org.img.funcs if not f.named and f.addr not in org.at)
    with tempfile.TemporaryDirectory() as d:
        def obj(name, text):
            s, o = os.path.join(d, name + ".s"), os.path.join(d, name + ".o")
            with open(s, "w") as f:
                f.write(text)
            subprocess.run(AS + [s, "-o", o], check=True)
            return o

        def function(name, body):
            return ".globl %s\n.type %s, @function\n%s:\n%s\n.size %s, . - %s\n" % (name, name, name, body, name, name)

        def run(objs, script):
            p = os.path.join(d, "x.ld")
            with open(p, "w") as f:
                f.write(script)
            say = io.StringIO()
            out = os.path.join(d, "x.elf")
            if os.path.exists(out):
                os.remove(out)
            with contextlib.redirect_stdout(say):
                rc = link.main(["-T", p, "-Map", os.path.join(d, "x.map"), "-o", out] + objs)
            return rc, say.getvalue(), os.path.exists(out)

        nops = "nop\n" * (at // 4)
        a = obj("a", ".text\n" + function(caller.name, nops + "jal wrongName__Fi\nnop") +
                function("second__Fv", "jal func_%08X\nnop\nlui $2, %%hi(nobody)\nlw $2, %%lo(nobody)($2)" % free.addr) +
                '.data\n.word onlyInData__Fv\n.section .comment2, ""\n.word notLoaded\n')
        b = obj("b", ".text\n" + function("wrongName__Fi", "nop") + function("func_%08X" % free.addr, "nop"))
        part = "SECTIONS { .text 0x100000 : { %s } %s /DISCARD/ : { *(*) } }"
        text, data = "%s(.text)" % a, ".data 0x200000 : { %s(.data) }" % a
        rc, say, there = run([a, b], 'PROVIDE("nobody" = 0x10);\n' + part % (text + " %s(.text)" % b, ""))
        check("a good link passes, a section that is left out does not count", rc == 0 and there, say)
        rc, say, _ = run([a, b], 'nobody = 0x10;\n' + part % (text + " %s(.text)" % b, data))
        check("a name that only a table uses", rc and re.search(r"onlyInData__Fv: nobody defines it. Used by \S+a\.o \(data\)", say) and "notLoaded:" not in say, say)
        rc, say, _ = run([a], part % (text, ""))
        lost = re.findall(r"^(\S+): nobody defines it", say, re.M)
        check("every missing name is named, and no other", rc and sorted(lost) == sorted(["wrongName__Fi", "nobody", "func_%08X" % free.addr]), say)
        check("the user is named", "a.o (%s)" % caller.name in say, say)
        check("the name that the game has at this place", "main:0x%x is called %s: use this name" % (target, org.at[target]) in say, say)
        check("the line for a place without a name", "config/symbols/%s.csv: main,0x%x,NAME,ours" % (link.unit_of(free.addr), free.addr) in say, say)
        rc, say, _ = run([a, b], 'nobody = 0x10;\n' + part % (text + " %s(.text)" % b, "") + " nonsense {")
        check("another error stays an error, with the linker's words", rc and "every name is defined" in say and "syntax error" in say, say)
    u = [link.Use("src/x.cpp", None, 0, objcmp.Ref(2, "x", 0, None))]
    say = "\n".join(link.explain("newName__Fv", u, org, free.addr))
    check("the line to add", "add to config/symbols/%s.csv: main,0x%x,newName__Fv,ours" % (link.unit_of(free.addr), free.addr) in say, say)
    # tools/try.py: a file of the program with one name spelled wrongly
    src = next(s for s in sorted(glob.glob("src/*.cpp")) if "Adjust_theta(" in open(s, encoding="utf-8").read())
    t = importlib.import_module("try")
    with open(src, encoding="utf-8") as f:
        text = f.read()
    for what, new in (("tools/try.py is silent about a good file", text), ("tools/try.py names it", re.sub(r"\bAdjust_theta\(", "AdjustTheta(", text))):
        with tempfile.TemporaryDirectory(dir="build") as d:
            p = os.path.join(d, os.path.basename(src))
            with open(p, "w", encoding="utf-8") as f:
                f.write("float AdjustTheta(float a);\n" * (new is not text) + new)
            links = []
            r = t.evaluate(p, [], "main", every=True, home=src, add="-Isrc", flags=" ".join(t.cc.settings(src)[2]["cflags"]), links=links)[1]
        say = "\n".join(links)
        check(what, r and (not links if new is text else "AdjustTheta__Ff: nobody defines it" in say and "is called Adjust_theta__Ff: use this name" in say),
              (len(r), say))
    print("test_link: %s" % ("OK" if not bad else "%d wrong" % bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
