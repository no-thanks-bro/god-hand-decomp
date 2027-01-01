#!/usr/bin/env python3
"""Compiled object -> the object that is linked: compares it with the file's place in the game and fills the gaps.

    tools/dk.sh python3 tools/deadstrip.py OBJ --unit cModel [--partial] [-v] -o OUT        (a step of build.ninja)
    tools/dk.sh python3 tools/deadstrip.py --notes                    the wrong leftovers of all files of main in the last build, and what was taken out of those without -g
    tools/dk.sh python3 tools/deadstrip.py OBJ --module r001 --unit r001 [--partial] -o OUT

How the original linker put a module together: the .text of every file, the runtime library, and behind it the
sections `.gnu.linkonce.t.*`, one for every inline or template function, and the first copy of each only. Virtual
tables (`.gnu.linkonce.d._vt$*`) stand in the same way behind all other .data. So the compiler's object of a module's file can
be linked nearly as it is. Every function and table that is not compiled yet has a section of the same name in the
assembly, which stands behind all compiled files on the linker's command line (tools/split.py, tools/modsplit.py): it
counts only as long as no compiled file has it.

The main program is different. (Not its files without -g, those of the sound, tools/cc.py: their inline functions have sections as in a module. The game has them behind
the libraries, and the unused ones disappeared without a leftover. inline() compares the first word by word and names the others, with -v and in --notes; one that is used is
an error.) Its inline functions stand in .text among the others, where the compiler wrote them
(tools/ps2as.py --inline-in-text), and its linker took out the functions that nobody uses and every copy but the first of
an inline function. It cut whole units of 8 bytes, and a function starts at a multiple of 8. So one with an odd number of
instructions left its last instruction and the padding word behind (`residue` in tools/image.py), one with an even number nothing:

    addiu $sp, $sp, 0x10        the delay slot of the removed function's `jr $ra`
    nop                         padding

The padding behind the last function of a file belongs to no function. When nothing is left of the next file either, the last function seems to leave nothing:
probably the linker cut both in one piece. This rule rests on two cases only, the ends of ColiseumBattle and Quaternion_2, and is a guess; for it speaks that the
word is there in all 14 files that end so and whose next file has a function. It decides only what strip() says about such an end, never a byte of the result.

strip() does the same with the functions in .text:
  - a global or weak function stays when the game has its name in this file, a static one also when a function or table
    that stays uses it. Everything else goes, and calls to it go to the copy in another file;
  - behind each function follow the leftovers that the game has there. They are compared with those that the removed functions
    of the source give. "WRONG after F": what they give is not in the game, so a removed function is not right yet. The other
    differences (-v) are removed functions that the source does not have;
  - a variable without a file (the objects of the type information, for one) becomes a reference to its name;
  - the linker kept every copy of a virtual table, and its name leads to the first one. When that stands in another
    file, the copy here keeps its bytes and the name becomes a reference (copies());
  - literals, tables and variables of removed functions stay. An address in a static variable that only they used
    was never filled in.

Checked here, an error stops the build:
  - the functions in .text are those of the file in the game, in its order. A static function has no name in the
    game (func_...): only its place counts. In main its name can be a given one (tools/given.py);
  - every inline function and virtual table that the compiler wrote is in the game, a table with the same entries.
    An inline function belongs to the first file that has it (column `inline` of config/units.csv and
    config/module_sections.csv); the copy in a later file is taken out here;
  - a complete file has all its inline functions, and each section has the size of its place.

A file that is not complete (--partial). None in src/ is; the tests and trials with a part of a file use it. Such a file has macros in the place of
what is missing, INCLUDE_ASM(name), INCLUDE_INLINE(name, size) or INCLUDE_DATA:
  - each INCLUDE_ASM left a function of two words, which gets the code of the game, in a module with its relocations;
  - its inline functions need no line in a module: those that the compiler does not write come from the assembly;
  - in main they stand in .text, so one that is not written yet needs its line, INCLUDE_INLINE with name and size. It is put where
    the game has it (waiting()): a function of this file, of this size, behind all ordinary ones. All others are compared;
  - every written function must already be the game's: the same size and words;
  - .data, .rodata (also the jump tables of its inline functions, `.gnu.linkonce.r.NAME`) and .bss come from the game's file, so the object's own go: a variable with a name becomes a
    reference to that name (its contents are compared here), a literal or static variable the address that the
    game's code has at the same instruction (tools/progress.py compares what stands there).
"""
import argparse
import functools
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import given  # noqa: E402
STUB = 0x00DEC0DE                                       # first word of an INCLUDE_ASM or INCLUDE_INLINE; the second is 0 or the size
LOCAL, GLOBAL, WEAK = 0, 1, 2
FUNC, SECTION = 2, 3
ABS = 0xFFF1
SHARED = 0xFFF2, 0xFF03                                 # variables without a file (COMMON and the small ones, .scommon)
R32, R26, HI16, LO16 = 2, 4, 5, 6
MASK = {R32: 0, R26: 0xFC000000, HI16: 0xFFFF0000, LO16: 0xFFFF0000}     # what the linker leaves of a field
# the places of the sections of their own: (row of the table of units, section) -> what their names begin with
ONCE = {('inline', '.text'): '.gnu.linkonce.t.', ('inline', '.data'): '.gnu.linkonce.d.', ('inline', '.rodata'): '.gnu.linkonce.r.', ('vtables', '.data'): '.gnu.linkonce.d.',
        ('vtables', '.gcc_except_table'): '.gnu.linkonce.d.'}      # in a module they can stand behind the exception table too
