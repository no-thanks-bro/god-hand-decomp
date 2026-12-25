#!/usr/bin/env python3
"""Renames a function everywhere in one step: the tables of names, src/, include/, docs/ and process/.

    tools/dk.sh python3 tools/rename_func.py OLD NEW [--static] [--dry]
    tools/dk.sh python3 tools/rename_func.py --slot CLASS N NEW [--dry]

  OLD   main:0xADDR or r001:0xADDR, or its present name as the compiler writes it (func_001F7D48, move__4cFoo)
  NEW   the new name as the compiler writes it: setSpeed__4cFoof, waitEvent__Fi
  --static   a static function of its source file (column `from` of the table, tools/given.py)
  --slot     entry N of the virtual table of CLASS (tools/typeinfo.py CLASS prints it), in the class and in all that are derived from it:
             NEW is the name in CLASS (Move__4cObj), each function gets it with its own class. They stand in config/symbols.csv
  --dry      only say what would change

The new name goes into the table of the function's source file (config/symbols/<unit>.csv). A name of the game (its symbol
table, or `types`, `module`, `library` in the tables) is never changed.

What changes in a text, outside of its string literals:
  - the compiler's form (INCLUDE_ASM lines, comments, notes), and the file process/parked/<unit>/<name>.cpp
  - the bare name, when it belongs to this function alone (func_ADDRESS always does)
  - a bare name that others have too: only `Class::name`, and inside of the body of `class Class`. Every other place that has
    the word is printed with LOOK and stays as it is
  - a plain function that becomes a method: f(p, x) becomes p->name(x), f(&o, x) becomes o.name(x); its prototype and its
    definition are printed with LOOK, because they have to move into the class
  - a constructor, destructor or operator: only the compiler's form and `Class::Class(`. The name of the class stays as it is everywhere
    else (it is a type there); declarations in the class and calls are printed with LOOK
Two runs in one checkout wait for each other.
A method that other classes override: the others keep their name; rename each one, or all of them with --slot.
Nothing is written when the new name is taken or is not one the compiler makes. Test: tools/test_rename_func.py.
"""
import csv
import io
import os
import re
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import demangle as dm  # noqa: E402
import given  # noqa: E402

FOLDERS = ("src", "include", "docs", "process")
CODE = (".cpp", ".c", ".h", ".inc")
STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])\'')
LOCK = os.path.join(tempfile.gettempdir(), "rename_func.lock")     # every checkout has a container, and so a /tmp, of its own
PLACE = r"[\w.\[\]]+(?:->[\w.\[\]]+)*"


def special(name):
    """A constructor, destructor or operator: its word in the source is that of a type or a sign, never the function's alone."""
    n = dm.parse(name)
    return bool(n) and n.kind in ("ctor", "dtor", "oper")


def bare(name):
    """(class or '', name in the source)"""
    n = dm.parse(name)
    if not n or n.kind not in ("func", "ctor", "dtor", "oper"):
        return "", name
    return n.cls, n.base


def outside(text, change):
    """change(piece) for everything between the string literals."""
    out, at = [], 0
    for m in STRING.finditer(text):
        out += [change(text[at:m.start()]), m[0]]
        at = m.end()
    return "".join(out + [change(text[at:])])


def closing(t, i):
    """The place behind the bracket that closes the one at i, and the commas between its arguments."""
    depth, commas = 0, []
    while i < len(t):
        s = STRING.match(t, i)
        if s:
            i = s.end()
            continue
        if t[i] in "([{":
            depth += 1
        elif t[i] in ")]}":
            depth -= 1
            if not depth:
                return i + 1, commas
        elif t[i] == "," and depth == 1:
            commas.append(i)
        i += 1
    return None, []


def to_method(text, old, new, look):
    """f(p, x) -> p->new(x)"""
    word, at = re.compile(r"(?<![\w.>:])%s\s*\(" % re.escape(old)), 0
    while True:
        m = word.search(text, at)
        if not m:
            return text
        at = m.end()
        end, commas = closing(text, m.end() - 1)
        before = text[text.rfind("\n", 0, m.start()) + 1:m.start()]
        if not end or re.search(r"[\w*&]\s*$", before) and not re.search(r"\b(return|else)\s*$", before):
            look(text, m.start(), "not a plain call; a declaration or definition belongs to the class now")
            continue
        first = text[m.end():commas[0] if commas else end - 1].strip()
        rest = text[commas[0] + 1:end - 1].strip() if commas else ""
        if not first:
            look(text, m.start(), "a call without an object")
            continue
        if re.fullmatch(r"&\s*" + PLACE, first):
            who = first[1:].strip() + "."
        else:
            who = (first if re.fullmatch(PLACE, first) else "(%s)" % first) + "->"
        text = text[:m.start()] + "%s%s(%s)" % (who, new, rest) + text[end:]
        at = m.start()                                       # an argument can hold another call


