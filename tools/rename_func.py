#!/usr/bin/env python3
"""Renames a function everywhere in one step: the tables of names, src/, include/, docs/ and process/.

    tools/dk.sh python3 tools/rename_func.py OLD NEW [--static] [--dry]
    tools/dk.sh python3 tools/rename_func.py --list FILE [--dry]
    tools/dk.sh python3 tools/rename_func.py --slot CLASS N NEW [--dry]

  OLD   main:0xADDR or r001:0xADDR, or its present name as the compiler writes it (func_001F7D48, move__4cFoo)
  NEW   the new name as the compiler writes it: setSpeed__4cFoof, waitEvent__Fi
  --static   a static function of its source file (column `from` of the table, tools/given.py)
  --list     many names in one run, which takes about as long as one name: each line of FILE is `OLD NEW`, or `OLD NEW static`; empty lines and
             lines with # are skipped. All lines are checked first; when one is refused, every reason is printed and nothing is written.
             Two functions may swap their names
  --slot     entry N of the virtual table of CLASS (tools/typeinfo.py CLASS prints it), in the class and in all that are derived from it:
             NEW is the name in CLASS (Move__4cObj), each function gets it with its own class. They stand in config/symbols.csv
  --dry      only say what would change

The new name goes into the table of the function's source file (config/symbols/<unit>.csv). A name of the game (its symbol
table, or `types`, `module`, `library` in the tables) is never changed.

What changes in a text, outside of its string literals:
  - the compiler's form (INCLUDE_ASM lines, comments, notes), and the file process/parked/<unit>/<name>.cpp
  - the bare name, when it belongs to this function alone (func_ADDRESS always does)
  - a bare name that others have too: only `Class::name`, and inside of the body of `class Class`. Every other place that has
    the word is printed with LOOK and stays as it is. When all functions with that word get the same new one in this run, it changes everywhere
  - a plain function that becomes a method: f(p, x) becomes p->name(x), f(&o, x) becomes o.name(x); its prototype and its
    definition are printed with LOOK, because they have to move into the class
  - a constructor, destructor or operator: only the compiler's form and `Class::Class(`. The name of the class stays as it is everywhere
    else (it is a type there); declarations in the class and calls are printed with LOOK
Two runs in one checkout wait for each other.
A method that other classes override: the others keep their name; rename each one, or all of them with --slot.
Nothing is written when the new name is taken or is not one the compiler makes. Test: tools/test_rename_func.py.
"""
import collections
import concurrent.futures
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
MARK = re.compile(r"RENAMED_(\d+)_(FULL|BARE)_")                      # stands for a new name until every old one is replaced
Job = collections.namedtuple("Job", "image addr old new table static")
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


def rewrite(text, code, old, new, alone, look, marks=None):
    """A text with the new name. alone: the bare old name belongs to this function only.
    marks: (for the compiler's form, for the bare name) what is written in place of the new name"""
    (oc, ob), (nc, nb) = bare(old), bare(new)
    same, called = ob == nb, special(new)
    new, nb = marks or (new, nb)
    made = given.MADE_UP.match(old)
    if made:                                    # alone in INCLUDE_ASM, elsewhere with its arguments behind it
        ob = "func_" + made[1]
        text = re.sub(r"(INCLUDE_(?:ASM|INLINE)\(\s*)%s(?:__\w+)?(?=\s*[,)])" % ob, lambda m: m[1] + new, text)
        text = outside(text, lambda t: re.sub(r"\b%s__\w+" % ob, lambda m: new, t))
    elif old != ob:
        text = outside(text, lambda t: re.sub(r"(?<![\w$.])%s(?![\w$])" % re.escape(old), lambda m: new, t))
    word = re.compile(r"(?<![\w$])%s(?![\w$])" % re.escape(ob))
    if alone:
        shown = nb if code or not nc or oc else nc + "::" + nb
        if code and nc and not oc:
            if called:                          # no call can be written in its place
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
        if code and not same:
            for m in re.finditer(r"(?<![\w$~])%s(?=\s*\()" % re.escape(ob), text):
                look(text, m.start(), "perhaps a declaration or a use of it")
    elif code and not same:
        for m in word.finditer(text):
            look(text, m.start(), "the word belongs to other functions too")
    return text


