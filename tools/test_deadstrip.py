#!/usr/bin/env python3
"""Tests of tools/deadstrip.py: the functions that the linker took out of a file of the main program.

    tools/dk.sh python3 tools/test_deadstrip.py

A small file in assembly stands for the compiled one, and what the linker made of it is written here by hand.
Then versions of a real source, each with one thing changed: what tools/progress.py accepts and what it reports.
"""
import csv
import os
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import deadstrip as D  # noqa: E402

BASE = 0x100000
NOP, JR = 0, 0x03E00008
FAILED = []


def check(what, ok, detail=''):
    print('%s %s%s' % ('ok  ' if ok else 'FAIL', what, '' if ok else ': %s' % (detail,)))
    if not ok:
        FAILED.append(what)


def func(name, words, kind='.globl'):
    """words: numbers, or lines of assembly"""
    return ['.align 3', '%s %s' % (kind, name) if kind else '', '.type %s, @function' % name, name + ':'] + [
        '.word 0x%X' % w if isinstance(w, int) else w for w in words] + ['.size %s, %d' % (name, 4 * len(words))]


def assemble(lines):
    with tempfile.TemporaryDirectory() as d:
        s, o = os.path.join(d, 'a.s'), os.path.join(d, 'a.o')
        with open(s, 'w') as f:
            f.write('\n'.join(['.set noat', '.set noreorder', '.text'] + lines) + '\n')
        subprocess.run(['mips-linux-gnu-as', '-EL', '-march=r5900', '-mabi=eabi', '-G0', '-no-pad-sections', '-o', o, s], check=True)
        with open(o, 'rb') as f:
            return f.read()


# the source: (name, words, binding)
KEEP1 = ('keep1__Fv', ['jal helper__Fv', NOP, 'jal inl__3Foo', NOP, JR, NOP], '.globl')
DEAD_ODD = ('dead1__Fv', ['lui $2, %hi(text)', 'lw $2, %lo(text)($2)', JR, NOP, 0x27BD0010], '.globl')      # leaves its last word
DEAD_EVEN = ('dead2__Fv', ['jal lonely__Fv', NOP, JR, 0x27BD0020], '.globl')                              # leaves nothing
LONELY = ('lonely__Fv', [JR, NOP, 0x24020009], '')                                                       # static, used by a removed one alone
HELPER = ('helper__Fv', [JR, 0x24020005], '')                                                           # static, used by one that stays
TABLED = ('tabled__Fv', [JR, 0x24020006], '')                                                           # static, used by a table alone
INLINE = ('inl__3Foo', [JR, NOP, 0x24020007], '.weak')                                                  # an earlier file has it
KEEP2 = ('keep2__Fv', ['jal helper__Fv', NOP, JR, 0x24020008], '.globl')
SOURCE = [KEEP1, DEAD_ODD, LONELY, DEAD_EVEN, HELPER, TABLED, INLINE, KEEP2]
DATA = ['.data', '.globl table', '.type table, @object', 'table: .word tabled__Fv, helper__Fv', '.size table, 8',
        '.section .rodata', 'text: .word 0x64616564', '.text', '.comm shared, 8, 8']

# the game: (address, name, words) and the leftovers; {R} = a field of the linker
GAME = [(0x00, 'keep1__Fv', [0x0C000000 | (BASE + 0x28) >> 2, NOP, 0x0C000000 | 0x200000 >> 2, NOP, JR, NOP]),
        (0x28, 'func_00100028', [JR, 0x24020005]),
        (0x30, 'func_00100030', [JR, 0x24020006]),
        (0x40, 'keep2__Fv', [0x0C000000 | (BASE + 0x28) >> 2, NOP, JR, 0x24020008])]
LEFT = {0x18: 0x27BD0010, 0x20: 0x24020009, 0x38: 0x24020007}
END = 0x50