def in_class(text, cls, change):
    """change(body) for the body of `class cls`; a nested class A::B: the B in the body of A, or `class A::B {`."""
    m = re.search(r"\b(?:class|struct)\s+%s(?![\w:])[^;{()]*\{" % re.escape(cls), text)
    if not m and "::" in cls:
        outer, inner = cls.split("::", 1)
        return in_class(text, outer, lambda body: in_class(body, inner, change))
    end = closing(text, m.end() - 1)[0] if m else None
    return text[:m.end()] + change(text[m.end():end]) + text[end:] if end else text


def rewrite(text, code, old, new, alone, look):
    """A text with the new name. alone: the bare old name belongs to this function only."""
    (oc, ob), (nc, nb) = bare(old), bare(new)
    made = given.MADE_UP.match(old)
    if made:                                    # alone in INCLUDE_ASM, elsewhere with its arguments behind it
        ob = "func_" + made[1]
        text = re.sub(r"(INCLUDE_ASM\(\s*)%s(?:__\w+)?(?=\s*\))" % ob, lambda m: m[1] + new, text)
        text = outside(text, lambda t: re.sub(r"\b%s__\w+" % ob, lambda m: new, t))
    elif old != ob:
        text = outside(text, lambda t: re.sub(r"(?<![\w$.])%s(?![\w$])" % re.escape(old), lambda m: new, t))
    word = re.compile(r"(?<![\w$])%s(?![\w$])" % re.escape(ob))
    if alone:
        shown = nb if code or not nc or oc else nc + "::" + nb
        if code and nc and not oc:
            if special(new):                    # no call can be written in its place
                for m in re.finditer(r"(?<![\w$])%s(?=\s*\()" % re.escape(ob), text):
                    look(text, m.start(), "a constructor, destructor or operator is not called by a name")
            else:
                text = to_method(text, ob, nb, look)
            return outside(text, lambda t: re.sub(r"(?<![\w$])%s(?![\w$]|\s*\()" % re.escape(ob), lambda m: nc + "::" + nb, t))
        return outside(text, lambda t: word.sub(lambda m: shown, t))
    if oc:
        own = re.compile(r"\b%s::%s(?![\w$])" % (re.escape(oc), re.escape(ob)))
        text = outside(text, lambda t: own.sub(lambda m: (nc or oc) + "::" + nb, t))
        if code and not special(old):
            text = in_class(text, oc, lambda t: outside(t, lambda x: word.sub(lambda m: nb, x)))
    if special(old):
        if code and ob != nb:
            for m in re.finditer(r"(?<![\w$~])%s(?=\s*\()" % re.escape(ob), text):
                look(text, m.start(), "perhaps a declaration or a use of it")
    elif ob != nb and code:
        for m in word.finditer(text):
            look(text, m.start(), "the word belongs to other functions too")
    return text


def table_for(image, addr):
    """The table of the source file that the function is in."""
    if image == "main":
        import units
        unit = next((u["unit"] for u in units.load() if any(f.addr == addr for f in u["funcs"])), "")
        return given.table_of("src/%s.cpp" % unit) if unit else given.COMMON
    import modunits
    unit = modunits.unit_of(image, addr)
    return given.table_of("src/modules/%s.cpp" % unit) if unit else given.COMMON


def files(root):
    for top in FOLDERS:
        for d, _, names in os.walk(os.path.join(root, top)):
            for n in sorted(names):
                if n.endswith(CODE + (".md", ".csv")):
                    yield os.path.relpath(os.path.join(d, n), root).replace(os.sep, "/")


def get(root, path):
    with open(os.path.join(root, path), encoding="utf-8", newline="") as f:
        return f.read()