SECTIONS = ('.text', '.data', '.rodata', '.bss')        # of a compiled object, besides those of inline functions


class Error(Exception):
    pass


class Elf:
    """A relocatable MIPS object with REL sections, taken apart and written again."""

    def __init__(self, data):
        if data[:7] != b'\x7fELF\x01\x01\x01':
            raise Error('not a little-endian ELF32 object')
        self.head = bytearray(data[:52])
        off, = struct.unpack_from('<I', data, 32)
        n, names = struct.unpack_from('<2H', data, 48)
        self.sh = [list(struct.unpack_from('<10I', data, off + 40 * i)) for i in range(n)]
        self.body = [bytearray(data[s[4]:s[4] + s[5]]) if s[1] not in (0, 8) else bytearray() for s in self.sh]
        self.name = [self.cstr(names, s[0]) for s in self.sh]
        self.symtab = next(i for i, s in enumerate(self.sh) if s[1] == 2)
        self.strtab = self.sh[self.symtab][6]
        self.index = {}                                     # name -> symbol, see symbol()
        b = self.body[self.symtab]
        self.syms = [list(struct.unpack_from('<3I2BH', b, k)) for k in range(0, len(b), 16)]
        self.rels = {s[7]: [list(struct.unpack_from('<2I', self.body[i], k)) for k in range(0, len(self.body[i]), 8)]
                     for i, s in enumerate(self.sh) if s[1] == 9}
        self.relsec = {s[7]: i for i, s in enumerate(self.sh) if s[1] == 9}
        if any(s[1] == 4 for s in self.sh):
            raise Error('RELA sections are not supported')

    def cstr(self, sec, off):
        b = self.body[sec]
        return b[off:b.index(b'\0', off)].decode('latin-1')

    def sym_name(self, s):
        return self.cstr(self.strtab, s[0])

    def rename(self, s, name):
        s[0] = len(self.body[self.strtab])
        self.body[self.strtab] += name.encode('latin-1') + b'\0'
        self.index = {}

    def symbol(self, name):
        """Index of a symbol with this name, a new undefined one if there is none."""
        if not self.index:
            self.index = {self.sym_name(s): k for k, s in enumerate(self.syms) if s[3] >> 4 != LOCAL}
        if name not in self.index:
            index = self.index
            self.syms.append([0, 0, 0, GLOBAL << 4, 0, 0])
            self.rename(self.syms[-1], name)
            self.index = index
            index[name] = len(self.syms) - 1
        return self.index[name]

    def drop(self, sec):
        """Take out a section of its own with the function or table in it: the name becomes a reference to another file's copy."""
        names, = struct.unpack_from('<H', self.head, 50)
        self.sh[sec][0], self.sh[sec][2], self.sh[sec][5] = len(self.body[names]), 0, 0      # ld would count a copy by its name
        self.body[names] += b'.dropped\0'
        self.name[sec], self.body[sec] = '.dropped', bytearray()
        if sec in self.rels:
            self.rels[sec] = []
        for s in self.syms:
            if s[5] == sec and s[3] & 15 != SECTION:
                s[1:] = [0, 0, GLOBAL << 4, 0, 0]

    def need_rels(self, sec):
        """A section without relocations gets a list for them."""
        if sec in self.rels:
            return
        names, = struct.unpack_from('<H', self.head, 50)
        name = '.rel' + self.name[sec]
        self.sh.append([len(self.body[names]), 9, 0, 0, 0, 0, self.symtab, sec, 4, 8])
        self.body[names] += name.encode('latin-1') + b'\0'
        self.body.append(bytearray())
        self.name.append(name)
        self.rels[sec], self.relsec[sec] = [], len(self.sh) - 1
        struct.pack_into('<H', self.head, 48, len(self.sh))

    def pack(self):
        self.body[self.symtab] = bytearray(b''.join(struct.pack('<3I2BH', *s) for s in self.syms))
        for t, r in self.rels.items():
            self.body[self.relsec[t]] = bytearray(b''.join(struct.pack('<2I', *x) for x in r))
        out = bytearray(self.head)
        for s, b in zip(self.sh, self.body):
            if s[1] == 0:
                continue
            out += bytes(-len(out) % max(4, s[8]))
            s[4] = len(out)
            if s[1] != 8:
                s[5] = len(b)
                out += b
        out += bytes(-len(out) % 4)
        struct.pack_into('<I', out, 32, len(out))
        return bytes(out + b''.join(struct.pack('<10I', *s) for s in self.sh))


def word(b, o):
    return struct.unpack_from('<I', b, o)[0]


def signed(w):
    return (w & 0xFFFF ^ 0x8000) - 0x8000


def once(lines, prefix, owner=None):
    """The assembly of the inline functions or the virtual tables: each one in the section that the compiler gives it.
    owner: {label of a jump table: its inline function}, the section has the function's name."""
    out, name = [], None
    flags = 'ax' if prefix.endswith('.t.') else 'aw'
    for x in lines:
        w = x.split()
        if w and w[0] in ('glabel', 'weaklabel', 'dlabel', 'weakdlabel') and not name:
            name = w[1]
            out += ['', '.section "%s%s", "%s"' % (prefix, (owner or {}).get(name, name), flags), '.align 3' if flags == 'ax' else '']
        if name:
            out.append(x.strip() if x.startswith('.align') else x)
        if w and w[0] in ('endlabel', 'enddlabel') and w[1] == name:
            name = None
    return out


