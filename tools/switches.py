#!/usr/bin/env python3
"""Rewrite the text that funcasm.py gives to m2c, so that the draft shows the `switch`es of the source.

    text = switches.rewrite(text, void)        used by funcasm.py --draft; void: the function returns nothing

The compiler tests the cases of a switch without a table one by one, in a tree of comparisons. m2c writes such a tree as nested `if`s with
jumps. Here each tree is followed for every value, and a table takes its place; m2c knows tables. An instruction that the compiler has copied from the
target of a jump into its delay slot goes back to the target. The meaning stays the same: what a path through the tree leaves in a
register that is still read stands in front of the target.
"""
import re

LINE = re.compile(r'^/\* (\w+) (\w+) (\w+) \*/\s+(\S+)\s*(.*)$')
LIKELY = {'beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'beqzl', 'bnezl', 'bc1tl', 'bc1fl'}
COND = {'beq', 'bne', 'beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez', 'beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'beqzl', 'bnezl'}
FCOND = {'bc1t', 'bc1f', 'bc1tl', 'bc1fl'}
STORES = {'sb', 'sh', 'sw', 'sd', 'sq', 'swc1', 'sdc1', 'sqc2', 'mtc1', 'ctc1', 'mult', 'div', 'divu', 'multu', 'jr', 'jalr', 'mtlo', 'mthi', 'qmtc2', 'qmtc2.ni'}
ARGS = {'$a%d' % i for i in range(8)}
BIG = 0x7FFFFF00
MAXRANGE = 0x400


def num(s):
    try:
        return int(s, 0)
    except ValueError:
        return None


class Ins:
    __slots__ = 'word op args text labels'.split()

    def __init__(self, word, op, args, labels=()):
        self.word, self.op, self.args, self.labels = word, op, args, list(labels)

    def target(self):
        return self.args[-1] if self.op in COND or self.op in FCOND or self.op == 'b' else None

    def dest(self):
        if self.op in STORES or self.op in COND or self.op in FCOND or self.op in ('b', 'nop', 'jal', 'j') or not self.args:
            return None
        return self.args[0] if self.args[0] != '$zero' else None

    def reads(self):
        a = self.args if self.dest() is None else self.args[1:]
        r = set(re.findall(r'\$\w+', ' '.join(a)))
        if self.op in ('movz', 'movn'):
            r.add(self.args[0])
        return r


def ins(op, *args):
    return Ins('', op, list(args))


class Text:
    def __init__(self, text):
        self.head, self.code, self.rest, self.tables = [], [], [], {}
        lines, labels, k = text.split('\n'), [], 0
        while k < len(lines) and not lines[k].startswith('glabel'):
            self.head.append(lines[k])
            k += 1
        self.head.append(lines[k])
        for k in range(k + 1, len(lines)):
            m = LINE.match(lines[k])
            if lines[k].startswith('endlabel'):
                self.rest = lines[k:]
                break
            if m:
                args = [x.strip() for x in m.group(5).split(',')] if m.group(5).strip() else []
                self.code.append(Ins(m.group(3), m.group(4), args, labels))
                labels = []
            else:
                labels.append(lines[k].replace('jlabel', '').strip(' :'))
        cur = None
        for x in self.rest:
            if x.startswith('dlabel'):
                cur = x.split()[1]
            elif cur and x.strip().startswith('.word .L'):
                self.tables.setdefault(cur, []).append(x.split()[1])
        self.n = 0
        self.index()

    def index(self):
        self.at = {l: i for i, c in enumerate(self.code) for l in c.labels}
        self.refs = {}
        for c in self.code:
            if c.target():
                self.refs[c.target()] = self.refs.get(c.target(), 0) + 1
        for t in self.tables.values():
            for l in set(t):
                self.refs[l] = self.refs.get(l, 0) + 1

    def label(self, i):
        c = self.code[i]
        if not c.labels:
            self.n += 1
            c.labels.append('.LX%07X' % self.n)
            self.at[c.labels[0]] = i
        return c.labels[0]

    def is_delay(self, i):
        return i > 0 and (self.code[i - 1].target() is not None or self.code[i - 1].op in ('jr', 'jal', 'jalr', 'j'))

    def ends(self, i):
        """nothing falls into i"""
        return i > 1 and self.is_delay(i - 1) and self.code[i - 2].op in ('b', 'jr', 'j')

    def table_of(self, i):
        """targets of the jr at i"""
        for k in range(i - 1, max(-1, i - 14), -1):
            m = re.search(r'%(?:lo|hi)\((jtbl_\w+)\)', ' '.join(self.code[k].args))
            if m:
                return self.tables.get(m.group(1), [])
        return []

    def next(self, i):
        """what can run after i (for a jump: after its delay slot)"""
        c = self.code[i]
        if self.is_delay(i):
            p = self.code[i - 1]
            if p.target() is not None:
                t = [self.at[p.target()]] if p.target() in self.at else []
                return t if p.op == 'b' else t + [i + 1]
            if p.op == 'jr':
                return [] if p.args == ['$ra'] else [self.at[l] for l in self.table_of(i - 1)]
            return [i + 1]
        if c.op in LIKELY:
            return [i + 1, i + 2]
        return [i + 1]

    def live(self, reg, i, void, seen=None):
        """is reg read from i on before it is written"""
        seen, todo = set(), [i]
        while todo:
            i = todo.pop()
            if i in seen or i >= len(self.code):
                continue
            seen.add(i)
            c = self.code[i]
            if reg in c.reads():
                return True
            if self.is_delay(i) and self.code[i - 1].op in ('jal', 'jalr'):
                if c.dest() == reg:
                    if reg in ARGS:
                        return True
                    continue
                if reg in ARGS:
                    return True
                if not reg.startswith('$s'):
                    continue
            if self.is_delay(i) and self.code[i - 1].op == 'jr' and self.code[i - 1].args == ['$ra']:
                if reg == '$v0' and not void and c.dest() != reg:
                    return True
                continue
            if c.dest() == reg:
                continue
            todo += self.next(i)
        return False

    # -- a value of a register: (number, offset to the tested register or 'x' or None, the instruction that set it)
    def pure(self, i, st):
        """(register, value) or None"""
        c = self.code[i]
        a = c.args
        g = lambda r: (0, None, None) if r == '$zero' else st.get(r)
        if c.op == 'nop':
            return ()
        if c.op in ('addiu', 'daddiu', 'ori', 'xori', 'andi', 'slti', 'sltiu', 'sll') and len(a) == 3:
            m = re.match(r'%lo\((jtbl_\w+)\)$', a[2])
            y = g(a[1])
            if m and y and y[0] == ('hi', m.group(1)):
                return a[0], (('tab', m.group(1)), None, i)
            n = num(a[2])
            if n is None or y is None or not isinstance(y[0], int):
                return None
            v, off = y[0], y[1]
            if c.op in ('addiu', 'daddiu'):
                r, o = v + n, off + n if isinstance(off, int) else off
                if isinstance(off, int):
                    self.consts.add(-o)
            elif c.op == 'ori':
                r, o = v | n, 'x' if off is not None else None
            elif c.op == 'andi':
                r, o = v & n, 'x' if off is not None else None
                if off is not None:
                    return None
            elif c.op == 'xori':
                r, o = v ^ n, 'x' if off is not None else None
                if isinstance(off, int):
                    self.consts.add(n - off)
            elif c.op == 'sll':
                r, o = v << n, 'x' if off is not None else None
            else:
                r = int(v < n) if c.op == 'slti' else int((v & 0xFFFFFFFF) < (n & 0xFFFFFFFF))
                o = 'x' if off is not None else None
                if isinstance(off, int):
                    self.consts.add(n - off)
                    self.order = True
            return a[0], (r, o, i)
        if c.op == 'lui':
            m = re.match(r'%hi\((jtbl_\w+)\)$', a[1])
            return a[0], ((('hi', m.group(1)) if m else ('text', i)), None, i)
        if c.op in ('daddu', 'addu', 'move') and (c.op == 'move' or a[2] == '$zero'):
            y = g(a[1])
            return (a[0], (y[0], y[1], i)) if y else None
        if c.op == 'addu':
            x, y = g(a[1]), g(a[2])
            if x and y:
                if isinstance(y[0], int):
                    x, y = y, x
                if isinstance(x[0], int) and isinstance(y[0], tuple) and y[0][0] == 'tab':
                    return a[0], (('item', y[0][1], x[0] // 4), None, i)
            return None
        if c.op == 'lw':
            m = re.match(r'0x0\((\$\w+)\)$', a[1])
            y = st.get(m.group(1)) if m else None
            if y and isinstance(y[0], tuple) and y[0][0] == 'item':
                t = self.tables[y[0][1]]
                return a[0], (('label', t[y[0][2]] if 0 <= y[0][2] < len(t) else None), None, i)
        return None

    def taken(self, c, st):
        """(does it jump, does it depend on the tested register) or None"""
        op = c.op[:-1] if c.op in LIKELY else c.op
        g = lambda r: (0, None, None) if r == '$zero' else st.get(r)
        x = g(c.args[0])
        y = g(c.args[1]) if op in ('beq', 'bne') else (0, None, None)
        if not x or not y or not isinstance(x[0], int) or not isinstance(y[0], int):
            return None
        for p, q in ((x, y), (y, x)):
            if isinstance(p[1], int) and q[1] is None:
                self.consts.add(q[0] - p[1])
        d = x[0] - y[0]
        t = {'beq': d == 0, 'beqz': d == 0, 'bne': d != 0, 'bnez': d != 0, 'blez': d <= 0, 'bgtz': d > 0, 'bltz': d < 0, 'bgez': d >= 0}[op]
        if op in ('blez', 'bgtz', 'bltz', 'bgez'):
            self.order = True
        return t, x[1] is not None or y[1] is not None

    def node(self, i, st, reg):
        """follow pure instructions from i to a test of the register: (index, state) or None"""
        st = dict(st)
        for _ in range(16):
            if i >= len(self.code):
                return None
            c = self.code[i]
            if _ and c.labels and sum(self.refs.get(l, 0) for l in c.labels):
                return None
            if c.op in COND:
                t = self.taken(c, st)
                return (i, st) if t and t[1] else None
            if c.op == 'jr' and st.get(c.args[0]) and isinstance(st[c.args[0]][0], tuple) and st[c.args[0]][0][0] == 'label':
                return i, st
            p = self.pure(i, st)
            if p is None or p and p[0] == reg:
                return None
            if p:
                st[p[0]] = p[1]
            i += 1
        return None

    def walk(self, i, st, reg, nodes):
        """from the test at i: (index where the case begins, state, instructions that ran on the way)"""
        ran = []
        first = True
        for _ in range(64):
            c = self.code[i]
            nodes.add(i)
            if c.op == 'jr':
                t, dst = True, st[c.args[0]][0][1]
                if dst is None:
                    return None
            else:
                t, dst = self.taken(c, st)[0], c.target()
                if dst not in self.at:
                    return None
            if t or c.op not in LIKELY:
                d = self.code[i + 1]
                p = self.pure(i + 1, st)
                if p is None or p and p[0] == reg:
                    if not first:
                        ran.append(i + 1)
                    if d.dest():
                        st.pop(d.dest(), None)
                    if d.dest() == reg:
                        return self.at[dst] if t else i + 2, st, ran
                elif p:
                    st[p[0]] = p[1]
            j = self.at[dst] if t else i + 2
            c2 = self.code[j]
            one = sum(self.refs.get(l, 0) for l in c2.labels) + (0 if self.ends(j) else 1) == 1
            # a test that others jump to begins another switch, unless its condition comes from the tests before it
            n = self.node(j, st, reg) if one or not self.node(j, {reg: st[reg]}, reg) else None
            if not n:
                return j, st, ran
            i, st = n
            first = False
        return None

    def try_tree(self, i, void):
        """the test at i as the root of a tree: does the rewriting, True if it was one"""
        b = i
        while b > 0 and i - b < 60 and not any(self.refs.get(l) for l in self.code[b].labels) and not self.ends(b):
            b -= 1
        cand, want = [], set(self.code[i].reads())
        for k in range(i - 1, b - 1, -1):
            if self.code[k].dest() in want:
                want |= self.code[k].reads()
        want -= {'$zero'}
        for reg in sorted(want):
            self.consts, self.order = set(), False

            def start(val):
                st = {reg: (val, 0, None)}
                for k in range(b, i):
                    if k > b and self.code[k - 1].op in LIKELY:
                        continue
                    p = self.pure(k, st)
                    d = self.code[k].dest()
                    if k > b and self.code[k - 1].op in ('jal', 'jalr'):
                        st = {r: v for r, v in st.items() if r[:2] == '$s'}
                    if d == reg:
                        st = {r: v for r, v in st.items() if v[1] is None}
                        st[reg] = (val, 0, None)
                    elif p:
                        st[p[0]] = p[1]
                    elif d:
                        st.pop(d, None)
                return st
            last = [k for k in range(b, i) if self.code[k].dest() == reg]
            unsigned = bool(last) and self.code[last[-1]].op in ('lbu', 'lhu')
            t = self.taken(self.code[i], start(0))
            if not t or not t[1]:
                continue
            self.consts, self.order = set(), False
            nodes, done, res = set(), None, {}
            ok = True
            kept = set(range(b, i + 2)) if self.code[i].op not in LIKELY else set(range(b, i))

            def go(v):
                w = self.walk(i, start(v), reg, nodes)
                if w is None:
                    raise KeyError
                j, st, ran = w
                extra = [('ran', self.code[k].word, self.code[k].op, tuple(self.code[k].args)) for k in ran]
                for r, x in sorted(st.items()):
                    if r != reg and x[2] is not None and x[2] not in kept and self.live(r, j, void):
                        c = self.code[x[2]]
                        extra.append(('set', c.word, c.op, tuple(c.args)) if not c.reads() - {'$zero'} or not isinstance(x[0], int) else
                                     ('set', '', 'addiu', (r, '$zero', '%#x' % x[0])))
                while j and not self.is_delay(j - 1):          # the same instruction stands in front of the target
                    k = [e for e in extra if e[1] and e[1] == self.code[j - 1].word]
                    if not k:
                        break
                    extra.remove(k[0])
                    j -= 1
                return j, tuple(extra)
            try:
                res[BIG], res[-BIG], res[0] = go(BIG), go(-BIG), go(0)
                for _ in range(20):
                    k = {v + d for v in self.consts for d in (-1, 0, 1)} - set(res)
                    k = {v for v in k if abs(v) < BIG}
                    if not k:
                        break
                    for v in k:
                        res[v] = go(v)
                cs = {v for v in self.consts if abs(v) < BIG - 1}
                lo, hi = min(cs) - 1, max(cs) + 1
                if unsigned and lo < 0:
                    lo = 0
                if len(nodes) < 2 or not self.order or hi - lo > MAXRANGE:
                    continue
                table = {v: res.get(v) or go(v) for v in range(lo, hi + 1)}
            except (KeyError, ValueError):
                continue
            default = res[BIG]
            if not unsigned and res[-BIG] != default:
                continue
            vals = [v for v in table if table[v] != default]
            if len(vals) < 2 or all(self.code[k].op == 'jr' or k == i for k in nodes) and len(nodes) == 2 and any(self.code[k].op == 'jr' for k in nodes):
                continue
            self.build(i, reg, {v: table[v] for v in range(min(vals), max(vals) + 1)}, default)
            return True
        return False

    def build(self, i, reg, table, default):
        names, put = {}, {}
        for w in [default] + list(table.values()):
            if w in names:
                continue
            j, extra = w
            self.label(j)
            if not extra:
                names[w] = self.code[j].labels[0]
                continue
            self.n += 1
            names[w] = '.LX%07X' % self.n
            seq = []
            for e in extra:
                seq.append(Ins(e[1], e[2], list(e[3])))
            seq = seq or [ins('nop')]
            seq[0].labels = [names[w]]
            put.setdefault(j, []).append(seq)
        self.n += 1
        tab = 'jtbl_X%07X' % self.n
        lo = min(table)
        self.tables[tab] = [names[table[v]] for v in sorted(table)]
        c, d = self.code[i], self.code[i + 1]
        new = [ins('move', '$t8', reg)]
        if c.op not in LIKELY:
            new.append(Ins(d.word, d.op, d.args))
        new += [ins('addiu', '$t9', '$t8', '%#x' % -lo), ins('sltiu', '$at', '$t9', '%#x' % len(table)), ins('beqz', '$at', names[default]),
                ins('lui', '$at', '%%hi(%s)' % tab), ins('sll', '$t9', '$t9', '2'), ins('addiu', '$at', '$at', '%%lo(%s)' % tab),
                ins('addu', '$t9', '$t9', '$at'), ins('lw', '$t9', '0x0($t9)'), ins('jr', '$t9'), ins('nop')]
        new[0].labels = c.labels
        out = []
        for k, x in enumerate(self.code):
            if k in put:
                if not self.ends(k) and k:
                    out += [ins('b', x.labels[0]), ins('nop')]
                for n, seq in enumerate(put[k]):
                    out += seq
                    if n + 1 < len(put[k]):
                        out += [ins('b', x.labels[0]), ins('nop')]
            if k == i:
                out += new
            elif k != i + 1:
                out.append(x)
            elif x.labels:                                     # somebody jumps to the delay slot
                out.append(x)
        self.code = out
        self.index()
        self.reach()

    def reach(self):
        seen, todo = set(), [0]
        while todo:
            i = todo.pop()
            if i in seen or i >= len(self.code):
                continue
            seen.add(i)
            todo += self.next(i)
        keep = []
        for i, c in enumerate(self.code):
            if i in seen:
                keep.append(c)
        self.code = keep
        self.index()

    def undo_slots(self, void):
        """a jump to X whose delay slot holds the instruction in front of X"""
        for i, c in enumerate(self.code[:-1]):
            if c.target() in self.at and (c.op == 'b' or c.op in LIKELY or c.op in COND and self.code[i + 1].dest() and
                                          not self.live(self.code[i + 1].dest(), i + 2, void)):
                j, d = self.at[c.target()] - 1, self.code[i + 1]
                if j > 0 and d.op != 'nop' and j != i + 1 and self.code[j].word == d.word and not self.is_delay(j):
                    c.args[-1] = self.label(j)
                    if c.op in LIKELY and c.op != 'b':
                        c.op = c.op[:-1]
                    self.code[i + 1] = Ins('00000000', 'nop', [], d.labels)
        self.index()

    def render(self):
        out = list(self.head)
        tabled = {l for t in self.tables.values() for l in t}
        used = set(self.refs) | tabled
        for i, c in enumerate(self.code):
            for l in c.labels:
                if l in used:
                    out.append('jlabel %s' % l if l in tabled else l + ':')
            out.append('/* %06X %08X %s */  %s%-11s %s' % (4 * i, 4 * i, c.word or '00000000', ' ' if self.is_delay(i) else '', c.op, ', '.join(c.args)))
        out += [x for x in self.rest if x.startswith('endlabel')] + ['', '.section .rodata']
        cur = None
        for x in self.rest[1:]:                                # the other constants
            if x.startswith('dlabel'):
                cur = x.split()[1]
            if cur and cur not in self.tables:
                out.append(x)
        for n, t in self.tables.items():
            if any(n in ' '.join(c.args) for c in self.code):
                out += ['dlabel ' + n] + ['    .word ' + l for l in t]
        return '\n'.join(out) + '\n'


def rewrite(text, void=False):
    t = Text(text)
    if not t.code:
        return text
    t.undo_slots(void)
    i = 0
    while i < len(t.code) and len(t.code) < 60000:
        if t.code[i].op in COND and t.try_tree(i, void):
            i += 1
            continue
        i += 1
    return t.render()


if __name__ == '__main__':
    import sys
    print(rewrite(sys.stdin.read()), end='')
