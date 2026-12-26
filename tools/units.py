#!/usr/bin/env python3
"""The source files (units) of main: config/units.csv, checked against the code.

  units.py            check the table, print one line for each contradiction and the totals
  units.py --list     every unit: start, bytes, functions, how many of them inline, name, how it is known
  units.py --unit U   the functions of a unit
  units.py --csv      unit,start,end,functions,bytes,inline_functions,inline_bytes

config/units.csv     start,unit,name_from,start_from,opt,inline,between
  A unit reaches from its start to the start of the next one (or to the end of the game's range). A unit without
  ordinary functions (only literals, variables or inline functions) has the start of the next one, or of the library behind it.
  name_from   symbol (the name is in _GLOBAL_$I$..., _GLOBAL_$N$...), path (its own path is in a string), class (the
              file with the type name of this class: nearly every file of the game is named after its class), guess
  start_from  why the file starts here: init (after _GLOBAL_$I$/$D$ of the file before), block (a new block of
              literals starts here), names (only the calls, the names and the subject change: a guess), none (no
              ordinary function), range (start of the game's code, or behind a library)
  between     for a guess (names): the first and the last function that could be the start
  opt         the unit's optimisation level (tools/cc.py uses it)
  inline      start of its inline functions behind the libraries. They stand there in the order of the units, each one
              with the first file that contains it. The last row, `inline`, is no file: it is that whole range.
config/sections.csv  where each unit starts in .data, .rodata, .bss (tools/split.py)

How the borders are proven: every file that includes the C++ library begins its .rodata with "bad_alloc" (an unused
string of that header), and the type name of every class with virtual functions stands in the .rodata of its own
file, the one that also has its type function (__tf..., checked). Without that header a file is known by its own literals or table behind the type names of the file before (they end a
file), or by an initialiser. The starts in .data and .bss are guesses: the first variable that only this file uses. From 0x752780 on (main) .bss
is in the order of the files too.

Library: load() -> [{start, end, unit, name_from, start_from, ordinary, funcs}], unit_of(addr) -> name or ''.
"""
import bisect
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image as im  # noqa: E402

BLOCK = re.compile(rb'bad_alloc\0')
UCSV = os.path.join(im.ROOT, 'config', 'units.csv')
INLINE = 'inline'                                       # the last row


def load(_memo=[]):
    if not _memo:
        import inventory
        m = im.load('main')
        kd = inventory.kinds(m)
        with open(UCSV, newline='') as f:
            us = [dict(r, start=int(r['start'], 16)) for r in csv.DictReader(f)]
        behind = us.pop()['start'] if us[-1]['unit'] == INLINE else 1 << 32
        for u, nxt in zip(us, [u['start'] for u in us[1:]] + [behind]):
            u['ordinary'] = [f for f in m.funcs[bisect.bisect_left(m._fa, u['start']):bisect.bisect_left(m._fa, nxt)] if kd[f.addr] != 'lib']
            u['end'] = u['ordinary'][-1].addr + u['ordinary'][-1].size if u['ordinary'] else u['start']
        at = sorted((int(u['inline'], 16), u) for u in us if u['inline'])
        for (a, u), b in zip(at, [a for a, _ in at[1:]] + [1 << 32]):
            u['tail'] = [f for f in m.funcs[bisect.bisect_left(m._fa, a):] if f.addr < b]
        for u in us:
            u['funcs'] = u['ordinary'] + u.get('tail', [])
        _memo += us
    return _memo


def unit_of(addr, _memo={}):
    if not _memo:
        _memo.update({f.addr: u['unit'] for u in load() for f in u['funcs']})
    f = im.load('main').in_func(addr)
    return _memo.get(f.addr, '') if f else ''


INITS = 0x3fc880                                        # the table of initialisers: a mark, then one function for each file


def initialisers(m):
    fs, out = {f.addr for f in m.funcs}, []
    while m.word(INITS + 4 + 4 * len(out)) in fs:
        out.append(m.word(INITS + 4 + 4 * len(out)))
    return out


def shared(m, users, first, end):
    """[(start, end)] of the literals that other files may use: virtual tables, and the constants in SHARED."""
    fs, out = {f.addr for f in m.funcs}, list(SHARED)
    for a in range(first, end - 8, 8):
        if m.word(a) == 0 and m.word(a + 4) in fs and any(first <= t < end for t in users.get(m.word(a + 4), ())):
            b = a + 8
            while m.word(b + 4) in fs:
                b += 8
            out.append((a, b))
    return sorted(out)


SHARED = [(0x41f250, 0x41f368), (0x42ab60, 0x42ad60)]      # constants that several files use: pages of the menu, the weapons


def type_names(m, us, ro):
    """(functions checked, [contradictions]): a type function (__tf...) stands in the file whose .rodata has its type name."""
    import given
    first, end = min(a for a, _ in ro.values()), max(b for _, b in ro.values())
    names, n, bad = given.names('main'), 0, []
    for u, f in ((u['unit'], f) for u in us for f in u['funcs']):
        name = names.get(f.addr, f.name)
        if not name.startswith('__tf'):
            continue
        text = re.compile(rb'(?<=\0)%s\0' % re.escape(name[4:].encode()))
        at = [x.start() + m.bias for x in text.finditer(m.data, first - m.bias, end - m.bias)]
        there = [x for x, (a, b) in ro.items() for t in at if t % 8 == 0 and a <= t < b]
        n += bool(there)
        if there and u not in there:
            bad.append('0x%x: %s stands in %s, its type name in %s' % (f.addr, name, u, ', '.join(there)))
    return n, bad