def unit_info(m, unit, places, tables, tail, names, target):
    """What fit() has to know of a file: functions, inline: [[name, address, size]] in order; once: the inline
    functions of all files, tables: {virtual table: (address, size)}, sections: {section: (start, end)}, data: {variable: address};
    elsewhere(name, size) -> the bytes of a variable of main, wherever it stands: a static member of a template has a section of its own;
    entry(address) -> the names of what a word of a table points to; why(name): a remark on a name that is not in once.
    tables: where the virtual tables stand, [(start, end)]; tail: the file's part of the inline functions; names: {address: [(name, weak)]}"""
    inside = lambda a: any(x <= a < y for k, (x, y) in places.items() if k != '.text')  # noqa: E731
    rows = lambda lo, hi: [[f.name, f.addr, f.size] for f in m.funcs if lo <= f.addr < hi]  # noqa: E731
    table = {names[a][0][0]: (a, b - a) for lo, hi in tables for here in [sorted(a for a in names if lo <= a < hi)] for a, b in zip(here, here[1:] + [hi])}
    kinds = {x.name: x.kind for x in m.symbols}
    where = {n: a for a, ns in names.items() for n, _ in ns}

    def entry(a):
        n = target(a)
        return {n} | {x for x, _ in names.get(where.get(n), ())} if n else set()

    def why(n):
        return {'import': ' (the module takes it from the main program: it is not inline)',
                'global': ' (there it is an ordinary function: it is not inline)'}.get(kinds.get(n), '')

    def elsewhere(n, size):
        a = None if m.residue is None else next((a for a, x in given.names(m.name).items() if x == n), None)
        return None if a is None else bytes(m.read(a, size))
    return {'functions': rows(*places.get('.text', (0, 0))), 'inline': rows(*tail),
            'once': {n for n, k in kinds.items() if k == 'weak'}, 'tables': table,
            'leftovers': [] if m.residue is None else left(rows(*places.get('.text', (0, 0))), *places.get('.text', (0, 0))),
            'sections': places, 'data': {n: a for a, ns in names.items() if inside(a) for n, _ in ns}, 'entry': entry, 'why': why, 'elsewhere': elsewhere}


def left(rows, lo, hi):
    """The addresses of the leftovers in a file of main: every 8 bytes between its functions, also {0, 0}, left by a removed function that ended with a nop."""
    ends, starts = [lo] + [a + n for _, a, n in rows], [a for _, a, _ in rows] + [hi]
    return [x for a, b in zip(ends, starts) for x in range(a + 7 & ~7, b - 7, 8)]


class Function:
    """A function of the object: its symbol, its place in the object, and the game's function: at, long, name there."""

    def __init__(self, e, k, sec):
        s = e.syms[k]
        self.sym, self.sec, self.lo, self.hi, self.name = k, sec, s[1], s[1] + s[2], e.sym_name(s)
        self.static, self.weak = s[3] >> 4 == LOCAL, s[3] >> 4 == WEAK
        self.stub = s[2] == 8 and word(e.body[sec], s[1]) == STUB
        self.inline = word(e.body[sec], s[1] + 4) if self.stub else 0       # the size in an INCLUDE_INLINE
        self.at = self.long = self.theirs = None

    def game(self, row):
        self.theirs, self.at, self.long = row


def functions(e, sec):
    out = sorted((Function(e, k, sec) for k, s in enumerate(e.syms) if s[5] == sec and s[3] & 15 == FUNC), key=lambda f: f.lo)
    for f, g in zip(out, out[1:] + [None]):
        if f.hi == f.lo or f.hi & 3 or f.lo & 7 or g and g.lo < f.hi:
            raise Error('%s: no size, not at a multiple of 8, or two functions at one place' % f.name)
    return out


def ordinary(e, unit, module, out=None):
    """The functions of .text, each with the game's: the same ones in the same order."""
    if out is None:
        out = functions(e, e.name.index('.text')) if '.text' in e.name else []
    here = unit['functions']
    for i in range(max(len(out), len(here))):
        have, want = out[i] if i < len(out) else None, here[i] if i < len(here) else None
        nameless = want and want[0].startswith('func_')
        given = unit.get('names', {}).get(want[0]) if want else None
        if have and want and (have.name in (want[0], given) or nameless and not given and (have.static or have.stub)):
            have.game(want)
            continue
        if have and nameless and not given and not have.static:
            raise Error('%s stands where the game has %s, a function without a name: it has to be static, or another one is missing' % (have.name, want[0]))
        raise Error('function %d of the file is %s in the game, %s in the source%s' % (
            i + 1, want[0] if want else 'nothing', have.name if have else 'nothing', unit.get('removed', '')))
    return out

def targets(e, text):
    """{(section, number of the relocation): offset in .text} for the fields that name a place in .text without a symbol."""
    out = {}
    for sec, rel in e.rels.items():
        wait, last = [], None
        for i, (off, info) in enumerate(rel):
            s, ty = e.syms[info >> 8], info & 255
            if s[3] & 15 != SECTION or s[5] != text:
                continue
            w = word(e.body[sec], off)
            if ty == R32:
                out[sec, i] = w
            elif ty == R26:
                out[sec, i] = (w & 0x3FFFFFF) << 2
            elif ty == HI16:
                wait.append(i)
            elif ty == LO16:
                if not wait and last is None:
                    raise Error('%lo without %hi')
                last = (word(e.body[sec], rel[wait[-1]][0]) & 0xFFFF) << 16 if wait else last
                for j in wait:
                    out[sec, j] = ((word(e.body[sec], rel[j][0]) & 0xFFFF) << 16) + signed(w)
                out[sec, i], wait = last + signed(w), []
            else:
                raise Error('relocation type %d against .text' % ty)
        if wait:
            raise Error('%hi without %lo')
    return out