def game(left=LEFT):
    b = bytearray(END)
    for at, _, ws in GAME:
        struct.pack_into('<%dI' % len(ws), b, at, *ws)
    for at, w in left.items():
        struct.pack_into('<I', b, at, w)
    return b


def unit(left=LEFT, functions=None):
    names = {'func_00100028': 'helper__Fv', 'func_00100030': 'tabled__Fv'}
    return {'functions': functions or [[n, BASE + a, 4 * len(w)] for a, n, w in GAME], 'names': names, 'inline': [], 'once': set(), 'tables': {},
            'leftovers': sorted(BASE + a for a in left), 'sections': {'.text': (BASE, BASE + END), '.data': (0x300000, 0x300008), '.rodata': (0x300010, 0x300014)},
            'data': {}, 'places': {}, 'called': {}, 'entry': None, 'why': lambda n: ''}


def fit(source, partial=False, left=LEFT, info=None):
    b, say = game(left), []

    def read(a, n):
        if a < BASE + END:
            return bytes(b[a - BASE:a - BASE + n])
        return bytes(n)
    e = D.Elf(D.fit(assemble([x for f in source for x in func(*f)] + DATA), info or unit(left), read, partial, say=say.append))
    return e, say


def linked(e):
    """.text with its fields filled in; every name has an address."""
    text = e.name.index('.text')
    b, off = bytearray(e.body[text]), {'inl__3Foo': 0x200000}
    for o, info in e.rels.get(text, []):
        s, w = e.syms[info >> 8], D.word(b, o)
        name = e.sym_name(s)
        a = BASE + s[1] if s[5] == text else off[name]
        assert info & 255 == D.R26, 'only calls stay in this file'
        struct.pack_into('<I', b, o, w & 0xFC000000 | (((w & 0x3FFFFFF) << 2) + a) >> 2)
    return bytes(b)


def refused(what, text, *a, **k):
    try:
        fit(*a, **k)
        check('refused: ' + what, False, 'it was accepted')
    except D.Error as x:
        check('refused: ' + what, text in str(x), x)


def changed(name, words):
    return [(n, words if n == name else w, k) for n, w, k in SOURCE]


