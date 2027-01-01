#!/usr/bin/env python3
"""The headers against the game: sizes, places of the members, base classes, virtual tables, inline functions.

    tools/dk.sh python3 tools/check_headers.py                 all headers: one line for each contradiction, then the totals
    tools/dk.sh python3 tools/check_headers.py cObj cModel     these headers, with every inline function that does not match
    -v    also what is still open: inline functions without a body, sizes that are not proven

For each header a small file is compiled that includes only this header (so each header must be complete by itself),
asks the compiler for the size of every class and the place of every member, and defines the virtual functions as empty ones.
The compiler then writes the virtual table and all inline functions of the class, as in the source file that the class belongs to.
Compared:
  - the comment behind a member (/* 0x1F2 */) and its place. Of several members in one line it is that of the first one; in a struct
    or union that is written where its one object stands (`struct Jump { ... } m_Jump;`) the places count from the start of the outer class;
  - the size with config/classes.csv, exact where it says `yes`, else at least that; `/* size 0x.. */` in the header too;
  - the virtual table: every entry, with the name of the function (this includes its parameters and `const`);
  - the base class, by the type_info function;
  - each inline function with the game's code, and their order. The game has one copy of each function, from one unit.
    The compiler does not write them in the same order in every unit. So a header of another unit may have them in
    another order, if the header of the unit that the copies come from (config/functions.csv) gives the game's order, or another
    header that includes this one.
A class with virtual functions whose table the compiler does not write here is NOT COMPARED and counts as a contradiction. Of a class
without virtual functions only the size, the members and those inline functions are compared that the game has a copy of.
An inline function can come out different in the small file, because of what stands in front of it or because the game's copy was made
with other options. It is right, and counted apart (-v names it), when it matches in the source file that the game's copy comes from
(as_in_its_unit()), or, without such a file, with the options of the sound code (other_options()). Nothing else is excused.
An inline function that the linker took out of the main program is no contradiction when a source file shows it (taken_out()).
A class with virtual functions has no other inline functions than those in the game: the compiler writes all of them.
"""
import argparse
import collections
import concurrent.futures as cf
import csv
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import cc  # noqa: E402
import demangle as D  # noqa: E402
import given  # noqa: E402
import heavy  # noqa: E402
import image as im  # noqa: E402
import objcmp  # noqa: E402
import typeinfo  # noqa: E402

OUT = os.path.join(ROOT, 'build', 'check_headers')
WORDS = {'return', 'if', 'for', 'while', 'switch', 'else', 'do', 'case', 'goto', 'delete', 'new'}