def plan(root, image, addr, old, new, table, static, taken):
    """-> {path: new text}, [(old path, new path)], [what a person has to look at]; ValueError when it cannot be done.
    taken: {name as the compiler writes it: address} of the image."""
    if not given.NAME.match(new) or given.MADE_UP.match(new):
        raise ValueError("%s is no name for a function" % new)
    if "__" in new.strip("_") and not dm.parse(new):
        raise ValueError("%s is not a name as the compiler writes it" % new)
    if taken.get(new, addr) != addr and not static:
        raise ValueError("%s is the name of %s:0x%x" % (new, image, taken[new]))
    rows, bad = given.read(root)
    given.stop(bad)
    mine = [g for g in rows if (g.image, g.addr) == (image, addr)]
    if mine and mine[0].how in given.OF_THE_GAME:
        raise ValueError("%s is a name of the game (%s, %s)" % (mine[0].name, mine[0].where, mine[0].how))
    out, look, moves = {}, [], []
    table = mine[0].where.rsplit(":", 1)[0] if mine else table
    have = list(csv.reader(io.StringIO(get(root, table)))) if os.path.exists(os.path.join(root, table)) else [given.HEAD]
    body = [(r + [""])[:4] for r in have[1:] if r and (r[0], int(r[1], 16)) != (image, addr)]
    body.append([image, "0x%x" % addr, new, "static" if static else "ours"])
    body.sort(key=lambda r: (r[0] != "main", r[0], int(r[1], 16)))
    out[table] = "".join(",".join(r) + "\n" for r in [given.HEAD] + body)
    made = given.MADE_UP.match(old)
    ob = "func_" + made[1] if made else bare(old)[1]
    alone = bool(made) or not special(old) and not any(bare(n)[1] == ob for n, a in taken.items() if a != addr)
    for path in files(root):
        t, name = get(root, path), os.path.splitext(os.path.basename(path))

        def seen(text, at, why, path=path):
            line = text[text.rfind("\n", 0, at) + 1:].split("\n")[0].strip()[:100]
            look.append("%s:%d: %s: %s" % (path, text.count("\n", 0, at) + 1, why, line))
        if ob in t and path.endswith(".csv"):               # a table has the compiler's names only
            t = re.sub(r"(?<![\w$.])%s(?![\w$])" % re.escape(old), lambda m: new, t)
        elif ob in t:
            t = rewrite(t, path.endswith(CODE), old, new, alone, seen)
        if t != get(root, path):
            out[path] = t
        if path.startswith("process/parked/") and (name[0] == old or name[0] == ob and alone):
            to = "%s/%s%s" % (os.path.dirname(path), bare(new)[1] if name[0] == ob and not special(new) else new, name[1])
            if to != path and os.path.exists(os.path.join(root, to)):
                raise ValueError("%s exists already" % to)
            moves.append((path, to))
    return out, moves, look


def of_slot(cols, up_of, cls, k, new, codes):
    """[(address, name)] for the functions in entry k of the tables of cls and of the classes derived from it.
    cols: typeinfo.columns(); up_of(c): c and the classes above it; codes: {class: its name as the compiler writes it}"""
    n = dm.parse(new)
    head = "%s__" % (n.base if n else "")
    const = "C" if new[len(head):].startswith("C" + codes.get(cls, "?")) else ""
    if not n or n.kind != "func" or not new.startswith(head + const + codes.get(cls, "?")):
        raise ValueError("%s is not the name of a method of %s" % (new, cls))
    args, out = new[len(head + const + codes[cls]):], []
    roots = {}
    for (top, _), fs in cols.items():
        for v in fs:
            roots.setdefault(v, set()).add(up_of(top)[-1])
    for v, users in sorted(cols.get((cls, k), {}).items()):
        own = [c for c in up_of(users[0]) if all(c in up_of(x) for x in users)]
        if own and len(roots[v]) == 1:                      # else the function that unrelated classes share: a pure virtual
            owner = next((c for c in reversed(own) if c in users), own[0])
            out.append((v, head + const + codes[owner] + args))
    if len({n for _, n in out}) != len(out):
        raise ValueError("two functions would have the same name: %s" % " ".join(sorted({n for _, n in out if [x[1] for x in out].count(n) > 1})))
    if not out:
        raise ValueError("no function in entry %d that begins with %s" % (k, cls))
    return out


