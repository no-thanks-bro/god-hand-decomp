#!/usr/bin/env python3
"""The type information of the main program: which class a virtual table, a function or a nameless piece of data belongs to.

  typeinfo.py              numbers, and what does not fit
  typeinfo.py CLASS        its virtual table, with the function in each place
  typeinfo.py --tree       every class with its base classes

The symbol table of main has few names, but each class with virtual functions has a type_info function. It hands
the name of the class and the type_info objects of its bases to __rtti_user, __rtti_si or __rtti_class of the runtime library,
and it stands in entry 0 of the virtual table. So classes, bases and tables of main are proven, without any symbol.

Library:
  scan() -> Info    .bases {class: [direct bases, the first one first]}
                    .funcs {address of a type_info function: class}   .objects {address of a type_info object: class}
                    .tables [Table(address, class, entries, first)]; an entry is (adjustment of `this`, address or name),
                    entry 0 the type_info function; first: the table of the class itself, not that of a further base
  names() -> {address: name the compiler gives it} for the tables and objects in main that have no symbol
  methods() -> {ref: Method(name, how, loose)} for the functions of main without a symbol that belong to a class. name is
                    written like one of the compiler, how says why:
      given         stands in config/symbols.csv; loose when a constructor reads other arguments than this name has
      place         overrides a function whose name is known: same place of the table, so the same name and parameters
      copy          a module has the same code (40 bytes or more, or operator new; no other function of main like it) under this name
      table         stands in a virtual table; nobody knows its name: vfunc_NN, NN = the entry
      constructor   puts the virtual table of the class into its first argument and returns that
                    loose: the parameters are only counted in the code: `i` is any value in a general register
"""
import collections
import functools
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import demangle as dm  # noqa: E402
import image as im  # noqa: E402

Method = collections.namedtuple('Method', 'name how loose')
Info = collections.namedtuple('Info', 'bases funcs objects tables')
Table = collections.namedtuple('Table', 'addr cls entries first')
RTTI = {'user': 2, 'si': 3, 'class': 4}                     # number of arguments


def type_name(img, a):
    """'cObj' when the string '4cObj' stands at the address."""
    s = img.cstring(a) if isinstance(a, int) and img.section(a) not in (None, '.text', '.bss', '.sbss') else None
    n = dm.parse('__tf' + s) if s else None
    return n.cls if n and n.kind == 'typeinfo_func' else None


def calls(img, f):
    """[(target, {argument register: address or number})] of the calls of a small function, in order of address."""
    out, regs, pend = [], {}, None
    for a in range(f.addr, f.addr + f.size, 4):
        w, r = img.word(a), img.reloc_at.get(a)
        op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
        d, v = im.dest(w), None
        if r and r[0] in (0, 1):
            v = r[1]
            if op in im.LOADS:
                v = None
        elif op == 9 and rs == 0:
            v = w & 0xFFFF
        elif op == 0 and fn in (0x21, 0x2D, 0x25) and 0 in (rs, rt):
            v = regs.get(rs or rt)
        if d:
            regs[d] = v
        if pend is not None:
            out.append((pend, {i: regs.get(i) for i in (4, 5, 6, 7)}))
            pend = None
            for i in im.CALLER:
                regs.pop(i, None)
        if op == 3:
            pend = r[1] if r else (w & 0x3FFFFFF) << 2
    return out


def runtime(m):
    """{address: 'user' | 'si' | 'class'}: the functions of the runtime library that fill a type_info object. They are known
    from the functions that call them: with a type name, and with nothing, an object that is another type, or a list of bases."""
    got = collections.defaultdict(collections.Counter)
    objects = {}
    rows = []
    for f in m.funcs:
        if f.size <= 400:
            for t, x in calls(m, f):
                c = type_name(m, x[5])
                if c and isinstance(x[4], int):
                    objects[x[4]] = c
                    rows.append((t, x))
    for t, x in rows:
        got[t]['si' if x[6] in objects else 'class' if x[7] and isinstance(x[6], int) else 'user'] += 1
    return {t: c.most_common(1)[0][0] for t, c in got.items()}, objects


@functools.lru_cache(None)
def scan():
    m = im.load('main')
    kinds, objects = runtime(m)
    bases, funcs = {}, {}
    for f in m.funcs:
        if f.size > 400:
            continue
        own = []
        for t, x in calls(m, f):
            c = type_name(m, x[5]) if t in kinds else None
            if not c:
                continue
            own.append(c)
            if kinds[t] == 'user':
                b = []
            elif kinds[t] == 'si':
                b = [objects.get(x[6])]
            else:                                          # a list of {object, offset and access}
                b = [objects.get(m.word(x[6] + 8 * i)) for i in range(x[7])]
            bases.setdefault(c, b)
        if own:
            # the bases that the function prepares by itself come before its own class, or the other way round: its own is the
            # one that no other of them derives from
            up = {b for c in own for b in bases[c]}
            top = [c for c in own if c not in up]
            funcs[f.addr] = top[0] if len(top) == 1 else own[-1]
    tables, seen = [], collections.Counter()
    for s in ('.data', '.rodata', '.sndata'):
        lo, hi = m.sections[s]
        for a in range(lo, hi - 7, 4):
            if m.word(a + 4) not in funcs or m.word(a) & 0xFFFF0000:
                continue
            es, x = [], a
            while x < hi - 7:
                d, v = m.word(x), m.word(x + 4)
                if d >> 16 or not v or not m.func(v) or es and v in funcs:
                    break
                es.append((d - 0x10000 if d & 0x8000 else d, v))
                x += 8
            c = funcs[m.word(a + 4)]
            tables.append((a, c, tuple(es)))
            seen[c] += 1
    out, had = [], set()
    for a, c, es in tables:
        first = es[0][0] == 0 and c not in had
        had |= {c} if first else set()
        out.append(Table(a, c, es, first))
    return Info(bases, funcs, objects, out)


