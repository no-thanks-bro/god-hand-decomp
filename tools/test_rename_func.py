#!/usr/bin/env python3
"""Tests of tools/rename_func.py and of the static names of tools/given.py: tools/dk.sh python3 tools/test_rename_func.py"""
import os
import sys
import tempfile
import types

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import given  # noqa: E402
import rename_func as R  # noqa: E402

bad = 0
HEAD = "image,addr,name,from\n"
FILES = {
    "config/symbols.csv": HEAD + "main,0x100,run__4cFoo,types\n",
    "config/symbols/a.csv": "image,addr,name\nmain,0x200,go__4cFoo\nmain,0x300,go__4cBar\nmain,0x500,only__4cFooi\n",
    "src/a.cpp": 'INCLUDE_ASM(func_00000400);\nvoid cFoo::go() {\n    func_00000400(this, 1);\n    func_00000400(&g.x[0], func_00000400(p->q, 2));\n'
                 '    print("func_00000400 go");\n    return func_00000400((cFoo *)p);\n}\nvoid cBar::go() {\n    only(3);\n}\n',
    "include/a.h": "class cFoo {\n    void go();\n    void only(int);\n};\nclass cBar {\n    void go();\n};\nint func_00000400(cFoo *, int);\n",
    "process/parked/a/func_00000400.cpp": "/* func_00000400: p in $s1 */\n", "process/parked/a/only.cpp": "void cFoo::only(int a) {\n}\n",
    "process/x.md": "func_00000400 and only__4cFooi, cFoo::go\n", "process/n.csv": "0x400,func_00000400\n"}
TAKEN = {"run__4cFoo": 0x100, "go__4cFoo": 0x200, "go__4cBar": 0x300, "only__4cFooi": 0x500, "known__Fv": 0x600}


def check(what, ok, note=""):
    global bad
    bad += not ok
    print("%s %s%s" % ("ok  " if ok else "FAIL", what, "" if ok else ": %s" % (note,)))


def fresh(files):
    root = tempfile.mkdtemp()
    R.write(root, files, [])
    return root


def rename(addr, old, new, static=False):
    root = fresh(FILES)
    try:
        out, moves, look = R.plan(root, "main", addr, old, new, "config/symbols/a.csv", static, TAKEN)
    except ValueError as e:
        return str(e), {}, []
    R.write(root, out, moves)
    return None, {p: R.get(root, p) for p in list(R.files(root)) + ["config/symbols/a.csv"]}, look


def main():
    e, t, look = rename(0x400, "func_00000400", "add__4cFooi")
    s = t.get("src/a.cpp", "")
    check("a new name in the table", "main,0x400,add__4cFooi,ours\n" in t["config/symbols/a.csv"] and t["config/symbols/a.csv"].startswith(HEAD), t)
    check("INCLUDE_ASM", "INCLUDE_ASM(add__4cFooi);" in s, s)
    check("calls become methods, also one in another", "this->add(1);" in s and "g.x[0].add(p->q->add(2));" in s and "return ((cFoo *)p)->add();" in s, s)
    check("a string stays", '"func_00000400 go"' in s, s)
    check("the prototype is shown and stays", len(look) == 1 and "include/a.h:8" in look[0] and "int func_00000400(cFoo *, int);" in t["include/a.h"], look)
    check("the parked file and its comment", t.get("process/parked/a/add.cpp") == "/* cFoo::add: p in $s1 */\n", list(t))
    check("notes and tables", t["process/x.md"].startswith("cFoo::add and") and t["process/n.csv"] == "0x400,add__4cFooi\n", t["process/x.md"])
    e, t, look = rename(0x400, "func_00000400", "add__FP4cFooi")
    check("a plain function stays plain", "add(this, 1);" in t["src/a.cpp"] and "int add(cFoo *, int);" in t["include/a.h"] and not look, look)
    e, t, look = rename(0x200, "go__4cFoo", "walk__4cFoo")
    check("a word of two classes: only the one", "cFoo::walk()" in t["src/a.cpp"] and "cBar::go()" in t["src/a.cpp"] and
          t["include/a.h"].count("walk") == 1 and t["include/a.h"].index("walk") < t["include/a.h"].index("cBar") and "cFoo::walk" in t["process/x.md"], t)
    check("the other one is shown", any("src/a.cpp" in x for x in look) and any("include/a.h" in x for x in look), look)
    e, t, look = rename(0x500, "only__4cFooi", "wait__4cFooi")
    check("a word of one function: everywhere", "wait(3);" in t["src/a.cpp"] and "void wait(int);" in t["include/a.h"] and
          "wait__4cFooi" in t["process/x.md"] and "cFoo::wait(int a)" in t.get("process/parked/a/wait.cpp", "") and not look, (look, list(t)))
    for what, x, want in (("a taken name", (0x400, "func_00000400", "known__Fv"), "is the name of"),
                          ("a name of the game", (0x100, "run__4cFoo", "walk__4cFoo"), "name of the game"),
                          ("a name the compiler does not make", (0x400, "func_00000400", "add__9cFoo"), "as the compiler"),
                          ("an address as a name", (0x400, "func_00000400", "func_00000500"), "no name")):
        check("refused: " + what, want in (rename(*x)[0] or ""), rename(*x)[0])
    for what, how, second, want in (("static names of two files", "static", "b", ""), ("only one is static", "ours", "b", "two addresses"),
                                    ("static names of one file", "static", "a", "two addresses")):
        f = {"config/symbols/a.csv": HEAD + "main,0x200,help__Fv,static\n"}
        f["config/symbols/%s.csv" % second] = f.get("config/symbols/%s.csv" % second, HEAD) + "main,0x300,help__Fv,%s\n" % how
        rows, wrong = given.read(fresh(f))
        got = wrong + given.clashes(rows, [])
        check("given.py: " + what, bool(got) == bool(want) and want in "".join(got), got)
    import split
    import units
    keep = split.units, units.load
    split.units, units.load = lambda: [("a", {".text": (0x200, 0x280)}), ("b", {".text": (0x280, 0x400)})], lambda: []
    rows = [given.Given("main", 0x200, "help__Fv", "config/symbols/a.csv:2", "static"), given.Given("main", 0x300, "help__Fv", "config/symbols/b.csv:2", "static")]
    for what, at, want in (("each used in its own file", {0x210: 0x200, 0x2A0: 0x300}, 0), ("one used in the other file", {0x2A0: 0x200}, 1)):
        m = types.SimpleNamespace(name="main", reloc_at={a: (2, t, 0) for a, t in at.items()}, in_func=lambda a: None)
        got = given.outside(m, rows)
        check("given.py: " + what, len(got) == want, got)
    split.units, units.load = keep
    print("TEST OK" if not bad else "%d FAILED" % bad)
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