def tables_for(places):
    """{(image, address): the table of the source file that the function is in}"""
    out, main = {}, {}
    if any(image == "main" for image, _ in places):
        import units
        main = {f.addr: u["unit"] for u in units.load() for f in u["funcs"]}
    for image, addr in places:
        if image == "main":
            unit, form = main.get(addr, ""), "src/%s.cpp"
        else:
            import modunits
            unit, form = modunits.unit_of(image, addr), "src/modules/%s.cpp"
        out[image, addr] = given.table_of(form % unit) if unit else given.COMMON
    return out


def files(root):
    for top in FOLDERS:
        for d, _, names in os.walk(os.path.join(root, top)):
            for n in sorted(names):
                if n.endswith(CODE + (".md", ".csv")):
                    yield os.path.relpath(os.path.join(d, n), root).replace(os.sep, "/")


def get(root, path):
    with open(os.path.join(root, path), encoding="utf-8", newline="") as f:
        return f.read()


def at_once(do, things):
    """[do(x)]: the folder is shared with the host, where a file costs 10 ms, but many can be on their way together."""
    with concurrent.futures.ThreadPoolExecutor(16) as pool:
        return list(pool.map(do, things))


def refused(jobs, taken, mine):
    """[why a job cannot be done]. taken: {image: {name as the compiler writes it: address}}; mine: {(image, address): given.Given}"""
    out, places, names = [], collections.Counter((j.image, j.addr) for j in jobs), {}
    out += ["%s:0x%x stands there %d times" % (*p, n) for p, n in places.items() if n > 1]
    for j in jobs:
        row, has = mine.get((j.image, j.addr)), taken[j.image].get(j.new, j.addr)
        if not given.NAME.match(j.new) or given.MADE_UP.match(j.new):
            out.append("%s is no name for a function" % j.new)
        elif "__" in j.new.strip("_") and not dm.parse(j.new):
            out.append("%s is not a name as the compiler writes it" % j.new)
        elif has != j.addr and not j.static and (j.image, has) not in places:
            out.append("%s is the name of %s:0x%x" % (j.new, j.image, has))
        if row and row.how in given.OF_THE_GAME:
            out.append("%s is a name of the game (%s, %s)" % (row.name, row.where, row.how))
        first = names.setdefault((j.image, j.new), j)
        if first.addr != j.addr and not (first.static and j.static):
            out.append("%s is the new name of 0x%x and of 0x%x" % (j.new, first.addr, j.addr))
    return out


def new_tables(root, jobs, mine):
    """{path of a table: its new text}"""
    out, todo = {}, {}
    for j in jobs:
        row = mine.get((j.image, j.addr))
        todo.setdefault(row.where.rsplit(":", 1)[0] if row else j.table, []).append(j)
    for table, js in todo.items():
        have = list(csv.reader(io.StringIO(get(root, table)))) if os.path.exists(os.path.join(root, table)) else [given.HEAD]
        gone = {(j.image, j.addr) for j in js}
        body = [(r + [""])[:4] for r in have[1:] if r and (r[0], int(r[1], 16)) not in gone]
        body += [[j.image, "0x%x" % j.addr, j.new, "static" if j.static else "ours"] for j in js]
        body.sort(key=lambda r: (r[0] != "main", r[0], int(r[1], 16)))
        out[table] = "".join(",".join(r) + "\n" for r in [given.HEAD] + body)
    return out