def blank(t):
    """Comments away, but not the ones with a place or a size."""
    t = re.sub(r'/\*(?! (?:0x|size))(?:(?!\*/).)*\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S)
    return re.sub(r'//[^\n]*', '', t)


class Class:
    def __init__(self, name, line, key):
        self.name, self.line, self.key = name, line, key
        self.members, self.virtuals, self.size, self.bases = [], [], None, []
        self.virtual = self.destructor = self.copy = self.template = False     # what its own body shows
        self.pure, self.methods = set(), set()                                 # names: declared with `= 0`, all others
        self.slots = set()                                                     # of the virtual ones
        self.bodies = set()                                                    # names of the functions with a body in the class
        self.inside = None                                                     # (class around it, name of its one object there)
        self.made = []                                                         # constructors: (parameters, has a body)


def base_names(t):
    """The names of the base classes in what stands behind the colon; of a template only its name."""
    while re.search(r'<[^<>]*>', t):
        t = re.sub(r'<[^<>]*>', '', t)
    return [re.findall(r'\w+', x)[-1] for x in t.split(',') if re.search(r'\w', x)]


def read(text, templates=None):
    """The classes of a header: members with a place, virtual functions that are declared only, the size. The templates go into `templates`."""
    out, stack = [], []                                    # stack: (Class, depth of its body)
    space = []                                             # namespaces: their depth; what stands in one is only for the templates
    depth, pend = 0, None
    lines = blank(text).split('\n')
    template = ns = False
    for no, ln in enumerate(lines, 1):
        code = re.sub(r'/\*.*?\*/', '', ln)
        code = re.sub(r'"(\\.|[^"\\])*"', '""', code)
        if re.match(r'\s*#', ln):
            continue
        if re.match(r'\s*template\b', code):
            template = True
        ns = ns or re.match(r'\s*namespace\b', code) is not None
        m = re.match(r'\s*(?:template <[^>]*> )?(class|struct|union)\s+(?:__attribute__\S+\s+)?(\w+)\s*(?::\s*(.*?))?\s*(\{.*)?$', code)
        if m and not code.rstrip().endswith(';'):
            pend = Class(m[2], no, m[1])
            pend.bases = base_names(m[3] or '')
            pend.template = template or bool(stack) and stack[-1][0].template      # also what stands in one: it has no name without the arguments
        cls = stack[-1][0] if stack and stack[-1][1] == depth else None
        if cls:
            x = re.search(r'/\* 0x([0-9A-Fa-f]+)', ln)
            y = re.match(r'\s*/\* size 0x([0-9A-Fa-f]+)( or more)?', ln)
            if y:
                cls.size = (int(y[1], 16), bool(y[2]))
            decl = code.strip()
            if x and decl.endswith(';') and not decl.startswith(('static', 'virtual', 'typedef')):
                first = re.sub(r'<[^<>]*>', '', decl).split(',')[0].rstrip(';') + ';' if '(' not in decl else decl
                n = re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*;$', first) or re.search(r'\(\*(\w+)', decl)
                b = re.search(r':\s*\d+\s*;$', decl)
                if n and not b:
                    cls.members.append((n[1], int(x[1], 16), no))
            cls.virtual |= re.match(r'virtual\b', decl) is not None
            m = re.search(r'(operator\s*\S+?|~?\w+)\s*\(', decl)
            if m:
                (cls.pure if re.match(r'virtual\b.*\)\s*(const\s*)?=\s*0\s*;$', decl) else cls.methods).add(m[1])
                if decl.startswith('virtual'):
                    cls.slots.add(m[1])
                if not decl.endswith(';'):
                    cls.bodies.add(m[1])
            m = re.match(r'(?:inline\s+)?%s\s*\((.*?)\)\s*(;|:|\{|$)' % cls.name.split('::')[-1], decl)
            if m:
                cls.made.append((m[1], m[2] != ';'))
            cls.copy |= re.match(r'(inline\s+)?%s\s*\(\s*const\s+%s\s*&' % (cls.name, cls.name), decl) is not None
            cls.destructor |= re.match(r'(virtual\s+)?~\w+\s*\(', decl) is not None
            if re.match(r'virtual\b', decl) and decl.endswith(';') and not re.search(r'=\s*0\s*;$', decl):
                cls.virtuals.append(decl)
        for i, ch in enumerate(code):
            if ch == '{':
                depth += 1
                if ns:
                    space.append(depth)
                    ns = False
                if pend:
                    pend.name = '::'.join([c.name for c, _ in stack if c] + [pend.name])
                    if not pend.template and not space:
                        out.append(pend)
                    elif not space and templates is not None:
                        templates.append(pend)
                    stack.append((pend, depth))
                    pend, template = None, False
            elif ch == '}':
                if stack and stack[-1][1] == depth:
                    c, _ = stack.pop()
                    m = re.match(r'\}\s*(\w+)\s*;', code[i:])
                    if m and stack:                        # what lies between them has no name
                        c.inside = stack[-1][0], m[1]
                if space and space[-1] == depth:
                    space.pop()
                depth -= 1
            elif ch == ';' and not pend:
                template = False
    return out


def path_of(name):
    return os.path.join(ROOT, 'include', name + '.h')


def header_names():
    return sorted(x[:-2] for x in os.listdir(os.path.join(ROOT, 'include')) if x.endswith('.h'))


def all_classes(_memo={}):
    """{name: Class} of all headers, the templates too: a base class may stand in another header."""
    if not _memo:
        for x in header_names():
            with open(path_of(x), encoding='utf-8') as f:
                more = []
                for c in read(f.read(), more) + more:
                    _memo.setdefault(c.name, c)
    return _memo


def line_of(c, known):
    """The class and all classes it is derived from."""
    out, todo = [], [c]
    while todo:
        c = todo.pop()
        if c not in out:
            out.append(c)
            todo += [known[b] for b in c.bases if b in known]
    return out


def has_table(c, known):
    """A class with virtual functions, its own or of a base; or one that has a virtual table in the game."""
    return any(x.virtual for x in line_of(c, known)) or is_virtual(c.name)


def pure_ones(c, known):
    """The names of its functions, also of a base, that have only a declaration with `= 0`: with one of them no object can be made."""
    out = set()
    for b in c.bases:
        out |= pure_ones(known[b], known) if b in known else set()
    return out - c.methods | c.pure


def ways(i, c, known):
    """The compiler writes a virtual table, and with it the inline functions, only where the first virtual function without a body is
    defined, or, when all have one, where an object is made or destroyed. So: functions that do this, the best one first: the
    constructor, as the game's files have it; a copy; the destructor (the table of the base may replace the one of the class there)."""
    out, short = [], c.name.split('::')[-1]
    new = '::new (to) ' + c.name
    if not pure_ones(c, known):
        for args, body in c.made:
            l = [re.sub(r'\s*=.*', '', x).strip() for x in args.split(',') if x.strip() not in ('', 'void')]
            if body and all(re.search(r'\w$', x) for x in l):
                out.append('void *use_%d(%s) { return %s(%s); }' % (i, ', '.join(['Here *to'] + l), new, ', '.join(re.search(r'\w+$', x)[0] for x in l)))
        if not c.made:
            out.append('void *use_%d(Here *to) { return %s; }' % (i, new))
    out += ['%s::%s(%s) { }' % (c.name, short, re.sub(r'\s*=[^,]*', '', args)) for args, body in c.made if not body][:1]
    if not pure_ones(c, known):
        out.append('void *use_%d(Here *to, const %s *p) { return %s(*p); }' % (i, c.name, new))
    if any(x.destructor for x in line_of(c, known)):
        out.append('void use_%d(%s *p) { p->%s::~%s(); }' % (i, c.name, c.name, short))
    return out


def start(c):
    """Where the places in the comments of its members count from, as C++."""
    return ' + (unsigned)&((%s *)0)->%s' % (c.inside[0].name, c.inside[1]) + start(c.inside[0]) if c.inside else ''


def copies(c, table):
    """{function with a body in the class: its names in the game} for those that the compiler writes only where they are called;
    those in the virtual table come with it."""
    out = collections.defaultdict(list)
    for x in places_of(c.name):
        p = D.parse(x)
        if p.base in c.bodies and p.kind == 'func' and not (table and p.base in c.slots):
            out[p.base].append(x)
    return out


def test_file(name, classes, known=None, tried=None):
    """The text of the file that is compiled for a header. tried: {class: number of its ways() that did not compile}; the file
    keeps in `tried` what it uses."""
    tried = {} if tried is None else tried
    known = dict(all_classes() if known is None else known, **{c.name: c for c in classes})
    w = ['#define private public', '#define protected public', '#include "%s.h"' % name, '']
    for i, c in enumerate(classes):
        w.append('extern "C" { extern unsigned S%d[]; unsigned S%d[] = {sizeof(%s), %s}; }' % (
            i, i, c.name, ', '.join('(unsigned)&((%s *)0)->%s%s' % (c.name, m, start(c)) for m, _, _ in c.members) or '0'))
    for i, c in enumerate(classes):
        if len(c.name.split('::')) > 1 and not c.virtuals:
            continue
        for v in c.virtuals:
            m = re.match(r'virtual\s+(.*?)([~\w]+|operator\s*\S+?)\s*\((.*)\)\s*(const)?\s*;$', v)
            if m:
                w.append('%s%s::%s(%s)%s { }' % (m[1], c.name, m[2], m[3], ' const' if m[4] else ''))
    bases = {b.name for c in classes for b in line_of(c, known)[1:]}       # what is destroyed with a class derived from it: as in the game's files
    w += ['struct Here;', 'inline void *operator new(unsigned int, Here *p) { return p; }']
    for i, c in enumerate(classes):
        if not c.virtuals and has_table(c, known) and c.name not in bases:
            w += ways(i, c, known)[tried.setdefault(c.name, 0):][:1]
    w.append('void keep(...);')
    for i, c in enumerate(classes):
        for f, l in sorted(copies(c, has_table(c, known)).items()):
            x = 'void keep_%d_%s() { keep(&%s::%s); }' % (i, f, c.name, f)
            if len(l) == 1 and x not in tried:             # its address, so that the compiler writes it
                w.append(x)
    return '\n'.join(w) + '\n'


def not_compared(classes, tables, known=None):
    """The classes with virtual functions whose virtual table is not in `tables` [names of classes]: nothing was compared of
    their virtual functions, whatever else was right."""
    known = dict(all_classes() if known is None else known, **{c.name: c for c in classes})
    return [c.name for c in classes if has_table(c, known) and c.name not in tables]


def sizes(_memo={}):
    if not _memo:
        with open(os.path.join(ROOT, 'config', 'classes.csv'), newline='') as f:
            for r in csv.DictReader(f):
                if r['size']:
                    _memo[r['class']] = (int(r['size'], 0), r['sure'] == 'yes')
    return _memo


def places(name, _memo={}):
    """[(image, address)] where a function or table stands in the game."""
    if not _memo:
        for nm in im.names():
            for s in im.load(nm).symbols:
                if s.kind in ('global', 'weak'):
                    _memo.setdefault(s.name, []).append((nm, s.addr))
        for a, n in given.names('main').items():               # the main program has few symbols: the names of config/
            _memo.setdefault(n, []).append(('main', a))
        for t in typeinfo.scan().tables:                       # two classes have a second copy of their table, so no name in config/
            l = _memo.setdefault('_vt$' + typeinfo.codes()[t.cls], [])
            if t.first and ('main', t.addr) not in l:
                l.append(('main', t.addr))
    return _memo.get(name, [])


def places_of(cls, _memo={}):
    """The names of the functions of a class in the game."""
    if not _memo:
        places('')
        for x in places.__defaults__[0]:
            p = D.parse(x) if '__' in x or x.startswith('_$_') else None
            if p and p.cls and p.kind != 'typeinfo_func':
                _memo.setdefault(p.cls, []).append(x)
    return _memo.get(cls, [])


def taken_out(_memo=[]):
    """The functions that the linker took out of the files of the main program: shown by a source file whose other functions
    all stand in their places (progress.removed())."""
    if not _memo:
        import progress
        out, every = set(), []
        for d, dirs, files in os.walk(os.path.join(ROOT, 'src')):
            dirs[:] = [x for x in dirs if x != 'modules']
            every += [os.path.relpath(os.path.join(d, x), ROOT).replace(os.sep, '/') for x in sorted(files) if x.endswith('.cpp')]

        def built(src):
            try:
                return cc.compile(src).obj
            except cc.CompileError:
                return None
        with cf.ThreadPoolExecutor(8) as ex:
            for src, obj in zip(every, ex.map(built, every)):
                out |= progress.removed(src, obj) if obj is not None else set()
        _memo.append(out)
    return _memo[0]


def original(nm, _memo={}):
    if nm not in _memo:
        _memo[nm] = objcmp.Original(nm)
    return _memo[nm]


def unit_of(addr, _memo={}):
    """The unit that the copy of a function in the main program comes from."""
    if not _memo:
        with open(os.path.join(ROOT, 'config', 'functions.csv'), newline='') as f:
            for r in csv.DictReader(f):
                if r['image'] == 'main':
                    _memo[int(r['addr'], 16)] = r['unit']
    return _memo.get(addr)


def out_of_order(l):
    """The first place of [(address, function)] that is not in the game's order, or None."""
    return next((k for k in range(1, len(l)) if l[k][0] < l[k - 1][0]), None)


def is_virtual(name, _memo=set()):
    if not _memo:
        for nm in im.names():
            _memo |= {D.parse(s.name).cls for s in im.load(nm).symbols if s.name.startswith('_vt$') and s.kind != 'import' and D.parse(s.name)}
        _memo |= {D.parse(x).cls for x in given.names('main').values() if x.startswith('_vt$') and D.parse(x)}
    return name in _memo


def entries(o, sec, at, off=None):
    """The names in a virtual table: of the section of our object (from off on, when it has more), of the game's table at (image, address)."""
    img, had = im.load(at[0]), given.names('main') if at[0] == 'main' else {}
    theirs = [img.sym_at(x) if isinstance(x, int) else x for x in img.vtable(at[1])]
    return [ref.sym for k, ref in sorted(o.refs(sec).items()) if off is None or off <= k < off + 8 * len(theirs)], \
        [had.get(int(x[5:], 16), x) if re.match(r'func_[0-9A-F]{8}$', str(x)) else x for x in theirs]


def built_unit(at, _memo={}):
    """The object of the source file that the game's copy of a function of the main program comes from, or None."""
    unit = unit_of(at[1]) if at[0] == 'main' else None
    src = 'src/%s.cpp' % unit
    if src not in _memo:
        _memo[src] = None
        if unit and os.path.exists(os.path.join(ROOT, src)):
            try:
                _memo[src] = objcmp.Obj(cc.compile(src).obj)
            except cc.CompileError:
                pass
    return _memo[src]


def as_in_its_unit(sym, at):
    """Does the same inline function, compiled as a part of the source file of the game's copy, match? What stands in front of it in a file
    decides which type_info functions are written into others, and the main program is compiled with -g, which the small file is not: two
    `nop` in updateBoundRadius() come from that."""
    o = built_unit(at)
    if o is None or sym not in o.where:
        return False
    org = original(at[0])
    return objcmp.compare(o, sym, org, org.img.func(at[1]), {}).match


def other_options(src, sym, at):
    """The options of source files that have their own (the sound code: a `bool` of four bytes) with which the inline function matches, or None.
    The game has one copy of each, and this one can come from such a file."""
    org = original(at[0])
    for fl in sorted({u['cflags'] for u in cc.config().get('units', {}).values() if 'cflags' in u}):
        try:
            o = objcmp.Obj(cc.compile(src, flags=fl).obj)
        except cc.CompileError:
            continue
        if sym in o.where and objcmp.compare(o, sym, org, org.img.func(at[1]), {}).match:
            return fl
    return None


def class_in_its_unit(cls):
    """The same for a whole class: its virtual table, and every function of it that the file writes. -> number of the functions, 0: no."""
    code = typeinfo.codes().get(cls, '%d%s' % (len(cls), cls))
    at, tf = places('_vt$' + code), places('__tf' + code)
    o = built_unit(tf[0]) if at and tf else None
    if o is None or '_vt$' + code not in o.where:
        return 0
    sec, off = o.where['_vt$' + code]
    ours, theirs = entries(o, sec, at[0], off)
    fs = [x for x in o.where if not x.startswith('_vt$') and (x == '__tf' + code or D.parse(x) and D.parse(x).cls == cls) and places(x)]
    return len(fs) if ours == theirs and fs and all(as_in_its_unit(x, places(x)[0]) for x in fs) else 0


def check(name):
    """(header, [contradictions], [open points], Counter, {class: its functions here, when they are in the game's order},
    [(class, unit of the game's copies, functions, contradiction if no header gives the game's order)], {classes whose virtual table was compared})"""
    bad, todo, n = [], [], collections.Counter()
    in_order, other = {}, []
    p = path_of(name)
    with open(p, encoding='utf-8') as f:
        text = f.read()
    cs = read(text)
    src = os.path.join(OUT, name + '.cpp')
    r, tried = None, {}
    while not r:
        t = test_file(name, cs, None, tried)
        if not os.path.exists(src) or open(src, encoding='utf-8').read() != t:
            with open(src, 'w', encoding='utf-8') as f:
                f.write(t)
        try:
            r = cc.compile(cc.rel(src))
        except cc.CompileError as e:
            errors = [x for x in str(e).split('\n') if re.match(r'\S+:\d+: (?!warning)', x)]
            lines = t.split('\n')
            at = {int(x[1]) for x in (re.match(r'\S*%s\.cpp:(\d+):' % name, x) for x in errors) if x}
            again = [c.name for i, c in enumerate(cs) if c.name in tried and any(
                x in ways(i, c, all_classes())[tried[c.name]:][:1] for x in (lines[k - 1] for k in at if k <= len(lines)))]
            again += [x for x in (lines[k - 1] for k in at if k <= len(lines)) if x.startswith('void keep_')]      # overloaded
            if not again:
                return name, ['%s.h does not compile:\n    ' % name + '\n    '.join(errors[:6] or str(e).split('\n')[:9])], [], n, in_order, other, set()
            for x in again:                                    # another way to make an object of it; not_compared() names it if there is none
                tried[x] = tried.get(x, 0) + 1
    o = objcmp.Obj(r.obj)
    n['headers'] += 1
    for i, c in enumerate(cs):
        n['classes'] += 1
        shn, off = o.where['S%d' % i]
        v = struct.unpack_from('<%dI' % (1 + max(1, len(c.members))), o.data[shn], off)
        for (m, at, no), x in zip(c.members, v[1:]):
            n['members'] += 1
            if x != at:
                bad.append('%s.h:%d: %s::%s is at 0x%X, the comment says 0x%X' % (name, no, c.name, m, x, at))
                break
        want = sizes().get(c.name)
        if not c.members and not c.size and not c.bases:   # its members are not written yet
            n['classes without members'] += 1
            todo.append('%s: no members yet' % c.name)
        elif want and (v[0] != want[0] if want[1] else v[0] < want[0]):
            bad.append('%s: size 0x%X, in the game %s0x%X' % (c.name, v[0], '' if want[1] else 'at least ', want[0]))
        if c.size and (v[0] < c.size[0] if c.size[1] else v[0] != c.size[0]):
            bad.append('%s: size 0x%X, its comment says 0x%X' % (c.name, v[0], c.size[0]))
        n['sizes proven' if want and want[1] else 'sizes not proven'] += 1
    order = {}
    fmap = {}
    tables = set()
    code = [typeinfo.codes().get(c.name, '%d%s' % (len(c.name), c.name)) for c in cs if not c.copy]
    made = {'__%sRC%s' % (x, x) for x in code}             # copy constructors that no header has: use() makes the compiler write them
    unnamed = {}                                           # {our name of a virtual function that has none in the game: its place}
    for sec, nm in sorted(enumerate(o.names), key=lambda x: not x[1].startswith('.gnu.linkonce.d._vt$')):      # the tables first
        if nm.startswith('.gnu.linkonce.d._vt$'):
            sym = nm[len('.gnu.linkonce.d.'):]
            at = places(sym)
            if not at:
                bad.append('%s: the game has no virtual table of that class' % sym)
                continue
            ours, theirs = entries(o, sec, at[0])
            for k, (a, b) in enumerate(zip(ours, theirs)):      # a method without a name yet: its number must be that of its entry
                if re.match(r'func_[0-9A-F]{8}$', str(b)) and re.match(r'vfunc_%02d__' % k, str(a)):
                    unnamed[a] = [(at[0][0], int(b[5:], 16))]
                    ours[k] = b
                    n['virtual functions without a name'] += 1
            tables.add(D.parse(sym).cls)
            n['virtual tables'] += 1
            if ours != theirs:
                k = next((k for k, (a, b) in enumerate(zip(ours, theirs)) if a != b), min(len(ours), len(theirs)))
                bad.append('%s: entry %d is %s, in the game %s (%d entries, the game %d)' % (
                    sym, k, ours[k] if k < len(ours) else '-', theirs[k] if k < len(theirs) else '-', len(ours), len(theirs)))
        elif nm.startswith('.gnu.linkonce.t.'):
            sym = nm[len('.gnu.linkonce.t.'):]
            at = places(sym) or unnamed.get(sym)
            p_ = D.parse(sym)
            if sym in made:
                continue
            if not at and sym in taken_out():
                n['inline functions that the linker removed'] += 1
                continue
            if not at:
                bad.append('%s: the game has no such inline function' % (D.demangle(sym) or sym))
                continue
            org = original(at[0][0])
            f = org.img.func(at[0][1])
            res = objcmp.compare(o, sym, org, f, fmap)
            kind = 'type names' if p_ and p_.kind == 'typeinfo_func' else 'inline functions'
            if not res.match and as_in_its_unit(sym, at[0]):
                n[kind + ' that match only as a part of the file of the game\'s copy'] += 1
                todo.append('%s: matches only as a part of %s.cpp' % (D.demangle(sym) or sym, unit_of(at[0][1])))
                continue
            fl = None if res.match or at[0][0] == 'main' and unit_of(at[0][1]) else other_options(cc.rel(src), sym, at[0])
            if fl:
                n[kind + ' that match only with the options of other files'] += 1
                todo.append('%s: matches only with %s' % (D.demangle(sym) or sym, fl))
                continue
            n[kind + (' that match' if res.match else ' that do not match')] += 1
            if not res.match:
                n['=' + sym] += 1
                bad.append('%s: %.1f%% [%s] %s' % (D.demangle(sym) or sym, res.score, res.cls, res.detail))
            if p_ and p_.cls and at[0][0] == 'main' and not re.search(r'keep_\d+_%s\(' % re.escape(p_.base), t):     # of these we make the order
                order.setdefault(p_.cls, []).append((at[0][1], sym))
    for c in cs:                                           # what the compiler writes only where it is called from
        had = {x for x in places_of(c.name) if D.parse(x).base in c.bodies}
        for x in sorted(had - {k[len('.gnu.linkonce.t.'):] for k in o.names}):
            n['inline functions with a copy in the game that were not compared'] += 1
            todo.append('%s: not compared' % D.demangle(x))
    for x in not_compared(cs, tables):
        k = class_in_its_unit(x)
        if k:
            n['classes that were compared only as a part of the file of the game\'s copy'] += 1
            tables.add(x)
            todo.append('%s: its table and %d functions match, compared only in the source file of the game\'s copy' % (x, k))
            continue
        n['classes that were NOT COMPARED'] += 1
        bad.append('%s: NOT COMPARED: the compiler wrote no virtual table and no inline functions of it here' % x)
    for c, l in order.items():
        k = out_of_order(l)
        funcs = {s for _, s in l}
        if k is None:
            in_order[c] = funcs
            continue
        text_ = '%s: %s stands behind %s, in the game before it' % (c, D.demangle(l[k][1]), D.demangle(l[k - 1][1]))
        units = {unit_of(a) for a, _ in l}
        unit = units.pop() if len(units) == 1 else None
        if unit and unit != name:
            other.append((c, unit, funcs, text_))
        else:
            bad.append(text_)
    for m in re.finditer(r'^\s*(inline .*?); /\* inline, not written yet(?:, return type \?)? \*/', text, re.M):
        n['inline functions without a body'] += 1
        todo.append('%s: %s' % (name, m[1]))
    return name, bad, todo, n, in_order, other, tables


def templates_seen(name, tables, done):
    """Was a virtual table of a class of this template compared, here or by a header that was not asked for?"""
    if any(x.startswith(name + '<') for x in tables):
        return True
    for h in header_names():
        if h not in done:
            with open(path_of(h), encoding='utf-8') as f:
                if name + '<' in f.read() and any(x.startswith(name + '<') for x in check(h)[6]):
                    return True
    return False


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('headers', nargs='*')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    os.makedirs(OUT, exist_ok=True)
    names = [os.path.basename(x)[:-2] if x.endswith('.h') else x for x in a.headers] or \
        header_names()
    sizes(), places(''), is_virtual('')
    if len(names) > 1:                                      # once, before the workers begin: each of them would do it again
        taken_out()
    total, wrong = collections.Counter(), 0
    in_order, other, tables = {}, [], set()
    with heavy.places(500, 'check_headers.py'):
        for name, bad, todo, n, seen, others, compared in heavy.run(check, names):
            in_order[name] = seen
            other += others
            tables |= compared
            total += n
            wrong += len(bad)
            for x in bad:
                print(x)
            if a.v:
                for x in todo:
                    print('open: ' + x)
    def elsewhere(unit, want):
        """Does the header of the unit the copies come from, or another one that has the class too, give the game's order?"""
        for h in [unit] + sorted(x for x in header_names() if x != unit):
            if h not in in_order:
                p = path_of(h)
                if not os.path.exists(p):
                    continue
                with open(p, encoding='utf-8') as f:
                    if h != unit and want[0] not in f.read():
                        continue
                in_order[h] = check(h)[4]
            if want[1] <= in_order[h].get(want[0], set()):
                return True
        return False
    for c, unit, funcs, text in other:
        if elsewhere(unit, (c, funcs)):
            total['classes with a function in another place than in the unit of the game\'s copy'] += 1
        else:
            wrong += 1
            print(text)
    for x in names:                                        # a template has a virtual table only as the base of a class, often in another header
        more = []
        with open(path_of(x), encoding='utf-8') as f:
            read(f.read(), more)
        for c in more:
            if has_table(c, all_classes()):
                if templates_seen(c.name, tables, names):
                    total['templates'] += 1
                else:
                    total['classes that were NOT COMPARED'] += 1
                    wrong += 1
                    print('%s<>: NOT COMPARED: no header makes a class of this template' % c.name)
    with open(os.path.join(OUT, 'wrong.txt'), 'w') as f:   # for tools/headers.py --forms
        f.write(''.join(k[1:] + '\n' for k in total if k[0] == '='))
    print(', '.join('%d %s' % (v, k) for k, v in total.items() if k[0] != '='))
    print('check_headers: %s' % ('OK' if not wrong else '%d contradictions' % wrong))
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