def staying(e, text, funcs, target, names):
    """The functions (by symbol) that the linker keeps: those with a name of the game's, and the static ones that they use."""
    owner = lambda off: next((f.sym for f in funcs if f.lo <= off < f.hi), None)     # noqa: E731
    starts, span = {f.lo: f.sym for f in funcs}, {f.sym: f for f in funcs}
    live = todo = {f.sym for f in funcs if f.name in names}
    while todo:
        new = set()
        for sec, rel in e.rels.items():
            for i, (off, info) in enumerate(rel):
                if sec == text and owner(off) not in todo:
                    continue
                t = target.get((sec, i))                    # in a table only whole functions, not the cases of a switch
                k = info >> 8 if t is None else owner(t) if sec == text else starts.get(t)
                if k in span and span[k].static and k not in live:
                    new.add(k)
        live, todo = live | new, new
    return live


def unused(e, text, live, funcs):
    """{section: [relocations]} of the static variables that only removed functions used."""
    label = {}
    for k, s in enumerate(e.syms):
        if 0 < s[5] < len(e.sh) and s[5] != text and s[3] & 15 not in (SECTION, 4) and e.sym_name(s):
            label.setdefault(s[5], []).append((s[1], k))
    item = lambda sec, off: next((k for a, k in sorted(label.get(sec, []), reverse=True) if a <= off), None)     # noqa: E731
    used = set()
    for sec, rel in e.rels.items():
        hi = 0
        for off, info in rel:
            w, ty, s = word(e.body[sec], off), info & 255, e.syms[info >> 8]
            if ty == HI16:
                hi = (w & 0xFFFF) << 16
            if sec == text and not any(f.sym in live and f.lo <= off < f.hi for f in funcs):
                continue
            k = info >> 8 if s[3] & 15 != SECTION else item(s[5], w if ty == R32 else hi + signed(w))
            if sec == text or k != item(sec, off):
                used.add(k)
    return {sec: [r for r in rel for k in [item(sec, r[0])] if k is not None and k not in used and e.syms[k][3] >> 4 == LOCAL]
            for sec, rel in e.rels.items() if e.name[sec] == '.data'}


def waiting(kept, lines, unit, size):
    """kept with the functions of the INCLUDE_INLINE lines among them, each at the game's place, as an empty function in front of the next one."""
    rows, given = unit['functions'], unit.get('names', {})
    place = {n: i for i, r in enumerate(rows) for n in (r[0], given.get(r[0])) if n}
    for f in sorted(lines, key=lambda f: place.get(f.name, 0), reverse=True):
        if f.name not in place:
            raise Error('INCLUDE_INLINE(%s): the game has no function of this name in this file' % f.name)
        i = place[f.name]
        if f.inline != rows[i][2]:
            raise Error('INCLUDE_INLINE(%s): it has %d bytes in the game, not %d' % (f.name, rows[i][2], f.inline))
        last = next((g for g in kept if place.get(g.name, -1) > i and not g.weak and not g.name.startswith('_GLOBAL_$')), None)
        if last:
            raise Error('INCLUDE_INLINE(%s): the game has it in front of %s, where the compiler writes no inline function' % (f.name, last.name))
        k = next((k for k, g in enumerate(kept) if place.get(g.name, -1) > i), len(kept))
        f.lo = f.hi = kept[k].lo if k < len(kept) else size
        kept = kept[:k] + [f] + kept[k:]
    return kept