def plan(root, jobs, taken):
    """-> {path: new text}, [(old path, new path)], [what a person has to look at]; ValueError, a reason in each line, when one job
    cannot be done. taken: {image: {name as the compiler writes it: address}}

    Every old name becomes a mark first, and the marks become the new names at the end: so no job sees what another one wrote."""
    rows, bad = given.read(root)
    given.stop(bad)
    mine = {(g.image, g.addr): g for g in rows}
    bad = refused(jobs, taken, mine)
    if bad:
        raise ValueError("\n".join(dict.fromkeys(bad)))
    out, look, moves, work = new_tables(root, jobs, mine), [], {}, []
    users, news = {}, {(j.image, j.addr): j for j in jobs}
    for image in {j.image for j in jobs}:
        for n, a in taken[image].items():
            users.setdefault((image, bare(n)[1]), set()).add(a)
    for i, j in enumerate(jobs):
        made = given.MADE_UP.match(j.old)
        (oc, ob), (nc, nb) = bare(j.old), bare(j.new)
        ob = "func_" + made[1] if made else ob

        def with_it(a, j=j, oc=oc, nc=nc, nb=nb):           # another function with the same word that gets the same new one
            k = news.get((j.image, a))
            return a == j.addr or k and oc == nc and not special(k.old) and bare(k.old)[0] == bare(k.new)[0] and bare(k.new)[1] == nb
        alone = bool(made) or not special(j.old) and all(with_it(a) for a in users.get((j.image, ob), ()))
        work.append((j, ob, alone, ("RENAMED_%d_FULL_" % i, "RENAMED_%d_BARE_" % i)))

    def real(text):
        return MARK.sub(lambda m: jobs[int(m[1])].new if m[2] == "FULL" else bare(jobs[int(m[1])].new)[1], text)
    paths = list(files(root))
    for path, was in zip(paths, at_once(lambda p: get(root, p), paths)):
        t, name = was, os.path.splitext(os.path.basename(path))
        for j, ob, alone, marks in work:
            def seen(text, at, why, path=path):
                line = text[text.rfind("\n", 0, at) + 1:].split("\n")[0].strip()
                look.append("%s:%d: %s: %s" % (path, text.count("\n", 0, at) + 1, why, real(line)[:100]))
            if ob in t and path.endswith(".csv"):           # a table has the compiler's names only
                t = re.sub(r"(?<![\w$.])%s(?![\w$])" % re.escape(j.old), marks[0], t)
            elif ob in t:
                t = rewrite(t, path.endswith(CODE), j.old, j.new, alone, seen, marks)
            if path.startswith("process/parked/") and (name[0] == j.old or name[0] == ob and alone):
                moves[path] = "%s/%s%s" % (os.path.dirname(path), bare(j.new)[1] if name[0] == ob and not special(j.new) else j.new, name[1])
        if t != was and real(t) != was:
            out[path] = real(t)
    moves = {a: b for a, b in moves.items() if a != b}
    ends = collections.Counter(moves.values())
    bad = ["%s exists already" % b for b in ends if ends[b] > 1 or b not in moves and os.path.exists(os.path.join(root, b))]
    if bad:
        raise ValueError("\n".join(bad))
    return out, list(moves.items()), list(dict.fromkeys(look))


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
    bases = ti.scan().bases
    try:
        todo = of_slot(ti.columns(), lambda c: ti.chain(c, bases), cls, k, new, ti.codes())
    except ValueError as e:
        sys.exit("rename_func.py: %s" % e)
    img = im.load("main")
    keep = [img.func(v).name for v, _ in todo if img.func(v).named]
    if keep:
        sys.exit("rename_func.py: this entry has a name of the game: %s" % ", ".join(keep))
    return run([("main", v, name, False) for v, name in todo], dry, given.COMMON)


def place(old, rows):
    """main:0xADDR or a present name -> (image, address); ValueError when there is no such function without a name of the game."""
    import image as im
    m, made = re.fullmatch(r"(\w+):(0x[0-9A-Fa-f]+)", old), given.MADE_UP.match(old)
    places = [(m[1], int(m[2], 16))] if m else [("main", int(made[1], 16))] if made else [(g.image, g.addr) for g in rows if g.name == old]
    if len(places) != 1:
        raise ValueError("%s is the given name of %d functions; write IMAGE:0xADDRESS" % (old, len(places)))
    image, addr = places[0]
    if image not in im.names():
        raise ValueError("there is no image %s" % image)
    f = im.load(image).func(addr)
    if not f or f.addr != addr or f.named:
        raise ValueError("%s is a name of the game (its symbol table)" % f.name if f and f.named else "no function starts at %s:0x%x" % (image, addr))
    return image, addr


