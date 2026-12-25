#!/usr/bin/env python3
"""Tests of tools/rename_func.py and of the static names of tools/given.py: tools/dk.sh python3 tools/test_rename_func.py"""
import contextlib
import io
import os
import subprocess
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


def rename(addr, old, new, static=False, files=FILES, taken=TAKEN):
    root = fresh(files)
    try:
        out, moves, look = R.plan(root, [R.Job("main", addr, old, new, "config/symbols/a.csv", static)], {"main": taken})
    except ValueError as e:
        return str(e), {}, []
    R.write(root, out, moves)
    return None, {p: R.get(root, p) for p in list(R.files(root)) + ["config/symbols/a.csv"]}, look


NESTED = {
    "config/symbols/a.csv": HEAD + "main,0x200,__Q24cFoo5Entry,ours\nmain,0x300,set__Q24cFoo5Entryi,ours\n",
    "src/a.cpp": "INCLUDE_ASM(__Q24cFoo5Entry);\ncFoo::Entry::Entry() {\n    Entry *p = next;\n}\nvoid f(cFoo::Entry *e, cBar::Entry *b) {\n    e->set(1);\n}\n",
    "include/a.h": "class cBar {\n    struct Entry {\n        void set(int);\n    };\n};\nclass cFoo {\n    struct Entry {\n        Entry *next;\n        Entry();\n"
                   "        void set(int);\n    };\n    Entry list[4];\n};\n"}


def many(jobs, files=FILES, taken=TAKEN):
    """jobs: [(address, old, new)] -> what is refused, {path: text}, LOOK, was anything written"""
    root = fresh(files)
    try:
        out, moves, look = R.plan(root, [R.Job("main", *j, "config/symbols/a.csv", False) for j in jobs], {"main": taken})
    except ValueError as e:
        return str(e), {}, []
    R.write(root, out, moves)
    return None, {p: R.get(root, p) for p in list(R.files(root)) + ["config/symbols/a.csv"]}, look


def lists():
    """Many names in one run."""
    foo, bar, only, free = (0x200, "go__4cFoo"), (0x300, "go__4cBar"), (0x500, "only__4cFooi"), (0x400, "func_00000400")
    e, t, look = many([(*free, "add__4cFooi"), (*only, "wait__4cFooi")])
    s, h = t.get("src/a.cpp", ""), t.get("include/a.h", "")
    check("--list: every name", not e and "this->add(1);" in s and "wait(3);" in s and "void wait(int);" in h and
          "main,0x400,add__4cFooi,ours\nmain,0x500,wait__4cFooi,ours\n" in t["config/symbols/a.csv"], (e, t))
    check("--list: the parked files", {"process/parked/a/add.cpp", "process/parked/a/wait.cpp"} <= set(t), list(t))
    f = {"config/symbols/a.csv": HEAD + "main,0x200,one__4cFoo,ours\nmain,0x300,two__4cFoo,ours\n", "src/a.cpp": "void cFoo::one() {\n    two();\n}\nvoid cFoo::two() {\n    one();\n}\n",
         "process/parked/a/one.cpp": "1 one\n", "process/parked/a/two.cpp": "2 two\n"}
    e, t, look = many([(0x200, "one__4cFoo", "two__4cFoo"), (0x300, "two__4cFoo", "one__4cFoo")], f, {"one__4cFoo": 0x200, "two__4cFoo": 0x300})
    check("--list: two names change places", not e and t["src/a.cpp"] == "void cFoo::two() {\n    one();\n}\nvoid cFoo::one() {\n    two();\n}\n" and
          "0x200,two__4cFoo,ours\nmain,0x300,one__4cFoo" in t["config/symbols/a.csv"], (e, t))
    check("--list: ... and their parked files", t.get("process/parked/a/two.cpp") == "1 two\n" and t.get("process/parked/a/one.cpp") == "2 one\n", t)
    e, t, look = many([(*foo, "only__4cFooi"), (*only, "wait__4cFooi")])
    check("--list: a name that another one gives up", not e and "cFoo::only()" in t["src/a.cpp"] and "wait(3);" in t["src/a.cpp"], (e, t))
    e, t, look = many([(*foo, "walk__4cFoo"), (*bar, "fly__4cBar")], dict(FILES, **{"src/b.cpp": "void f() {\n    p->go();\n}\n"}))
    check("--list: a word of two classes with two new names: a call stays and is shown", not e and "p->go();" in t["src/b.cpp"] and "cBar::fly()" in t["src/a.cpp"] and
          t["include/a.h"].count("fly") == t["include/a.h"].count("walk") == 1 and any("src/b.cpp:2" in x for x in look), (e, t, look))
    e, t, look = many([(*foo, "walk__4cFoo"), (*bar, "walk__4cBar")], dict(FILES, **{"src/b.cpp": "void f() {\n    p->go();\n}\n"}))
    check("--list: ... with the same new name: everywhere", not e and "p->walk();" in t["src/b.cpp"] and not look, (e, t, look))
    e, t, look = many([(*foo, "walk__4cFoo"), (*bar, "walk__4cBar")], dict(FILES, **{"src/b.cpp": "p->go();\n"}), dict(TAKEN, go__4cBaz=0x700))
    check("--list: ... but not when a third function has it", not e and "p->go();" in t["src/b.cpp"] and look, (e, t, look))
    for what, jobs, want in (
            ("one bad name among good ones, with every reason", [(*only, "wait__4cFooi"), (*free, "known__Fv"), (*foo, "add__9cFoo")], ("name of main:0x600", "as the compiler")),
            ("one new name for two", [(*foo, "x__Fv"), (*bar, "x__Fv")], ("0x200 and of 0x300",)), ("a function twice", [(*foo, "x__Fv"), (*foo, "y__Fv")], ("2 times",))):
        e = many(jobs)[0] or ""
        check("--list refuses " + what, all(w in e for w in want), e)
    check("--list: the lines", R.wanted(["# a\n", "\n", "main:0x10 a__Fv\n", "r001:0x20 b__Fv static # c\n"]) == [("main:0x10", "a__Fv", False), ("r001:0x20", "b__Fv", True)])
    try:
        got = R.wanted(["main:0x10 a__Fv", "main:0x20", "main:0x20 b c"])
    except ValueError as x:
        got = str(x)
    check("--list refuses a line of another form", "line 2" in got and "line 3" in got, got)


