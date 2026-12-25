#!/usr/bin/env python3
"""Joins two versions of a file line by line where git gives up: it calls changes in neighbouring lines a conflict.

    git merge-file -p --diff3 OURS BASE THEIRS | python3 tools/joinlines.py NAME      the joined text; exit 1: a real conflict is left
    python3 tools/joinlines.py --all < DIR.tar > JOINED.tar                           tools/land.sh: base/, ours/ and theirs/ with the
                                                                                      same files; back come the files that could be joined

A place is joined only when both changes can stand as they are:
  - they concern different lines;
  - both put new lines at the same place. In a table (.csv) the rows of both stay, in the order of the table, unless two rows
    have the same key with other values. In a source file or a text the new lines of both stay, one behind the other, unless
    they have a line in common, or their order means something: members and variables, virtual functions, constants of
    an enum without a value, cases of a switch.
Everything else stays a conflict. The joined file is only a proposal: tools/land.sh checks it like any other.
"""
import difflib
import io
import os
import re
import subprocess
import sys
import tarfile
import tempfile

KEYS = {"config/symbols": 2, "config/functions.csv": 2, "config/module_sections.csv": 2, "config/vector_functions.csv": 2}   # columns of the key; else 1
MARK = re.compile(r"(<{7}|\|{7}|={7}|>{7})(?: .*)?$")
PLACE = re.compile(r"/\* ?0x[0-9A-Fa-f]+")
ORDER = re.compile(r"\s*(?:virtual\b.*|\w+\s*,?\s*(?:/\*.*\*/\s*)?|case\b.*|default\s*:.*)$")
DATA = re.compile(r"\s*(?!(?:return|extern|typedef|using|friend|goto|delete|class|struct|union|enum)\b)[\w:<>,*&\s]+[\s*&]\w+\s*(?:\[[^\]]*\]\s*)*(?:=.*)?;")
WORD = re.compile(r"\w")


class Conflict(Exception):
    pass


def key(name, row):
    n = next((k for p, k in KEYS.items() if name.startswith(p)), 1)
    return tuple(row.split(",")[:n])


def sort_key(k):
    return tuple((0, int(x, 0), "") if re.match(r"(0x[0-9A-Fa-f]+|\d+)$", x) and not re.match(r"0\d", x) else (1, 0, x) for x in k)


def rows(name, a, b):
    """New rows of a table from both sides."""
    seen = {}
    for r in a + b:
        if seen.setdefault(key(name, r), r) != r:
            raise Conflict("two rows for %s" % ",".join(key(name, r)))
    out = list(dict.fromkeys(a + b))
    order = [[sort_key(key(name, r)) for r in x] for x in (a, b)]
    return sorted(out, key=lambda r: sort_key(key(name, r))) if all(o == sorted(o) for o in order) else out


def added(name, a, b):
    """New lines of both sides at the same place."""
    if not a or not b or a == b:
        return a or b
    if name.endswith(".csv"):
        return rows(name, a, b)
    b = apart(name, a, b)
    return a + b


def apart(name, a, b):
    """New lines of two sides that stand one behind the other -> b without what a has already."""
    same = {x.strip() for x in a if WORD.search(x)} & {x.strip() for x in b if WORD.search(x)}
    if any(not x.startswith("#include") for x in same):
        raise Conflict("both sides add the same line")
    if name.endswith((".h", ".cpp", ".c")):
        for test in (PLACE.search, ORDER.match, DATA.match):
            if any(map(test, a)) and any(map(test, b)):
                raise Conflict("the order of the new lines means something")
    return [x for x in b if x.strip() not in same or not WORD.search(x)]


def changes(base, new):
    return [(i, j, new[k:l]) for op, i, j, k, l in difflib.SequenceMatcher(None, base, new, False).get_opcodes() if op != "equal"]