def guess_range(u, starts):
    """What is wrong with the column between of a guessed start, '' if nothing."""
    try:
        lo, hi = (int(x, 16) for x in u['between'].split('-'))
    except ValueError:
        return 'a guessed start (0x%x) needs a range in the column between, it has %r' % (u['start'], u['between'])
    if not {lo, hi} <= starts or not lo <= u['start'] <= hi:
        return 'its start is not in the range of the column between'
    return ''


def analyse():
    """[contradictions]"""
    import split
    m, us, bad = im.load('main'), load(), []
    places = dict(split.units())
    libs = sorted(d['.text'] for u, d in places.items() if u not in {u['unit'] for u in us})
    fs, seen = {f.addr for f in m.funcs}, set()
    for a, b in zip(us, us[1:] + [None]):
        same = b and a['start'] == b['start'] or a['start'] in [x for x, _ in libs]
        if a['start'] not in fs or b and (a['start'] > b['start'] or same != (a['start_from'] == 'none')):
            bad.append('%s: 0x%x is not a function start, or out of order' % (a['unit'], a['start']))
        if a['unit'] in seen:
            bad.append('%s: used twice' % a['unit'])
        seen.add(a['unit'])
        if a['start_from'] == 'names':
            wrong = guess_range(a, fs)
            if wrong:
                bad.append('%s: %s' % (a['unit'], wrong))
        elif a['between']:
            bad.append('%s: a start that is no guess has a range' % a['unit'])
    tails = [int(u['inline'], 16) for u in us if u['inline']]
    if tails != sorted(tails) or not set(tails) <= fs:
        bad.append('the inline functions are not in the order of the units')
    # an initialiser is the last function of its file
    last = {u['ordinary'][-1].addr for u in us if u['ordinary']}
    game = {f.addr: u['unit'] for u in us for f in u['ordinary']}
    for a in initialisers(m):
        if a in game and a not in last:
            bad.append('0x%x: an initialiser inside of %s' % (a, game[a]))
    # one block of literals for each unit, in order (a file in C, or without that header, has none)
    ro = {u['unit']: places[u['unit']]['.rodata'] for u in us if '.rodata' in places.get(u['unit'], {})}
    first = min(a for a, _ in ro.values())
    end = max(b for _, b in ro.values())
    starts = {a for a, _ in ro.values()}
    of_lib = [d['.rodata'] for u, d in places.items() if u not in ro and '.rodata' in d]
    for x in BLOCK.finditer(m.data, first - m.bias, end - m.bias):
        t = x.start() + m.bias
        if t not in starts and not any(a <= t < b for a, b in of_lib):
            bad.append('0x%x: a block of literals starts inside a unit' % t)
    n, wrong = type_names(m, us, ro)
    bad += wrong + ['no type function could be checked'] * (not n)
    # a literal is used by its own file only; a function without a name need not be static, so its users prove nothing
    uses = {f.addr: [m.reloc_at[a][1] for a in range(f.addr, f.addr + f.size, 4)
                     if a in m.reloc_at and m.reloc_at[a][0] != 1 and isinstance(m.reloc_at[a][1], int)] for f in m.funcs}
    free = shared(m, uses, first, end)
    for u in us:
        lo, hi = ro.get(u['unit'], (0, 0))
        for f in u['funcs']:
            for t in sorted(set(uses[f.addr])):
                if first <= t < end and not lo <= t < hi and not m.sym_at(t):
                    i = bisect.bisect_right(free, (t, 1 << 32)) - 1
                    if i < 0 or t >= free[i][1]:
                        bad.append('0x%x: literal outside of %s, used by %s (0x%x)' % (t, u['unit'], f.demangled, f.addr))
    return bad


def main(a):
    if a and a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    us = load()
    size = lambda fs: sum(f.size for f in fs)              # noqa: E731
    if '--csv' in a:
        w = csv.writer(sys.stdout, lineterminator='\n')
        w.writerow('unit start end functions bytes inline_functions inline_bytes'.split())
        for u in us:
            t = u.get('tail', [])
            w.writerow([u['unit'], '0x%x' % u['start'], '0x%x' % u['end'], len(u['funcs']), size(u['funcs']), len(t), size(t)])
        return 0
    if '--unit' in a:
        for u in us:
            if u['unit'] == a[-1]:
                for f in u['funcs']:
                    print('%s %6d %s' % (f.ref, f.size, f.demangled))
        return 0
    if '--list' in a:
        for u in us:
            print('0x%06x %6d %4d %3d  %-20s %-7s%s' % (
                u['start'], size(u['funcs']), len(u['funcs']), len(u.get('tail', [])), u['unit'], u['name_from'], u['start_from']))
    bad = analyse()
    for b in bad:
        print('CONTRADICTION', b)
    print('%d units; names: %s; starts: %s; %d contradictions' % (
        len(us), *(', '.join('%s %d' % k for k in collections.Counter(u[c] for u in us).most_common())
                   for c in ('name_from', 'start_from')), len(bad)))
    return 1 if bad else 0


if __name__ == '__main__':
    import cap
    cap.limit('units')
    sys.exit(main(sys.argv[1:]))