def strip(e, unit, read, partial, say):
    """What the linker did to a file of main: .text without the functions that nobody uses, with what it left of them."""
    if '.text' not in e.name:
        return
    text = e.name.index('.text')
    funcs, code = functions(e, text), e.body[text]
    lines = [f for f in funcs if f.inline]
    if lines and not partial:
        raise Error('INCLUDE_INLINE in a file that is built as complete')
    funcs = [f for f in funcs if not f.inline]
    here = [unit.get('names', {}).get(f[0], f[0]) for f in unit['functions']]
    target = targets(e, text)
    live = staying(e, text, funcs, target, set(here) | {f[0] for f in unit['functions']})
    kept, gone = [f for f in funcs if f.sym in live], [f for f in funcs if f.sym not in live]
    unit['gone'] = [f.name for f in gone]
    if gone:
        unit['removed'] = ' (taken out, because the game has no function of this name in this file: %s; one that it has without a name needs a given name, tools/given.py)' % ' '.join(
            f.name for f in gone)
    kept = waiting(kept, lines, unit, len(code))
    ordinary(e, unit, None, kept)                           # an error when they are not the game's
    if not partial:
        for sec, rel in unused(e, text, live, funcs).items():
            keep = [(i, r) for i, r in enumerate(e.rels[sec]) if r not in rel]
            moved = {(sec, n): target[sec, i] for n, (i, _) in enumerate(keep) if (sec, i) in target}
            target = {**{k: v for k, v in target.items() if k[0] != sec}, **moved}
            e.rels[sec] = [r for _, r in keep]

    out, new, before = bytearray(), {}, ([], [])
    ends = [unit['sections']['.text'][0]] + [f.at + f.long for f in kept]
    for i, f in enumerate([None] + kept):
        if f:
            out += bytes(-len(out) % 8)
            new[f.sym] = len(out)
            out += struct.pack('<2I', STUB, f.inline) if f.inline else code[f.lo:f.hi]
        lo, up = ends[i], kept[i].at if i < len(kept) else unit['sections']['.text'][1]
        want = [read(a) for a in unit.get('leftovers', ()) if lo <= a < up]
        a, z = f.hi if f else 0, kept[i].lo if i < len(kept) else len(code)
        have = [word(code, g.hi - 4) for g in gone if a <= g.lo < z and g.hi - g.lo & 4 and not (unit.get('empty_after') and g.hi + 4 >= len(code))]
        for w in want:
            out += bytes(-len(out) % 8) + struct.pack('<2I', w, 0)
        have, want = before[0] + have, before[1] + want
        before = have, want
        if i < len(kept) and kept[i].inline:                # on which side of it the removed ones stood is not known
            continue
        before, rest = ([], []), iter(want)
        if have != want:
            say('%safter %s: the source gives [%s], the game has [%s]' % (
                '' if all(any(x == y for y in rest) for x in have) else 'WRONG ', f.name if f else 'the start',
                ' '.join('%08x' % x for x in have), ' '.join('%08x' % x for x in want)))

    def moved(off):
        f = next((f for f in funcs if f.lo <= off < f.hi), None) or next((f for f in funcs if f.hi == off), None)
        return off - f.lo + new[f.sym] if f and f.sym in new else None
    e.body[text] = out
    for sec, rel in e.rels.items():
        keep = []
        for i, (off, info) in enumerate(rel):
            at, t = moved(off) if sec == text else off, target.get((sec, i))
            if at is None:
                continue
            if t is not None:
                n = moved(t)
                if n is None:                               # a table of a removed function: never filled in
                    continue
                w, ty = word(e.body[sec], at), info & 255
                w = n if ty == R32 else w & 0xFC000000 | n >> 2 if ty == R26 else \
                    w & 0xFFFF0000 | (n + 0x8000 >> 16 if ty == HI16 else n & 0xFFFF)
                struct.pack_into('<I', e.body[sec], at, w)
            keep.append([at, info])
        e.rels[sec] = keep
    for s in e.syms:                                        # the linker gave them one place for all files: the name leads there
        if s[5] in SHARED:
            s[1:] = [0, 0, GLOBAL << 4, 0, 0]
    dead = {f.sym for f in gone}
    for k, s in enumerate(e.syms):
        if k in dead:                                       # another file has it, or nobody
            s[1:] = [0, 0, s[3], 0, ABS] if s[3] >> 4 == LOCAL else [0, 0, GLOBAL << 4, 0, 0]
        elif k in new:
            s[1] = new[k]
        elif s[5] == text and s[3] & 15 != SECTION:
            s[1] = moved(s[1]) or 0


def inline(e, unit, read, partial, say):
    """The sections of their own: inline functions and virtual tables. -> the functions that belong to this file; the
    copies of functions that an earlier file has are taken out."""
    out, theirs, gone = [], {f[0]: f for f in unit['inline']}, []
    for i, n in enumerate(e.name):
        if not n.startswith('.gnu.linkonce.') or e.sh[i][1] != 1:
            continue
        kind, n = n[14:16], n[16:]
        if kind == 't.':
            f = functions(e, i)
            if len(f) != 1 or f[0].name != n or f[0].lo:
                raise Error('section of %s: one function was expected' % n)
            if n in theirs:
                f[0].game(theirs[n])
                out += f
            elif n in unit['once'] and not unit.get('apart'):
                e.drop(i)
            elif unit.get('apart'):                          # a file of main without -g: the game has it behind the libraries, or the linker took it out
                if n in unit['apart']:
                    f[0].at, f[0].long = unit['apart'][n], unit['length'](unit['apart'][n])
                    same(e, f[0], read, None)
                else:
                    gone.append(n)
                e.drop(i)
            else:
                raise Error('the source gives an inline function that the game does not have: %s%s' % (n, unit['why'](n)))
        elif kind == 'd.' and n not in unit['tables'] and not n.startswith('_vt$') and unit['elsewhere'](n, len(e.body[i])) is not None:
            if e.rels.get(i) or unit['elsewhere'](n, len(e.body[i])) != bytes(e.body[i]):
                raise Error('%s differs from the game' % n)
            e.drop(i)
        elif kind == 'd.' and unit.get('apart') and n in unit['places']:  # a file of main without -g: the table stands behind the libraries too
            at, ours = unit['places'][n], {off: e.sym_name(e.syms[info >> 8]) for off, info in e.rels.get(i, [])}
            for off in range(0, len(e.body[i]), 4):
                w = read(at + off)
                if ours.get(off, word(e.body[i], off)) != (unit['called'].get(w, 'func_%08X' % w) if off in ours else w):
                    raise Error('%s: another word at 0x%X in the game' % (n, at + off))
            e.drop(i)
        elif kind == 'd.' and n not in unit['tables']:
            raise Error('the source gives a virtual table that the game does not have: %s' % n)
        elif kind == 'r.':                              # the jump tables of an inline function
            if n not in theirs and n in unit['once']:
                e.drop(i)
            elif n not in theirs:
                raise Error('the source gives jump tables of an inline function that the game does not have: %s' % n)
            elif not partial and not unit.get('place'):
                raise Error('the jump tables of %s have no place in a complete file yet (the row `inline` of config/module_sections.csv)' % n)
        elif kind not in ('t.', 'd.'):
            raise Error('unknown section %s' % e.name[i])
    used = {e.sym_name(e.syms[info >> 8]) for i, rel in e.rels.items() if e.sh[i][2] & 2 for _, info in rel}
    for n in gone:                                      # never without a word, and never for one that is needed
        if n in used:
            raise Error('%s is used, but the game has no function of this name%s' % (n, unit['why'](n)))
        say('taken out: %s (inline, not used, no function of the game has this name)' % n)
    unit['gone'] = unit.get('gone', []) + gone
    lost = [n for n in theirs if n not in [f.name for f in out]]
    if lost and not partial:
        raise Error('%d inline functions of the file are not in the source yet: %s (INCLUDE_DATA keeps the file open)' % (len(lost), ' '.join(lost)))
    return out