def wanted(lines):
    """[(old, new, static)] of the lines of a list; ValueError for a line of another form."""
    out, bad = [], []
    for n, line in enumerate(lines, 1):
        x = line.split("#")[0].split()
        if len(x) == 2 or len(x) == 3 and x[2] == "static":
            out.append((x[0], x[1], len(x) == 3))
        elif x:
            bad.append("line %d is not `OLD NEW` or `OLD NEW static`: %s" % (n, line.strip()))
    if bad or not out:
        raise ValueError("\n".join(bad) or "the list is empty")
    return out


def find(asked):
    """[(old, new, static)] -> [(image, address, new, static)]; ValueError with every reason."""
    rows, out, bad = given.read()[0], [], []
    for old, new, static in asked:
        try:
            out.append((*place(old, rows), new, static))
        except ValueError as e:
            bad.append(str(e))
    if bad:
        raise ValueError("\n".join(bad))
    return out


def run(todo, dry, table=None):
    """Renames [(image, address, new, static)] and prints what changed. table: for all of them, else that of each function's file"""
    import image as im
    taken = {}
    for image in {x[0] for x in todo}:
        taken[image] = {s.name: s.addr for s in im.load(image).symbols if s.name}
        taken[image].update({n: a for a, n in given.names(image).items()})
    tables = {} if table else tables_for([x[:2] for x in todo])
    jobs = [Job(i, a, given.names(i).get(a, "func_%08X" % a), new, table or tables[i, a], static) for i, a, new, static in todo]
    out, moves, look = plan(im.ROOT, jobs, taken)
    if not dry:
        write(im.ROOT, out, moves)
    for j in jobs:
        print("%s:0x%x %s -> %s%s" % (j.image, j.addr, j.old, j.new, " (nothing written)" if dry else ""))
    print("\n".join(["%d functions" % len(jobs)] * (len(jobs) > 1) + ["  " + p for p in sorted(out)] + ["  %s -> %s" % x for x in moves] +
                    ["  LOOK " + x for x in look]))
    return 0


def one_at_a_time(path=LOCK):
    """Waits until no other run is at work in this checkout: a run reads all texts first and writes them at its end.
    -> the open file, which holds the lock until it is closed or the program ends"""
    import fcntl                                            # only Linux has it, and there the tool runs
    f = open(path, "a")
    fcntl.flock(f, fcntl.LOCK_EX)
    return f


def write(root, out, moves):
    def one(item):
        p = os.path.join(root, item[0])
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "w", encoding="utf-8", newline="") as f:
            f.write(item[1])
    at_once(one, out.items())
    for a, _ in moves:                                      # two files can swap their names
        os.replace(os.path.join(root, a), os.path.join(root, a + ".moved"))
    for a, b in moves:
        os.replace(os.path.join(root, a + ".moved"), os.path.join(root, b))


def main(args):
    held = one_at_a_time()                                  # noqa: F841 (before the first table is read, until the end)
    dry, static = "--dry" in args, "--static" in args
    args = [a for a in args if a not in ("--dry", "--static")]
    try:
        if args[:1] == ["--slot"] and len(args) == 4 and args[2].isdigit() and not static:
            return slot(args[1], int(args[2]), args[3], dry)
        if args[:1] == ["--list"] and len(args) == 2 and not static:
            with open(args[1], encoding="utf-8") as f:
                return run(find(wanted(f)), dry)
        if len(args) == 2 and not args[0].startswith("-"):
            return run(find([(*args, static)]), dry)
    except ValueError as e:
        sys.exit("\n".join("rename_func.py: " + x for x in str(e).split("\n")))
    print(__doc__)
    return 0 if args[:1] in (["-h"], ["--help"]) else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