def join(name, base, ours, theirs):
    """One place: lines -> lines. Conflict when a line of the base is changed by both."""
    todo = sorted([(i, j, x, 0) for i, j, x in changes(base, ours)] + [(i, j, x, 1) for i, j, x in changes(base, theirs)], key=lambda c: c[:2])
    out, at, last = [], 0, None
    while todo:
        i, j, new, side = todo.pop(0)
        if i < at:
            raise Conflict("both sides change the same line")
        if last and i == at and side != last[2] and (i == j or last[0] == last[1]) and not name.endswith(".csv"):
            apart(name, last[3], new)                           # new lines of one side next to a changed line of the other: only the test
        last = (i, j, side, new)
        if todo and i == j == todo[0][0] == todo[0][1]:         # new lines of both sides, nothing taken away
            other = todo.pop(0)
            new = added(name, *((new, other[2]) if side == 0 else (other[2], new)))
        elif todo and todo[0][:3] == (i, j, new):               # the same change
            todo.pop(0)
        out += base[at:i] + new
        at = j
    out += base[at:]
    if name.endswith(".csv") and len({key(name, r) for r in out}) < len(out):
        raise Conflict("two rows for the same key")
    return out


def resolve(name, text):
    """A text with git's marks (diff3 style) -> the joined one; Conflict when a place is left."""
    out, part = [], None
    for line in text.split("\n"):
        m = MARK.match(line)
        kind = m.group(1)[0] if m else ""
        if kind == "<" and part is None:
            part = {"<": []}
            now = "<"
        elif part is not None and kind and "<|=>".index(kind) == "<|=>".index(now) + 1:
            if kind == ">":
                out += join(name, part["|"], part["<"], part["="])
                part = None
            else:
                now, part[kind] = kind, []
        else:
            (out if part is None else part[now]).append(line)
    if part is not None:
        raise Conflict("marks that do not fit together")
    return "\n".join(out)


def everything(data):
    """The tar of base/, ours/, theirs/ -> the tar of the joined files; what is left is named on stderr."""
    files = {}
    with tarfile.open(fileobj=io.BytesIO(data), ignore_zeros=True) as t:
        for m in t:
            if m.isfile():
                side, name = m.name.split("/", 1)
                files.setdefault(name, {})[side] = t.extractfile(m).read()
    out = io.BytesIO()
    with tarfile.open(fileobj=out, mode="w") as t, tempfile.TemporaryDirectory() as d:
        for name, v in sorted(files.items()):
            try:
                if "ours" not in v or "theirs" not in v or any(b"\0" in x for x in v.values()):
                    raise Conflict("only one side has the file, or it is no text")
                for side in ("ours", "base", "theirs"):
                    with open(os.path.join(d, side), "wb") as f:
                        f.write(v.get(side, b""))
                p = subprocess.run(["git", "merge-file", "-p", "--diff3", "ours", "base", "theirs"], cwd=d, capture_output=True)
                if not 0 <= p.returncode < 128:
                    raise Conflict("git merge-file: %s" % p.stderr.decode("utf-8", "replace")[:200])
                b = resolve(name, p.stdout.decode("utf-8")).encode("utf-8")
            except (Conflict, UnicodeDecodeError) as e:
                print("%s: %s" % (name, e), file=sys.stderr)
                continue
            m = tarfile.TarInfo(name)
            m.size = len(b)
            t.addfile(m, io.BytesIO(b))
    return out.getvalue()


def main():
    if sys.argv[1:] == ["--all"]:
        sys.stdout.buffer.write(everything(sys.stdin.buffer.read()))
        return 0
    if len(sys.argv) != 2 or sys.argv[1].startswith("-"):
        print(__doc__)
        return 2
    try:
        sys.stdout.buffer.write(resolve(sys.argv[1], sys.stdin.buffer.read().decode("utf-8")).encode("utf-8"))
    except Conflict as e:
        print("%s: %s" % (sys.argv[1], e), file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