def check_tables(e, unit):
    """A virtual table must be the game's: size and entries."""
    for i, n in enumerate(e.name):
        if not n.startswith('.gnu.linkonce.d.') or e.sh[i][1] != 1:
            continue
        n, body = n[16:], e.body[i]
        at, size = unit['tables'][n]
        ours = {off: e.sym_name(e.syms[info >> 8]) for off, info in e.rels.get(i, [])}
        for off in range(4, max(size, len(body)), 8):
            want = unit['entry'](at + off) if off < size else set()
            if ours.get(off) not in (want or {None}):
                raise Error('%s: entry %d is %s in the game, %s in the source' % (
                    n, off // 8, ' '.join(sorted(want)) or 'nothing', ours.get(off, 'nothing')))


def copies(e, unit, read):
    """The virtual tables of a complete file of main whose name leads to a copy in another file: the name becomes a
    reference, the bytes stay. The source's table must be the game's, here and there: its length (the last entry is empty),
    every word, every function by its name. One whose name leads to this file must stand at that place.
    unit: places: {virtual table: address}, called: {address: name}, both of all files."""
    for s in e.syms:
        n, (at, size) = e.sym_name(s), s[1:3]
        there = unit['places'].get(n)
        if not n.startswith('_vt$') or s[3] >> 4 == LOCAL or not 0 < s[5] < len(e.sh) or e.name[s[5]] not in SECTIONS or there is None:
            continue
        lo, hi = unit['sections'].get(e.name[s[5]], (0, 0))
        if any(a <= there < z for a, z in unit['sections'].values()):
            if there != lo + at:
                raise Error('%s stands at 0x%X in the game, at 0x%X in the source' % (n, there, lo + at))
            continue
        end = next(a for a in range(there + 12, there + 0x4000, 8) if not read(a)) + 4
        if size != end - there or lo + at + size > hi:
            raise Error('%s has 0x%X bytes, 0x%X in the game' % (n, size, end - there))
        ours = {off - at: e.sym_name(e.syms[info >> 8]) for off, info in e.rels.get(s[5], []) if at <= off < at + size}
        for off in range(0, size, 4):
            here = read(lo + at + off)
            if here != read(there + off):
                raise Error('%s: the game has another table at 0x%X than at 0x%X, where its name leads' % (n, lo + at, there))
            want = unit['called'].get(here, 'func_%08X' % here) if off & 4 and here else '%08x' % here
            w = '%08x' % word(e.body[s[5]], at + off)
            have = ours.get(off, w) if off not in ours or not int(w, 16) else '%s + 0x%s' % (ours[off], w)
            if have != want:
                raise Error('%s: entry %d is %s in the game, %s in the source' % (n, off // 8, want, have))
        s[1:] = [0, 0, GLOBAL << 4, 0, 0]


def same(e, f, read, module):
    """A function of a file that is not complete must already be the game's: size, words, places of the addresses."""
    if f.hi - f.lo != f.long:
        raise Error('%s has 0x%X bytes, 0x%X in the game (tools/try.py shows the difference)' % (f.name, f.hi - f.lo, f.long))
    fields = {off: MASK.get(info & 255, 0xFFFFFFFF) for off, info in e.rels.get(f.sec, []) if f.lo <= off < f.hi}
    for off in range(f.lo, f.hi, 4):
        at = f.at + off - f.lo
        if (word(e.body[f.sec], off) ^ read(at)) & fields.get(off, 0xFFFFFFFF):
            raise Error('%s differs from the game at +0x%X (tools/try.py shows the difference)' % (f.name, off - f.lo))
        if module and (module.reloc(at) is None) != (off not in fields):
            raise Error('%s: at +0x%X only one of game and source has an address' % (f.name, off - f.lo))


def from_game(e, module, read, at):
    """The word of the game at an address and, in a module, its relocation -> (word, symbol << 8 | type or None, addend)"""
    r = module and module.reloc(at)
    if not r:
        return read(at), None, 0
    ty, name, add = r
    w = read(at) & MASK[ty]
    w |= add >> 2 & 0x3FFFFFF if ty == R26 else add + 0x8000 >> 16 & 0xFFFF if ty == HI16 else \
        add & 0xFFFF if ty == LO16 else add & 0xFFFFFFFF
    return w, e.symbol(name) << 8 | ty, add


def code_of(e, f, read, module):
    """The bytes of a function in a file that is not complete, and its relocations [[offset in it, info]]: an INCLUDE_ASM
    as the game has it; else the source's own, but literals and variables of this file at the game's address."""
    if f.stub:
        got = {o: from_game(e, module, read, f.at + o) for o in range(0, f.long, 4)}
        rel = [(o, r & 255, r >> 8) for o, (_, r, _) in got.items() if r is not None]
        if rel:
            import mkrel                                # the linker wants every %hi in front of its %lo
            rel = mkrel.first_free_lo(rel, {o: (r >> 8, add) for o, (_, r, add) in got.items() if r is not None})
        return b''.join(struct.pack('<I', w) for w, _, _ in got.values()), [[o, s << 8 | ty] for o, ty, s in rel]
    body, rel = bytearray(e.body[f.sec][f.lo:f.hi]), []
    for off, info in e.rels.get(f.sec, []):
        if not f.lo <= off < f.hi:
            continue
        s = e.syms[info >> 8]
        if s[5] and s[3] & 15 != FUNC and (s[3] >> 4 == LOCAL or s[3] & 15 == SECTION):
            w, info, _ = from_game(e, module, read, f.at + off - f.lo)
            struct.pack_into('<I', body, off - f.lo, w)
        if info is not None:
            rel.append([off - f.lo, info])
    if module and any(info & 255 == HI16 for _, info in rel):
        import mkrel                                    # the assembler may have put a %hi in front of a %lo of another function
        key = {o: module.reloc(f.at + o)[1:] for o, _ in rel}
        rel = [[o, s << 8 | ty] for o, ty, s in mkrel.first_free_lo(sorted((o, i & 255, i >> 8) for o, i in rel), key)]
    return bytes(body), rel if module else own_lo(e, body, rel)


def own_lo(e, body, rel):
    """rel, but a %hi that the assembler put in front of a %lo with another base register stands in front of its own: the first one
    behind it in the code with the same symbol and the register that its lui writes. The linker takes the next %lo of the symbol for a %hi,
    which is the wrong one when two addresses in the same variable are made side by side."""
    rel, name = list(rel), lambda r: e.sym_name(e.syms[r[1] >> 8])
    base = lambda r: word(body, r[0]) >> 21 & 31                # noqa: E731
    for h in [r for r in rel if r[1] & 255 == HI16]:
        reg, i = word(body, h[0]) >> 16 & 31, rel.index(h)
        now = next((r for r in rel[i + 1:] if r[1] & 255 == LO16), None)
        if now is None or base(now) == reg or not name(h):
            continue
        own = min((r for r in rel if r[1] & 255 == LO16 and r[0] > h[0] and base(r) == reg and name(r) == name(h)), default=None)
        if own and not any(word(body, r[0]) >> 16 & 31 == reg for r in rel if r[1] & 255 == HI16 and h[0] < r[0] < own[0]):
            rel.remove(h)
            rel.insert(rel.index(own), h)
    return rel


def check_data(e, unit, bytes_of):
    """The variables with a name that the source of a file defines, which is not complete, against the game's."""
    for s in e.syms:
        a = unit['data'].get(e.sym_name(s))
        if a is None or s[3] >> 4 == LOCAL or not 0 < s[5] < len(e.sh) or e.sh[s[5]][1] == 8 or e.name[s[5]].startswith('.gnu.'):
            continue
        ours, theirs = e.body[s[5]][s[1]:s[1] + s[2]], bytearray(bytes_of(a, s[2]))
        for off, _ in e.rels.get(s[5], []):             # addresses in it: `tools/try.py --data` compares them
            if s[1] <= off < s[1] + s[2]:
                ours[off - s[1]:off - s[1] + 4] = theirs[off - s[1]:off - s[1] + 4] = bytes(4)
        if ours != theirs:
            raise Error('%s differs from the game at byte 0x%X' % (
                e.sym_name(s), next((i for i, (x, y) in enumerate(zip(ours, theirs)) if x != y), len(theirs))))


def without_data(e):
    """The object's own data goes; the linker finds the variables with a name in the game's."""
    own = {i for i, s in enumerate(e.sh) if s[2] & 2 and not s[2] & 4 and (not e.name[i].startswith('.gnu.') or e.name[i].startswith('.gnu.linkonce.r.'))}
    for s in e.syms:
        if s[5] in own and s[3] & 15 != SECTION:
            s[1] = s[2] = 0
            s[3], s[5] = (s[3], ABS) if s[3] >> 4 == LOCAL else (GLOBAL << 4, 0)
    for i in own:
        e.body[i] = bytearray()
        e.sh[i][5] = 0
        if i in e.rels:
            e.rels[i] = []
    for i, n in enumerate(e.name):
        if n.startswith('.gnu.linkonce.r.'):            # empty now: the linker would take it in place of the game's
            e.drop(i)


def fits(e, unit, bytes_of):
    """The sections of a complete file must fill the file's place in the game; behind them only padding."""
    for i, s in enumerate(e.sh):
        if e.name[i] not in SECTIONS or not s[5]:
            continue
        a, z = unit['sections'].get(e.name[i], (0, 0))
        size = s[5] if s[1] == 8 else len(e.body[i])
        rest = max(0, z - a - size)
        if size > z - a or s[1] != 8 and rest and any(bytes_of(a + size, rest)):
            raise Error('%s of the file has 0x%X bytes, 0x%X in the game' % (e.name[i], size, z - a))
    for n, (a, z) in unit['sections'].items():
        if n != '.text' and not any(e.name[i] == n and s[5] for i, s in enumerate(e.sh)) and any(bytes_of(a, z - a)):
            raise Error('the source has no %s, the game 0x%X bytes' % (n, z - a))


def fit(data, unit, bytes_of, partial, module=None, say=lambda s: None):
    """object -> object. unit: unit_info(); bytes_of(address, size) -> the game's bytes; module: tools/modsplit.py's Unit."""
    e = Elf(data)
    read = lambda a: word(bytes_of(a, 4), 0)            # noqa: E731
    for s in e.syms:                                    # the made-up part of the names of static initialisers
        m = re.match(r'_GLOBAL_\$[ID]\$', e.sym_name(s))
        want = [f[0] for f in unit['functions'] if m and f[0].startswith(m.group(0))]
        if want and s[5]:
            e.rename(s, want[0])
    if not module:
        strip(e, unit, read, partial, say)
    elif any(f.inline for i, n in enumerate(e.name) if n.startswith(('.text', '.gnu.linkonce.t.')) and e.sh[i][1] == 1 for f in functions(e, i)):
        raise Error('INCLUDE_INLINE in a module, where an inline function needs no line')
    plain = ordinary(e, unit, module)
    own = inline(e, unit, read, partial, say)
    check_tables(e, unit)
    if not partial:
        if any(f.stub for f in plain):
            raise Error('INCLUDE_ASM in a file that is built as complete')
        fits(e, unit, bytes_of)
        if not module:
            copies(e, unit, read)
        return e.pack()

    check_data(e, unit, bytes_of)
    for f in plain + own:
        if not f.stub:
            same(e, f, read, module)
    done = [(f, *code_of(e, f, read, module)) for f in plain + own]
    if plain:                                           # .text anew, every function at the game's distance
        text, start = plain[0].sec, unit['sections']['.text'][0]
        left = [] if module else unit.get('leftovers', [])
        e.body[text] = bytearray(max([plain[-1].at + plain[-1].long] + [a + 8 for a in left]) - start)
        for a in left:
            struct.pack_into('<I', e.body[text], a - start, read(a))
    for sec in {f.sec for f in plain + own if any(d[0].sec == f.sec and d[2] for d in done)}:
        e.need_rels(sec)
    for sec in {f.sec for f in plain + own}:
        if sec in e.rels:
            e.rels[sec] = []
    for f, body, rel in done:
        at = f.at - start if f in plain else 0
        e.body[f.sec][at:at + len(body)] = body
        if rel:
            e.rels[f.sec] += [[at + o, info] for o, info in rel]
        s = e.syms[f.sym]
        s[1], s[2] = at, len(body)
        if f.stub and f.name != f.theirs:
            e.rename(s, f.theirs)
    without_data(e)
    return e.pack()


@functools.lru_cache(None)
def partial(src):
    """Does a source file still have an INCLUDE_ASM, INCLUDE_INLINE or INCLUDE_DATA?"""
    with open(os.path.join(ROOT, src), encoding='utf-8') as f:
        return re.search(r'^\s*INCLUDE_(ASM|INLINE|DATA)\b', f.read(), re.M) is not None


def notes():
    """The wrong leftovers and the inline functions taken out of files without -g, as the steps of the last build have written them down.
    The wrong ones and their number come last, so that the end of a long list has them."""
    wrong = []
    for d, _, files in sorted(os.walk(os.path.join(ROOT, 'build', 'src'))):
        for x in sorted(x for x in files if x.endswith('.notes') and os.path.exists(os.path.join(ROOT, 'src', os.path.relpath(d, os.path.join(ROOT, 'build', 'src')), x[:-6] + '.cpp'))):
            with open(os.path.join(d, x), encoding='utf-8') as f:
                rows = [r for r in f.read().split('\n') if r]
            wrong += [r for r in rows if ': WRONG' in r]
            print(''.join('leftovers: %s\n' % r for r in rows if ': WRONG' not in r), end='')
    print(''.join('leftovers: %s\n' % r for r in wrong) + 'leftovers: %d wrong' % len(wrong))
    return 0


def main():
    if sys.argv[1:] == ['--notes']:
        return notes()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('obj')
    ap.add_argument('--unit', required=True)
    ap.add_argument('--module')
    ap.add_argument('-o', '--out', required=True)
    ap.add_argument('--partial', action='store_true', help='the source still has INCLUDE_ASM, INCLUDE_INLINE or INCLUDE_DATA')
    ap.add_argument('-v', action='store_true', help='also the leftovers that no function of the source gives')
    a = ap.parse_args()
    import image
    if a.module:
        import modsplit
        u = module = modsplit.Unit(a.module, a.unit)
    else:
        import split
        u, module = split.Unit(a.unit), None
    with open(a.obj, 'rb') as f:
        data = f.read()
    say = []
    try:
        new = fit(data, u.info, lambda at, n: u.m.data[at - u.m.bias:at - u.m.bias + n], a.partial, module, say.append)
    except Error as x:
        print('%s%s: %s' % (a.unit, ' in ' + a.module if a.module else '', x), file=sys.stderr)
        return 1
    image.save(a.out, new)
    wrong = ['%s: %s' % (a.unit, x) for x in say if x.startswith('WRONG')]
    if not module:
        image.save(a.out[:-2] + '.notes', ''.join('%s: %s\n' % (a.unit, x) for x in say if x.startswith(('WRONG', 'taken out'))))
    for x in ['%s: %s' % (a.unit, x) for x in say] if a.v else wrong:
        print(x, file=sys.stderr)
    return 0


if __name__ == '__main__':
    sys.exit(main())