def slot(cls, k, new, dry):
    import image as im
    import typeinfo as ti
    img, bases = im.load("main"), ti.scan().bases
    try:
        todo = of_slot(ti.columns(), lambda c: ti.chain(c, bases), cls, k, new, ti.codes())
    except ValueError as e:
        sys.exit("rename_func.py: %s" % e)
    had = dict(given.names("main"))
    taken = {s.name: s.addr for s in img.symbols if s.name}
    taken.update({n: a for a, n in had.items()})
    rows = {g.addr: g for g in given.read()[0] if g.image == "main"}
    keep = [v for v, _ in todo if img.func(v).named or v in rows and rows[v].how in given.OF_THE_GAME]
    if keep:
        sys.exit("rename_func.py: this entry has a name of the game: %s" % ", ".join(had.get(v) or img.func(v).name for v in keep))
    clash = ["%s is the name of 0x%x" % (n, taken[n]) for v, n in todo if taken.get(n, v) != v]
    if clash:
        sys.exit("rename_func.py: " + "\nrename_func.py: ".join(clash))
    paths, looks = set(), []
    for v, name in todo:
        old = had.get(v, "func_%08X" % v)
        out, moves, look = plan(im.ROOT, "main", v, old, name, given.COMMON, False, taken)
        if not dry:
            write(im.ROOT, out, moves)
        taken.pop(old, None)
        taken[name] = v
        paths |= set(out)
        looks += ["  LOOK " + x for x in look]
        print("main:0x%x %s -> %s%s" % (v, old, name, " (nothing written)" if dry else ""))
    print("\n".join(["%d functions" % len(todo)] + ["  " + p for p in sorted(paths)] + looks))
    return 0


def one_at_a_time(path=LOCK):
    """Waits until no other run is at work in this checkout: a run reads all texts first and writes them at its end.
    -> the open file, which holds the lock until it is closed or the program ends"""
    import fcntl                                            # only Linux has it, and there the tool runs
    f = open(path, "a")
    fcntl.flock(f, fcntl.LOCK_EX)
    return f


def write(root, out, moves):
    for path, t in out.items():
        p = os.path.join(root, path)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "w", encoding="utf-8", newline="") as f:
            f.write(t)
    for a, b in moves:
        os.replace(os.path.join(root, a), os.path.join(root, b))


def main(args):
    held = one_at_a_time()                                  # noqa: F841 (before the first table is read, until the end)
    dry, static = "--dry" in args, "--static" in args
    args = [a for a in args if a not in ("--dry", "--static")]
    if args[:1] == ["--slot"] and len(args) == 4 and args[2].isdigit() and not static:
        return slot(args[1], int(args[2]), args[3], dry)
    if len(args) != 2 or args[0].startswith("-"):
        print(__doc__)
        return 0 if args[:1] in (["-h"], ["--help"]) else 2
    import image as im
    old, new = args
    m, made = re.fullmatch(r"(\w+):(0x[0-9A-Fa-f]+)", old), given.MADE_UP.match(old)
    places = [(m[1], int(m[2], 16))] if m else [("main", int(made[1], 16))] if made else \
        [(g.image, g.addr) for g in given.read()[0] if g.name == old]
    if len(places) != 1:
        sys.exit("rename_func.py: %s is the given name of %d functions; write IMAGE:0xADDRESS" % (old, len(places)))
    image, addr = places[0]
    if image not in im.names():
        sys.exit("rename_func.py: there is no image %s" % image)
    img = im.load(image)
    f = img.func(addr)
    if not f or f.named:
        sys.exit("rename_func.py: " + ("%s is a name of the game (its symbol table)" % f.name if f else "no function starts at %s:0x%x" % (image, addr)))
    taken = {s.name: s.addr for s in img.symbols if s.name}
    taken.update({n: a for a, n in given.names(image).items()})
    old = given.names(image).get(addr, "func_%08X" % addr)
    try:
        out, moves, look = plan(im.ROOT, image, addr, old, new, table_for(image, addr), static, taken)
    except ValueError as e:
        sys.exit("rename_func.py: %s" % e)
    if not dry:
        write(im.ROOT, out, moves)
    print("%s:0x%x %s -> %s%s" % (image, addr, old, new, " (nothing written)" if dry else ""))
    print("\n".join(["  " + p for p in sorted(out)] + ["  %s -> %s" % x for x in moves] + ["  LOOK " + x for x in look]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