def waiting():
    """INCLUDE_INLINE: the line stands anywhere in the source, the function comes from the game's file, at its place."""
    made = lambda n, size=8: (n, [D.STUB, size], '.weak')     # noqa: E731
    game2 = unit(functions=[[n if n != 'func_00100030' else 'late__3Foo', a, z] for n, a, z in unit()['functions']])
    # the game: keep1, helper, late (inline), keep2 (inline here), as the compiler writes them behind the ordinary functions
    source = [f for f in SOURCE if f is not TABLED and f is not KEEP2] + [KEEP2[:2] + ('.weak',)]
    want = bytes(game())
    DATA[3] = DATA[3].replace('tabled__Fv', 'late__3Foo')
    try:
        for what, src in (('in front', [made('late__3Foo')] + source), ('behind', source + [made('late__3Foo')]), ('at its place', source[:-1] + [made('late__3Foo'), source[-1]])):
            e, say = fit(src, True, info=dict(game2))
            s = [s for s in e.syms if e.sym_name(s) == 'late__3Foo']
            check('INCLUDE_INLINE %s: the code of the game' % what, linked(e) == want and not say, (linked(e).hex(' ', 4), say))
            check('INCLUDE_INLINE %s: its name leads to the place' % what, len(s) == 1 and s[0][1:3] == [0x30, 8] and s[0][3] == D.WEAK << 4 | D.FUNC, s)
        two = [made('late__3Foo'), made('keep2__Fv', 16)] + source[:-1]
        e, _ = fit(two, True, info=dict(game2))
        check('INCLUDE_INLINE: two of them', linked(e) == want, linked(e).hex(' ', 4))
        for size in (0x00DEC0DE, 4, 12, 16):
            refused('INCLUDE_INLINE with a wrong size (%d)' % size, 'it has 8 bytes in the game, not %d' % size, [made('late__3Foo', size)] + source, True, info=dict(game2))
        ordinary = source[:-1] + [KEEP2]
        refused('INCLUDE_INLINE in front of an ordinary function', 'in front of keep2__Fv, where', [made('late__3Foo')] + ordinary, True, info=dict(game2))
        stub = source[:-1] + [('keep2__Fv', [D.STUB, 0], '.globl')]
        refused('INCLUDE_INLINE in front of an INCLUDE_ASM', 'in front of keep2__Fv, where', [made('late__3Foo')] + stub, True, info=dict(game2))
        refused('INCLUDE_INLINE of an ordinary function', 'in front of helper__Fv, where', [made('keep1__Fv', 24)] + [f for f in SOURCE if f is not KEEP1], True)
        refused('INCLUDE_INLINE of a function that the file does not have', 'no function of this name in this file', [made('other__3Foo')] + source, True, info=dict(game2))
        refused('INCLUDE_INLINE in a complete file', 'INCLUDE_INLINE in a file that is built as complete', [made('late__3Foo')] + source, info=dict(game2))
        refused('an inline function without a line', 'function 3 of the file is late__3Foo in the game', source, True, info=dict(game2))
        wrong = source[:-1] + [('keep2__Fv', KEEP2[1][:-1] + [0x24020018], '.weak')]
        refused('another inline function that differs, beside an INCLUDE_INLINE', 'keep2__Fv differs from the game at +0xC', [made('late__3Foo')] + wrong, True, info=dict(game2))
        long = source[:-1] + [('keep2__Fv', KEEP2[1] + [NOP], '.weak')]
        refused('another inline function that is too long, beside an INCLUDE_INLINE', 'keep2__Fv has 0x14 bytes', [made('late__3Foo')] + long, True, info=dict(game2))
    finally:
        DATA[3] = DATA[3].replace('late__3Foo', 'tabled__Fv')
    with tempfile.TemporaryDirectory(dir=os.path.join(D.ROOT, 'build')) as d:
        for line, open_ in (('INCLUDE_INLINE(late__3Foo, 8);', True), ('INCLUDE_ASM(a);', True), ('INCLUDE_DATA', True), ('/* INCLUDE_INLINE */', False)):
            with open(os.path.join(d, 'a.cpp'), 'w') as f:
                f.write('int a;\n%s\n' % line)
            D.partial.cache_clear()
            check('a file with the line %s is %s' % (line, 'not complete' if open_ else 'complete'), D.partial(os.path.join(d, 'a.cpp')) == open_)


