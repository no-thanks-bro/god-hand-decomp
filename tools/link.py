#!/usr/bin/env python3
"""Link the main program; when that fails, name every function and variable that nobody defines.

    tools/link.py -T SCRIPT -Map MAP -o OUT OBJ...        (the step `ld` of build.ninja)

The linker decides alone whether the link is good: its exit code is passed on. But with our script it ends with
"Segmentation fault" in place of "undefined reference", so after a failure the names are looked up here: those that the sections in
use refer to, against the symbols of all objects and the names that the linker script gives. For each one it says which file
uses it, where, and what to do: the line for config/symbols/, or the name that the address has already.

undefined(objs, script)    {name: [Use]}
explain(name, uses, org)   the text about one of them; org: objcmp.Original("main"). tools/try.py uses it too
"""
import collections
import fnmatch
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objcmp  # noqa: E402

LD = ["mips-ps2-decompals-ld", "-EL"]
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ALLOC, WEAK = 2, 2
Use = collections.namedtuple("Use", "path func at ref")       # func: name or None (data); at: offset in it or in its section
PLACE = re.compile(r"([\w./*-]+)\(([^()]+)\)")
GIVES = re.compile(r'(?:^|[;({\s])(?:PROVIDE\s*\(\s*)?"?([A-Za-z_$][\w.$]*)"?\s*=(?!=)', re.M)


def script_text(path):
    """A linker script with the files of its INCLUDE lines."""
    with open(path, encoding="utf-8") as f:
        t = f.read()
    return re.sub(r"^\s*INCLUDE\s+(\S+)", lambda m: script_text(m[1]), t, flags=re.M)


def in_use(text):
    """The sections that the script puts into the output -> function (object, section) -> bool"""
    exact, wild = set(), []
    text = text.split("/DISCARD/")[0]
    for m in PLACE.finditer(text):
        for s in m[2].split():
            if "*" in m[1] + s:
                wild.append((m[1], s))
            else:
                exact.add((m[1], s))
    return lambda o, s: (o, s) in exact or any(fnmatch.fnmatchcase(o, a) and fnmatch.fnmatchcase(s, b) for a, b in wild)


def uses(obj, path, wanted=lambda s: True):
    """{name: [Use]} of the names that an object needs from others, in the sections that `wanted` accepts."""
    need = {s[0] for s in obj.syms if s[0] and s[5] == 0 and s[4] != WEAK}
    out = {}
    if not need:
        return out
    for k, s in enumerate(obj.secs):
        if not s[2] & ALLOC or not wanted(obj.names[k]):
            continue
        for off, r in sorted(obj.refs(k).items()):
            if r.sym in need and r.sec is None:
                f = next(((n, v) for n, (shn, v, z) in obj.funcs.items() if shn == k and v <= off < v + z), (None, 0))
                out.setdefault(r.sym, []).append(Use(path, f[0], off - f[1], r))
    return out


def undefined(objs, script):
    text = script_text(script)
    used, have, need = in_use(text), set(GIVES.findall(text)), {}
    for p in objs:
        o = objcmp.Obj(p)
        have |= {s[0] for s in o.syms if s[5] and s[4]}
        for n, u in uses(o, p, lambda s: used(p, s)).items():
            need.setdefault(n, []).extend(u)
    return {n: u for n, u in need.items() if n not in have}


def unit_of(addr):
    import split
    return next((u for u, d in split.units() if any(a <= addr < e for a, e in d.values())), None)


def source(unit):
    return next((p for p in ("src/%s%s" % (unit, x) for x in (".cpp", ".c")) if os.path.exists(os.path.join(ROOT, p))), None)


def address(name, us, org):
    """Where the game has what `name` stands for: told by the same place in the game's code. None: not known."""
    found = set()
    for u in us:
        f = org.func(u.func) if u.func else None
        t = org.target(f.addr + u.at) if f and u.at < f.size else None
        if t and t[0] == "a" and u.ref.type != objcmp.R32:
            found.add(t[1] - u.ref.off)
    return found.pop() if len(found) == 1 else None


def line(name, addr):
    """The line that gives an address of main its name, and its file."""
    unit = unit_of(addr)
    return "%s: main,0x%x,%s,ours" % ("config/symbols/%s.csv" % unit if unit else "config/symbols.csv", addr, name)


def explain(name, us, org, addr=None):
    file = lambda p: source(p[len("build/src/"):-len(".o")]) or p if re.match(r"build/src/.*\.o$", p) else p  # noqa: E731
    where = sorted({"%s (%s)" % (file(u.path), u.func or "data") for u in us})
    out = ["%s: nobody defines it. Used by %s%s" % (name, ", ".join(where[:4]), " and %d others" % (len(where) - 4) if len(where) > 4 else "")]
    auto = objcmp.AUTO.search(name)
    known = org.addr.get(name) if not auto else None
    if addr is None:
        addr = known if known is not None else int(auto[1], 16) if auto else address(name, us, org)
    if addr is None:
        return out + ["    its address is not known: compare the function that uses it (tools/try.py), or the name is not spelled as in the game"]
    other, unit = org.at.get(addr), unit_of(addr)
    if name in org.several:
        out.append("    a static name of several files: %s. A function that others use is not `static` in config/symbols/ and has a name of its own"
                   % ", ".join("0x%x" % a for a in org.several[name]))
    elif other and other != name:
        out.append("    main:0x%x is called %s: use this name" % (addr, other))
    elif known is not None and source(unit):
        out.append("    main:0x%x belongs to %s, which does not define it: missing there, `static`, or with other parameters" % (addr, source(unit)))
    elif known is not None:
        out.append("    main:0x%x has this name, but the assembly of %s does not show it: run configure.py" % (addr, unit))
    else:
        out.append("    add to " + line("NAME" if auto else name, addr) + ("   (NAME: what it is; then use it in the source)" if auto else ""))
    return out


def ahead(obj, src, org, res):
    """[text] for tools/try.py: the names of the compared functions of an object that the link will not find.
    res: the objcmp.Results; a function that was compared with nothing is not looked at, the build may remove it."""
    names = os.path.join(ROOT, "asm", "names.ld")           # what the build knows by address; not there: no word about these
    made_up = set(GIVES.findall(script_text(names))) if os.path.exists(names) else None
    seen, addr = {r.name for r in res}, {n: a for r in res for n, a in r.unnamed.items()}
    out = []
    for n, us in sorted(uses(obj, src).items()):
        us = [u for u in us if u.func in seen]
        auto = objcmp.AUTO.search(n)
        there = made_up is None or n in made_up if auto else n in org.addr and n not in org.several
        if us and not there and n not in org.imports and n not in getattr(obj, "marks", ()):
            out += explain(n, us, org, addr.get(n))
    return out


def main(args):
    if not args or args[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    r = subprocess.run(LD + args, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")
    sys.stdout.write(r.stdout)
    if r.returncode:
        sys.stdout.flush()
        objs, script, k = [], None, 0
        while k < len(args):
            if args[k] in ("-T", "-Map", "-o"):
                script = args[k + 1] if args[k] == "-T" else script
                k += 2
            else:
                objs.append(args[k])
                k += 1
        lost = undefined(objs, script)
        org = objcmp.Original("main") if lost else None
        print("link.py: the link failed (%s); %s" % (r.returncode, "names that nobody defines: %d" % len(lost) if lost else
              "every name is defined, so the reason is another one"))
        for n in sorted(lost)[:20]:
            print("\n".join(explain(n, lost[n], org)))
        if len(lost) > 20:
            print("and %d others: %s" % (len(lost) - 20, " ".join(sorted(lost)[20:])))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