@functools.lru_cache(None)
def codes():
    """{'cObj': '4cObj'} as the strings of the game have it (templates too)."""
    m, out = im.load('main'), {}
    for f in m.funcs:
        if f.size <= 400:
            for _, x in calls(m, f):
                c = type_name(m, x[5])
                if c:
                    out[c] = m.cstring(x[5])
    return out


@functools.lru_cache(None)
def names():
    m, i, out = im.load('main'), scan(), {}
    for a, c in i.objects.items():
        out[a] = '__ti' + codes()[c]
    for t in i.tables:
        out[t.addr] = '_vt$' + codes()[t.cls]
    return {a: n for a, n in out.items() if not m.sym_at(a)}


def chain(c, bases):
    out = []
    while c and c not in out:
        out.append(c)
        c = (bases.get(c) or [None])[0]
    return out


def columns():
    """{(class that brings the virtual function, entry): {function: [classes that have it there]}} of the game's classes."""
    import inventory
    i, kind, out = scan(), inventory.kinds(im.load('main')), {}
    own = {t.cls: t for t in i.tables if t.first and kind[t.entries[0][1]] == 'game'}
    for c, t in own.items():
        for k, (_, v) in enumerate(t.entries):
            top = [b for b in chain(c, i.bases) if b in own and len(own[b].entries) > k][-1]
            if k:
                out.setdefault((top, k), {}).setdefault(v, []).append(c)
    return out


def tail(name, n):
    """The parameters in a mangled name of a member function, with the C of a const one: ('C', 'RC4cVec')."""
    s = name[len(n.base) + 2:]
    const, s = ('C', s[1:]) if s[:1] == 'C' else ('', s)
    c = codes().get(n.cls) or '%d%s' % (len(n.cls), n.cls)
    return (const, s[len(c):]) if s.startswith(c) else None


def tail_args(name):
    n = dm.parse(name)
    return ''.join('f' if t == 'float' else 'i' for t in sorted(n.args or [], key='float'.__eq__))


def counted(m, fs):
    """Parameters of some functions with one declaration, counted in their code."""
    import abi
    t = [abi.takes(m, f) for f in fs]
    return 'i' * (max([x.ints for x in t] + [1]) - 1) + 'f' * max([x.floats for x in t] + [0])


def deletes(m, f):
    """Is it a destructor: the last thing it does is a call that depends on bit 0 of its second argument, or it hands that on?"""
    return m.func(f).size >= 32 and any(m.word(a) >> 16 == 0x30A5 and m.word(a) & 0xFFFF == 1 or m.word(a) >> 26 == 12 and m.word(a) & 0xFFFF == 1
                                        for a in range(f, f + m.func(f).size, 4))


def built(m, f, tables):
    """The class whose virtual table the function puts into its first argument last, or None."""
    this, regs, got = {4}, {}, None
    for a in range(f.addr, f.addr + f.size, 4):
        w, r = m.word(a), m.reloc_at.get(a)
        op, rs, rt, d = w >> 26, (w >> 21) & 31, (w >> 16) & 31, im.dest(w)
        if op == 43 and rs in this and regs.get(rt) in tables:
            got = tables[regs[rt]]
        if d:
            regs[d] = r[1] if r and r[0] == 0 and op == 9 else None
            if op == 0 and w & 63 in (0x21, 0x2D, 0x25) and 0 in (rs, rt) and (rs or rt) in this:
                this.add(d)
            else:
                this.discard(d)
        if a > f.addr and m.word(a - 4) >> 26 == 3:
            this -= set(im.CALLER)
    return got