def counted():
    """tools/progress.py on src/cHeap.cpp with one change: only a function that the linker takes out may stay without a comparison.
    The file must have no initialiser: the name of that function contains the path of the source."""
    import cc
    import progress as P
    src = 'src/cHeap.cpp'
    with open(os.path.join(D.ROOT, src), encoding='utf-8') as f:
        text = f.read()
    with open(P.FUNCTIONS, newline='', encoding='utf-8') as f:
        named = next(r['name'] for r in csv.DictReader(f) if r['image'] == 'main' and r['name'].endswith('__Fv') and r['name'][:-4].isidentifier() and
                     not r['name'].startswith('func_') and r['name'].count('__') == 1)
    work = os.path.join(D.ROOT, 'build', 'test_deadstrip')
    os.makedirs(work, exist_ok=True)

    def version(old, new):
        """-> (how many functions match, [the others], [texts of those that are not compared])"""
        if old and text.count(old) != 1:
            return None, ['not once in the source: ' + old], []
        p = os.path.join(work, 'version.cpp')
        with open(p, 'w', encoding='utf-8') as f:
            f.write(text.replace(old, new) if old else text + new)
        c = cc.compile(p, image='main')
        out, lost, *_ = P.comparison((src, 'main', {}, c.key, c.obj))
        return sum(ok for _, ok, _ in out), [t for _, ok, t in out if not ok], lost
    try:
        n, bad, lost = version('', '')
        check('counted: the source as it is', n and not bad and not lost, (n, bad, lost))
        got = version('', 'int notInTheGame(int a) {\n    return a * 3;\n}\nstatic int alsoNot(int a) {\n    return a * 5;\n}\n')
        check('counted: removed functions are accepted and count nothing', got == (n, [], []), got)
        got = version('align) * num;', 'align) + num;')
        check('counted: a function that differs', got[0] == n - 1 and len(got[1]) == 1, got)
        whole = 'u32 cPool::getSize(u32 size, u32 num, u32 align) {\n    return alignUp(size + sizeof(LINK), align) * num;\n}\n'
        got = version(whole, '')
        check('counted: a function that is missing', any('0x2a96c0' in t for t in got[2]), got)
        got = version(whole, whole.replace('cPool::getSize', 'wrongName').replace('LINK', 'cPool::LINK'))
        check('counted: a function under a wrong name', any('0x2a96c0' in t for t in got[2]), got)
        got = version(whole, whole + 'int notInTheGame(int a) {\n    return a * 3;\n}\n')
        check('counted: a removed function between the others', got == (n, [], []), got)
        # INCLUDE_INLINE: the compiler's own object with the line of a function that the source has not: neither counted nor asked for
        got = version(whole, '__asm__(".text\\n\\t.align 3\\n\\t.weak getSize__5cPoolUiUiUi\\n\\t.ent getSize__5cPoolUiUiUi\\ngetSize__5cPoolUiUiUi:\\n"\n'
                      '        "\\t.word 0x00DEC0DE\\n\\t.word 32\\n\\t.end getSize__5cPoolUiUiUi\\n\\t.rdata\\n\\t.text");\n')
        check('counted: an INCLUDE_INLINE counts as not done', got == (n - 1, [], []), got)
        got = version('', 'void %s() {\n}\n' % named[:-4])
        check('counted: a function that the game has in another file (%s)' % named, len(got[2]) == 1 and named in got[2][0] and 'another file' in got[2][0], got)
    finally:
        shutil.rmtree(work, ignore_errors=True)