def constructors():
    """The word of a constructor is the name of its class."""
    taken = {"__Q24cFoo5Entry": 0x200, "set__Q24cFoo5Entryi": 0x300}
    e, t, look = rename(0x200, "__Q24cFoo5Entry", "init__Q24cFoo5Entry", files=NESTED, taken=taken)
    s, h = t.get("src/a.cpp", ""), t.get("include/a.h", "")
    check("constructor of a nested class: the class keeps its name", h == NESTED["include/a.h"] and "Entry *p" in s and "cFoo::Entry *e, cBar::Entry *b" in s, (e, s, h))
    check("... its own places have the new one", "INCLUDE_ASM(init__Q24cFoo5Entry);" in s and "cFoo::Entry::init() {" in s, s)
    check("... its declaration is shown, no type is", len(look) == 1 and "include/a.h:9" in look[0], look)
    e, t, look = rename(0x300, "set__Q24cFoo5Entryi", "put__Q24cFoo5Entryi", files=NESTED, taken=dict(taken, set__Q24cBar5Entryi=0x400))
    h = t.get("include/a.h", "")
    check("a method of a nested class: not in the other class with that name", h.count("put") == 1 and h.index("put") > h.index("class cFoo"), (e, h))
    e, t, look = rename(0x400, "func_00000400", "__4cFooi")
    check("a function that becomes a constructor: calls stay and are shown", "func_00000400(this, 1);" in t["src/a.cpp"] and "INCLUDE_ASM(__4cFooi);" in t["src/a.cpp"] and
          any("src/a.cpp:3" in x for x in look) and "process/parked/a/__4cFooi.cpp" in t, (look, list(t)))


def two_runs():
    """Many runs at once that each add a line to one file: without the lock lines get lost."""
    root = fresh({"src/a.cpp": ""})
    code = ("import sys, time; sys.path.insert(0, %r); import rename_func as R; held = R.one_at_a_time(%r); t = R.get(%r, 'src/a.cpp'); time.sleep(0.05); "
            "R.write(%r, {'src/a.cpp': t + sys.argv[1] + chr(10)}, [])" % (os.path.dirname(os.path.abspath(__file__)), root + "/lock", root, root))
    runs = [subprocess.Popen([sys.executable, "-c", code, str(i)]) for i in range(8)]
    ends = [p.wait() for p in runs]
    got = R.get(root, "src/a.cpp").split()
    check("two runs at once wait for each other", not any(ends) and sorted(got) == [str(i) for i in range(8)], (ends, got))
    seen = []
    keep = R.one_at_a_time
    R.one_at_a_time = lambda *a: seen.append(1)
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            R.main(["--help"])
    finally:
        R.one_at_a_time = keep
    check("every run takes the lock", seen == [1], seen)


def main():
    constructors()
    lists()
    two_runs()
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
    codes = {"cA": "2cA", "cB": "2cB", "cC": "2cC", "cD": "2cD", "cX": "2cX"}
    bases = {"cA": [], "cB": ["cA"], "cC": ["cB"], "cD": ["cB"], "cX": []}

    def chain(c):
        return [c] + (chain(bases[c][0]) if bases[c] else [])
    cols = {("cA", 3): {0x10: ["cA"], 0x20: ["cC", "cD"], 0x30: ["cC"], 0x40: ["cA"]}, ("cA", 4): {0x40: ["cA"]}, ("cX", 1): {0x40: ["cX"]},
            ("cA", 5): {0x20: ["cC", "cD"], 0x30: ["cB"]}}

    def slot(*x):
        try:
            return R.of_slot(cols, chain, *x, codes)
        except ValueError as e:
            return str(e)
    check("--slot: each class has its name, a shared function that of the class above",
          slot("cA", 3, "Move__2cAi") == [(0x10, "Move__2cAi"), (0x20, "Move__2cBi"), (0x30, "Move__2cCi")], slot("cA", 3, "Move__2cAi"))
    check("--slot: a const method", slot("cA", 3, "Move__C2cA")[0] == (0x10, "Move__C2cA"), slot("cA", 3, "Move__C2cA"))
    for what, x, want in (("another class", ("cA", 3, "Move__2cB"), "not the name of a method of cA"), ("two functions of one class", ("cA", 5, "Move__2cA"), "same name"), ("no such entry", ("cA", 9, "Move__2cA"), "no function"),
                          ("a function of unrelated classes", ("cA", 4, "Move__2cA"), "no function"), ("no method", ("cA", 3, "Move__Fi"), "not the name")):
        check("--slot refuses " + what, want in slot(*x), slot(*x))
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