@functools.lru_cache(None)
def methods():
    import abi
    import given
    import inventory
    m, i, out, taken = im.load('main'), scan(), {}, {s.name for s in im.load('main').symbols}

    def put(a, name, how, loose=False):
        if not m.func(a).named and 'main:0x%x' % a not in out and name not in taken:
            taken.add(name)
            out['main:0x%x' % a] = Method(name, how, loose)
    for g in given.read()[0]:
        if g.image == 'main' and g.where.startswith(given.COMMON + ':') and m.func(g.addr) and dm.parse(g.name):
            put(g.addr, g.name, 'given', dm.parse(g.name).kind == 'ctor' and counted(m, [m.func(g.addr)]) != tail_args(g.name))
    digests, rows = collections.Counter(), inventory.scan()
    for f, h, _, _ in rows[0][1]:
        digests[h] += 1
    copies, group = collections.defaultdict(set), collections.defaultdict(list)
    for f, h, _, _ in rows[0][1]:
        group[h].append(f)
    for nm, l in rows[1:]:
        for h in {h for f, h, ref, _ in l if ref.startswith('main:') and f.name.startswith('__builtin_')}:
            same = [f.name for f, x, _, _ in l if x == h]      # new and new[] have the same code: the order tells them apart
            for f, n in zip(group[h], same) if len(same) == len(group[h]) else ():
                copies[f.ref].add(n)
        for f, h, ref, _ in l:
            if f.named and ref.startswith('main:') and digests[h] == 1:
                copies[ref].add(f.name)
    known = lambda a: m.func(a).name if m.func(a).named else out['main:0x%x' % a].name if 'main:0x%x' % a in out else None  # noqa: E731
    cols = columns()
    roots = collections.defaultdict(set)
    for (top, k), fs in cols.items():
        for v in fs:
            roots[v].add(chain(top, i.bases)[-1])
    pure = max(roots, key=lambda v: len(roots[v]))         # the one function that unrelated classes share
    put(pure, '__pure_virtual', 'table')
    for (top, k), fs in sorted(cols.items()):
        fs = {v: cs for v, cs in fs.items() if v != pure}
        ns = [n for n in (dm.parse(known(v) or '') for v in sorted(fs)) if n and n.cls]
        dtor = any(n.kind == 'dtor' for n in ns) or not ns and k == 1 and any(deletes(m, v) for v in fs)
        fun = next(((n.base,) + t for n in ns if n.kind == 'func' for t in [tail(n.mangled, n)] if t), None)
        for v, cs in sorted(fs.items()):
            up = [c for c in chain(cs[0], i.bases) if all(c in chain(x, i.bases) for x in cs)]
            if not up:
                continue
            c = codes()[next((x for x in reversed(up) if x in cs), up[0])]
            if dtor:
                put(v, '_$_' + c, 'place')
            elif fun:
                put(v, '%s__%s%s%s' % (fun[0], fun[1], c, fun[2]), 'place')
            else:
                put(v, 'vfunc_%02d__%s%s' % (k, c, counted(m, [m.func(x) for x in fs])), 'table', True)
    for ref, ns in copies.items():
        f = m.func(int(ref[5:], 16))
        if len(ns) == 1 and (f.size >= 40 or min(ns).startswith(('__builtin_', '__nw', '__dl'))):
            put(f.addr, next(iter(ns)), 'copy')
    tables = {t.addr: t.cls for t in i.tables}
    for f in m.funcs:
        c = built(m, f, tables) if not f.named and f.ref not in out and f.size >= 16 else None
        if c and abi.returns(m, f) == 'int':
            put(f.addr, '__%s%s' % (codes()[c], counted(m, [f])), 'constructor', True)
    return out


def shown(f):
    x = methods().get(f.ref)
    return '%s   (%s)' % (dm.demangle(x.name) or x.name, x.how) if x else f.name


def main(a):
    i, m = scan(), im.load('main')
    if a[:1] in (['-h'], ['--help']):
        print(__doc__)
    elif a[:1] == ['--tree']:
        for c in sorted(i.bases):
            print(c + ''.join(' : %s' % b for b in i.bases[c]))
    elif a:
        ts = [t for t in i.tables if t.cls == a[0]]
        for t in ts:
            print('0x%x %s%s' % (t.addr, t.cls, '' if t.first else '   (of a further base)'))
            for k, (d, v) in enumerate(t.entries):
                print('  [%d] 0x%x %s%s' % (k, v, m.func(v).demangled if m.func(v).named or not k else shown(m.func(v)), '   this%+d' % d if d else ''))
        return 0 if ts else 'typeinfo.py: no virtual table of a class ' + a[0]
    else:
        used = {v for t in i.tables for _, v in t.entries[1:]}
        print('%d classes, %d virtual tables with %d functions; %d of them have no name' % (
            len(i.bases), len(i.tables), len(used), sum(not m.func(v).named for v in used)))
        ms = methods()
        print('names for functions without one: ' + ', '.join('%d %s' % (n, h) for h, n in collections.Counter(x.how for x in ms.values()).most_common()))
        print('no table: ' + ' '.join(sorted(set(i.funcs.values()) - {t.cls for t in i.tables})))
        lost = sorted(c for c, b in i.bases.items() if None in b)
        print('a base without a name: ' + (' '.join(lost) or 'none'))
        for t in i.tables:                                 # a table is not shorter than that of its base
            for b in i.bases.get(t.cls, [])[:1]:
                for u in i.tables:
                    if u.first and t.first and u.cls == b and len(u.entries) > len(t.entries):
                        print('0x%x %s has %d entries, its base %s %d' % (t.addr, t.cls, len(t.entries), b, len(u.entries)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