def main():
    if sys.argv[1:]:
        print(__doc__)
        return 0
    e, say = fit(SOURCE)
    got, want = linked(e), bytes(game())
    check('a complete file: the code of the game, leftovers included', got == want, (got.hex(' ', 4), want.hex(' ', 4)))
    check('a complete file: nothing to say about its leftovers', not say, say)
    d = e.name.index('.data')
    at = [D.word(e.body[d], o) + (e.syms[i >> 8][1] if e.syms[i >> 8][3] & 15 != D.SECTION else 0) for o, i in e.rels[d]]
    check('a table points to the new places', at == [0x30, 0x28], at)
    inl = [s for s in e.syms if e.sym_name(s) == 'inl__3Foo']
    check("a later copy of an inline function: the name of the first file's one", len(inl) == 1 and inl[0][5] == 0 and inl[0][3] >> 4 == D.GLOBAL, inl)
    shared = [s for s in e.syms if e.sym_name(s) == 'shared']
    check('a variable without a file: only its name', len(shared) == 1 and shared[0][5] == 0 and shared[0][3] >> 4 == D.GLOBAL, shared)
    check('literals of removed functions stay', bytes(e.body[e.name.index('.rodata')]) == b'dead')

    say = fit([KEEP1, ('extra__Fv', [JR, NOP, 0x27BD0030], '.globl')] + SOURCE[1:])[1]
    check('one leftover too many in the source: WRONG', len(say) == 1 and say[0].startswith('WRONG after keep1__Fv'), say)
    say = fit(SOURCE, left={**LEFT, 0x18: 0x27BD0050})[1]
    check('another leftover in the game: WRONG', len(say) == 1 and say[0].startswith('WRONG after keep1__Fv'), say)
    e, say = fit([f for f in SOURCE if f is not LONELY])
    check('a removed function that the source does not have: told, not wrong', len(say) == 1 and say[0].startswith('after keep1__Fv'), say)
    check('a removed function that the source does not have: still the code of the game', linked(e) == want)

    last = ('last__Fv', [JR, NOP, 0x27BD0040], '.globl')
    say = fit(SOURCE + [last])[1]
    check('a removed function of odd length at the end, the next file has functions: WRONG', len(say) == 1 and say[0].startswith('WRONG after keep2__Fv'), say)
    e, say = fit(SOURCE + [last], info={**unit(), 'empty_after': True})
    check('the same, and nothing is left of the next file: nothing to say', linked(e) == want and not say, say)
    say = fit([KEEP1, ('extra__Fv', [JR, NOP, 0x27BD0030], '.globl')] + SOURCE[1:], info={**unit(), 'empty_after': True})[1]
    check('that holds for the end only', len(say) == 1 and say[0].startswith('WRONG after keep1__Fv'), say)

    stubbed = [(n, [D.STUB, 0], '.globl') if n in ('keep1__Fv', 'helper__Fv') else (n, w, k) for n, w, k in SOURCE]
    e, say = fit(stubbed, True)
    check('a file with INCLUDE_ASM: the code of the game, leftovers included', linked(e) == want, linked(e).hex(' ', 4))

    for part in (True, False):
        kind = 'with INCLUDE_ASM' if part else 'complete'
        refused('a missing function, ' + kind, 'function 4 of the file is keep2__Fv in the game, nothing', [f for f in SOURCE if f is not KEEP2], part)
        refused('two functions exchanged, ' + kind, 'function 1 of the file', [KEEP2] + [f for f in SOURCE if f is not KEEP2], part)
        refused('a function under another name, ' + kind, 'taken out, because', [('other__Fv', w, k) if n == 'keep2__Fv' else (n, w, k) for n, w, k in SOURCE], part)
    refused('a wrong word', 'keep2__Fv differs from the game at +0xC', changed('keep2__Fv', ['jal helper__Fv', NOP, JR, 0x24020018]), True)
    refused('a wrong length', 'keep2__Fv has 0x14 bytes', changed('keep2__Fv', KEEP2[1] + [NOP]), True)
    refused('a field that is a plain number', 'keep2__Fv differs from the game at +0x0', changed('keep2__Fv', [0x0C000000, NOP, JR, 0x24020008]), True)
    refused('a complete file that is too long', '.text of the file has', changed('keep2__Fv', KEEP2[1] + [NOP, NOP]))
    e, _ = fit(changed('keep2__Fv', ['jal tabled__Fv', NOP, JR, 0x24020008]))
    check('a call to a wrong function is not the code of the game', linked(e) != want)
    e, _ = fit(changed('keep2__Fv', ['jal helper__Fv', NOP, JR, 0x24020018]))
    check('a wrong word in a complete file stays in the result, so that the hash shows it', linked(e) != want)
    rows = [['a', 0x100, 12], ['b', 0x120, 8]]
    check('every 8 bytes between the functions are a leftover', D.left(rows, 0x100, 0x138) == [0x110, 0x118, 0x128, 0x130], D.left(rows, 0x100, 0x138))
    e, say = fit([(n, w[:-1] + [NOP], k) if n == 'dead1__Fv' else (n, w, k) for n, w, k in SOURCE], left={**LEFT, 0x18: NOP})
    check('a removed function that ended with a nop: its leftover is empty and keeps its place', linked(e) == bytes(game({**LEFT, 0x18: NOP})) and not say, say)
    waiting()
    counted()
    print('test_deadstrip.py: %s' % ('%d FAILED' % len(FAILED) if FAILED else 'all passed'))
    return 1 if FAILED else 0


if __name__ == '__main__':
    sys.exit(main())
