"""From the text of m2c (draft_m2c.py) to the text of a function of C++: vectors, locals that only the compiler has, loops, jumps.

    body = function(known, f, text)       the function, or None and the reason
"""
import re

import draft_shape as shape

MEMBER = r'[A-Za-z_]\w*(?:(?:->|\.)\w+|\[\w+\])*'
PURE = {'fabsf', 'cVec', 'fpuSqrt', 'ftoi', 'fpuMin', 'fpuMax', 'if', 'while', 'switch', 'for', 'return', 'fpuTruncate', 'sizeof'}


def ind(l):
    return len(l) - len(l.lstrip(' '))


def calls(s):
    """Does the statement call a function that may change memory?"""
    return any(x not in PURE for x in re.findall(r'(\w+)\(', re.sub(r'"(?:[^"\\]|\\.)*"', '""', s)))


def word(n):
    return re.compile(r'(?<![\w.>])%s\b' % re.escape(n))


def balanced(s):
    d = 0
    for c in s:
        d += (c == '(') - (c == ')')
        if d < 0:
            return False
    return d == 0


def fold(t, decl):
    """Groups of statements that are one inline function in the source."""
    N = r'[^;\n]+'
    P = r'(?P<p>\*?&?\(?[\w>\-.\[\]*() ]*?\)?)'
    # vector = three numbers
    sep = r'(?:->|\.)'
    for _ in range(2):
        t = re.sub(r'(?m)^( *)(\S+?)(->|\.)x = (.*);\n\1\2\3y = (.*);\n\1\2\3z = (.*);\n\1\2\3w = 1\.0f;$', lambda m: '%s%s%s = cVec(%s, %s, %s);' % (
            m[1], '*' if m[3] == '->' else '', m[2], m[4], m[5], m[6]), t)
    # *a = *b without w, with the test that they are not the same
    def same(m):
        i, a, ka, b, kb = m['i'], m['a'], m['ka'], m['b'], m['kb']
        return '%s%s%s = %s%s;\n' % (i, '*' if ka == '->' else '', a, '*' if kb == '->' else '', b)
    three = r'(?P<i>%s)(?P<a>\S+?)(?P<ka>->|\.)x = (?P<b>[^\s;]+?)(?P<kb>->|\.)x;\n *(?P=a)(?P=ka)y = (?P=b)(?P=kb)y;\n *(?P=a)(?P=ka)z = (?P=b)(?P=kb)z;\n'
    def test(m):
        s = same(m)
        return s
    t = re.sub(r'(?m)^(?P<o> *)if \([^\n]* != [^\n]*\) \{\n' + three % ' +' + r' *\}\n', lambda m: m['o'] + same(m).lstrip(' '), t)
    t = re.sub(r'(?m)^' + three % ' *', same, t)
    # a = cVec(b); a += c; d = cVec(a)
    for _ in range(3):
        t = re.sub(r'(?m)^( *)([vmo][0-9A-F]+) = cVec\(\);\n( *)\2 = ', r'\1\2 = ', t)
        t = re.sub(r'(?m)^( *)([vmo][0-9A-F]+) = cVec\((%s)\);\n *\2 ([-+*])= (.*);\n' % N, r'\1\2 = \3 \4 \5;\n', t)
        t = re.sub(r'(?m)^( *)([vmo][0-9A-F]+) = (.*);\n( *)(\S+) = cVec\(\2\);\n', lambda m: m[0] if m[5] == m[2] else '%s%s = %s;\n' % (m[1], m[5], m[3] if ' ' in m[3] and not m[3].startswith('cVec(') else m[3])
                   if not re.search(r'\b%s\b' % m[2], t[m.end():].split('\n%s}' % m[1][:-4])[0].split(m[2] + ' = ')[0]) else m[0], t)
    t = re.sub(r'(?m)^( *)([vmo][0-9A-F]+) = cVec\(([\w>\-.\[\]*]+)\);$', r'\1\2 = COPY(\3);', t)
    return t


def once(t):
    """A vector that is made for one use only stands where it is used."""
    for _ in range(12):
        done = False
        for m in re.finditer(r'(?m)^( *)(v[0-9A-F]+) = (.*);\n( *)(.*)\n', t):
            v, e, nxt = m[2], m[3], m[5]
            if len(re.findall(r'\b%s\b' % v, nxt)) != 1 or re.search(r'\b%s\.' % v, nxt) or e.startswith('COPY') or e == 'cVec()':
                continue
            rest = t[m.end():]
            k = re.search(r'\b%s\b(?! = )' % v, rest)
            a = re.search(r'\b%s = ' % v, rest)
            if k and not (a and a.start() < k.start()):
                continue
            if re.match(r'if|switch|while|\}', nxt.strip()) and '{' not in nxt:
                continue
            q = '(%s)' % e if ' ' in re.sub(r'\([^()]*(?:\([^()]*\)[^()]*)*\)', '', e) and re.search(r'\b%s\b *(?:->|\.|\*|-|\+|/)' % v, nxt) else e
            s = re.sub(r'\b%s\b' % v, lambda _: q, nxt)
            t = t[:m.start()] + m[4] + s + '\n' + rest
            done = True
            break
        if not done:
            break
    return t


def tree_after(L, i):
    """The lines that can follow line i in its block and what is inside of them."""
    d, out = ind(L[i]), []
    for j in range(i + 1, len(L)):
        if L[j].strip() and ind(L[j]) < d:
            break
        out.append(j)
    return out


def temps(t, decl):
    """Locals of m2c that are no locals of the source."""
    L = t.split('\n')
    names = [n for n in decl if n.startswith('temp_')]
    changed = True
    rounds = 0
    while changed and rounds < 60:
        changed, rounds = False, rounds + 1
        for n in names:
            w = word(n)
            at = [i for i, l in enumerate(L) if w.search(l)]
            if not at:
                continue
            sets = [i for i in at if re.match(r'\s*%s = ' % n, L[i])]
            if len(sets) != 1 or sets[0] != at[0]:
                continue
            i = sets[0]
            e = re.match(r'\s*%s = (.*);$' % n, L[i])
            if not e:
                continue
            e = e[1]
            uses = at[1:]
            if not uses:
                L[i] = re.match(r' *', L[i])[0] + e + ';'
                changed = True
                break
            # n = E; L = n;  ->  L = E; and L stands for n
            m = re.match(r'\s*(%s) = %s;$' % (MEMBER, n), L[i + 1])
            if m and uses[0] == i + 1 and '->' not in m[1].replace('this->', ''):
                d = m[1]
                if clear(L, i + 1, uses[1:], d) and not re.match(r'[vmo][0-9A-F]+\b', d):
                    # n = d + 1; d = n;
                    k = re.match(r'%s ([-+*/&|^]|<<|>>) (.*)$' % re.escape(d), e)
                    L[i] = re.match(r' *', L[i])[0] + ('%s %s= %s;' % (d, k[1], k[2]) if k else '%s = %s;' % (d, e))
                    for u in uses[1:]:
                        L[u] = w.sub(lambda _: d, L[u])
                    del L[i + 1]
                    changed = True
                    break
            simple = e.startswith('"') and e.count('"') == 2 or re.fullmatch(r'(?:\(\w+ ?\**\) )?&?\*?%s' % MEMBER, e) is not None
            few = sum(len(w.findall(L[u])) for u in uses)
            if simple and clear(L, i, uses, e) and all(u in tree_after(L, i) for u in uses):
                for u in uses:
                    L[u] = w.sub(lambda _: put(e, L[u], n), L[u])
                del L[i]
                changed = True
                break
            # one use on the next line
            if few == 1 and uses[0] == i + 1 and not re.match(r'\s*(?:while|do|case|\})', L[i + 1]):
                L[i + 1] = re.match(r' *', L[i])[0] + w.sub(lambda _: put(e, L[uses[0]], n), L[i + 1]).lstrip()
                del L[i]
                changed = True
                break
    return '\n'.join(L)


def put(e, line, n):
    if e.startswith(('*', '(', '&')) and re.search(r'\b%s(?:->|\.|\[)' % n, line):
        return '(%s)' % e
    if ' ' in e and re.search(r'\b%s\b *(?:->|\.|[-+*/%%&|<>=!])|[-+*/%%&|<>=!] *%s\b' % (n, n), line) and not (e.startswith('(') and balanced(e[1:-1])):
        return '(%s)' % e
    return e


def clear(L, i, uses, e):
    """Nothing between line i and the uses changes what e reads."""
    if not uses:
        return True
    var = re.sub(r'^\(\w+ ?\**\) |^[&*]+', '', e)
    root = re.match(r'\w+', var)[0]
    last = max(uses)
    for j in range(i + 1, last + 1):
        l = L[j].strip()
        m = re.match(r'(\*?%s) (?:[-+*/%%&|^]|<<|>>)?= (.*);$' % MEMBER, l)
        if j == last:
            if m and not calls(l):
                return True
            break
        if calls(l) and not e.startswith('&'):
            return False
        if re.match(r'(?:do|while|for)\b', l):
            return False
        if m:
            d = m[1]
            if d == var or re.match(r'%s\b' % re.escape(d), var) or re.match(r'%s\b' % re.escape(var), d):
                return False
            if d == root:
                return False
            if '->' in d and '->' in var and d.split('->')[0] != root:
                return False
    return True


def loops(t):
    """do .. while with a counter: for"""
    L = t.split('\n')
    i = 0
    while i < len(L):
        m = re.match(r'( *)\} while \((.*)\);$', L[i])
        if m:
            d = len(m[1])
            j = next((k for k in range(i - 1, -1, -1) if L[k].strip() == 'do {' and ind(L[k]) == d), None)
            c = re.match(r'(\w+) (<|<=|>|>=|!=) (.*)$', m[2])
            if j is not None and c:
                v = c[1]
                s = next((k for k in range(i - 1, j, -1) if ind(L[k]) == d + 4 and re.match(r'\s*%s [-+]= ' % v, L[k])), None)
                a = next((k for k in range(j - 1, max(-1, j - 30), -1) if ind(L[k]) == d and re.match(r'\s*%s = ' % v, L[k])), None)
                body = '\n'.join(L[j + 1:i])
                if s is not None and a is not None and not re.search(r'\bcontinue;', body):
                    between = L[a + 1:j]
                    if not any(word(v).search(x) for x in between) and not any(word(v).search(x) for x in L[s + 1:i]):
                        step = re.match(r'\s*(.*);$', L[s])[1]
                        step = re.sub(r'^(\w+) ([-+])= 1$', r'\1\2\2', step)
                        L[j] = '%sfor (%s; %s; %s) {' % (m[1], L[a].strip().rstrip(';'), m[2], step)
                        L[i] = m[1] + '}'
                        del L[s]
                        del L[a]
                        i -= 1
                        continue
        i += 1
    return '\n'.join(L)


def jumps(t):
    """The compiler joins equal ends of blocks: write them out where the text jumps to them."""
    size = len(t)
    for _ in range(12):
        if len(t) > 2 * size + 4000:
            break
        ls, lab = t.split('\n'), {}
        for i, l in enumerate(ls):
            m = re.match(r' *(block_\d+):$', l)
            if not m:
                continue
            body, k = [], i + 1
            while k < len(ls) and len(body) < 26:
                x = ls[k]
                n = re.match(r' *(block_\d+):$', x)
                if n:
                    body.append(' ' * (ind(body[-1]) if body else 0) + 'goto %s;' % n[1])
                    break
                if body and ind(x) < ind(body[0]) or re.match(r' *(?:case .*|default):$', x) and ind(x) <= ind(body[0] if body else x):
                    if x.strip() == '}' and ind(x) == 0:
                        body.append(' ' * ind(body[0]) + 'return;')
                    else:
                        body = None
                    break
                body.append(x)
                if ind(x) == ind(body[0]) and re.match(r' *(?:return\b.*|break|goto \w+);$', x):
                    break
                k += 1
            else:
                body = None
            if body and not any('goto %s;' % m[1] in b for b in body) and len(body) <= (26 if t.count('goto %s;' % m[1]) < 3 else 14):
                lab[m[1]] = body
        out, done = [], False
        for l in ls:
            m = re.match(r'( *)goto (block_\d+);$', l)
            if m and m[2] in lab:
                b = lab[m[2]]
                d = ind(l) - ind(b[0])
                done = True
                out += [' ' * max(0, ind(x) + d) + x.lstrip(' ') if x.strip() else x for x in b]
            else:
                out.append(l)
        t = '\n'.join(out)
        used = set(re.findall(r'goto (block_\d+);', t))
        t = '\n'.join(l for l in t.split('\n') if not re.match(r' *(block_\d+):$', l) or l.strip()[:-1] in used)
        if not done:
            break
    return t


def steps(known, t, decl):
    """m2c counts bytes when a pointer moves."""
    for n, (ty, tail) in decl.items():
        if not ty.endswith('*') or ty.endswith('**') or tail:
            continue
        size = next((x.size for k, x in known.db.structs.items() if re.sub(r'\W+', '_', k) == ty[:-1].strip()), 0) or SIZE.get(ty[:-1].strip(), 0)
        if size > 1:
            t = re.sub(r'(?m)^( *%s [-+]= )(0x\w+|\d+);' % n, lambda m: m[1] + str(int(m[2], 0) // size) + ';' if int(m[2], 0) % size == 0 else m[0], t)
            t = re.sub(r'(\b%s [-+] )(0x\w+|\d+)\b' % n, lambda m: m[1] + str(int(m[2], 0) // size) if int(m[2], 0) % size == 0 else m[0], t)
    return t


SIZE = {'s16': 2, 'u16': 2, 's32': 4, 'u32': 4, 'f32': 4, 'u64': 8, 's64': 8}


def conditions(t):
    t = re.sub(r'\bNULL\b', '0', t)
    for _ in range(3):
        t = re.sub(r'(?<=[(!&| ])\((%s(?:\([^()]*\))?) != 0\)(?= (?:&&|\|\|)|\))' % MEMBER, r'\1', t)
        t = re.sub(r'(?<=[(!&| ])\((%s(?:\([^()]*\))?) == 0\)(?= (?:&&|\|\|)|\))' % MEMBER, r'!\1', t)
    t = re.sub(r'(?m)^( *(?:\} else )?(?:if|while) )\((%s(?:\([^()]*\))?) != 0\)' % MEMBER, r'\1(\2)', t)
    return t


def function(known, f, text):
    fn = known.fn[re.sub(r'[$.]', '_', f.name)]
    name = re.escape(re.sub(r'[$.]', '_', f.name))
    m = re.search(r'(?m)^[^\n/=;]*\b%s\([^;{]*\) \{\n(.*?)^\}' % name, text, re.S)
    if not m:
        r = re.search(r'Error[^\n]*|\w+Error: [^\n]*|Decompilation failure[^\n]*\s+[^\n]*\s+[^\n]*', text)
        return None, (' '.join(r[0].split()) if r else 'm2c gave nothing')[:200]
    t = m[1]
    fields, decl = [], {}
    L = t.split('\n')
    k = 0
    while k < len(L) and (not L[k].strip() or re.match(r'    [\w ?]+[ *]+\(?\*?\w+\)?(?:\[\d+\])*(?:\([^()]*\))?;(?: +/\*.*\*/)?$', L[k]) and not L[k].startswith('    return')):
        d = re.match(r'    (.*?)(\w+)((?:\)?\([^()]*\))?(?:\[\d+\])*);', L[k])
        if d:
            decl[d[2]] = (d[1].strip().replace('?', 's32'), d[3])
        k += 1
    t = '\n'.join(L[k:])
    t = re.sub(r'(?m) +/\* (?:switch \d+(?:; irregular)?|fallthrough|Duplicate[^*]*|irregular) \*/', '', t)
    t = re.sub(r'\bthis->', '', t)
    t = re.sub(r'\b([A-Za-z]\w*?)__Q__(\w)', r'\1::\2', t)
    for g, n in known.accessor.items():
        t = re.sub(r'(?<![\w.>])%s\b' % re.escape(g), n + '()', t)
    t = re.sub(r'\(bitwise f32\) ([vmo][0-9A-F]+)\b', r'\1.x', t)
    for i, r in enumerate(fn.refs):                          # a reference is a pointer for m2c
        n = fn.names[i] if i < len(fn.names) else ''
        if r and n:
            t = re.sub(r'(?<![\w.>])%s->' % n, n + '.', t)
            t = re.sub(r'(?<![\w)] )(?<![\w)])\*%s\b' % n, '@' + n, t)
            t = re.sub(r'(?<![\w.>@&])%s\b(?!\.)' % n, '&' + n, t).replace('@' + n, n)
    o = getattr(known, 'objects', {}).get(fn_key(f.name), {}).get(0)
    if o and re.search(r'(?<![\w.>])sp\b', t) and not any(re.fullmatch(r'[vmo]0', n) for n in decl):       # it is used only by its address
        decl[{'cVec': 'v', 'cMatrix': 'm'}.get(o[0], 'o') + '0'] = (o[0], '')
    if not any(re.fullmatch(r'[vmo]0', n) for n in decl) and re.search(r'(?<![\w.>])sp\b', t):      # the first thing in the frame has no class
        decl.setdefault('sp0', ('s32', ''))
        t = re.sub(r'(?<![\w.>])\*sp\b', 'sp0', t)
        t = re.sub(r'(?<![\w.>])sp\b', '&sp0', t)
    v0 = next((n for n in decl if re.fullmatch(r'[vmo]0', n)), None)
    if v0:
        t = re.sub(r'(?<![\w.>])\*sp\b', v0, t)
        t = re.sub(r'(?<![\w.>])sp->', v0 + '.', t)
        t = re.sub(r'(?<![\w.>])sp\b', '&' + v0, t)
    for x, rows in getattr(known, 'rows', {}).get(fn_key(f.name), {}).items():      # vectors where a matrix of another block stands
        for k in rows:
            v = 'v%X' % (x + 16 * k)
            decl.setdefault(v, ('cVec', ''))
            t = re.sub(r'\bm%X\.m\[%d\]\[0\]\.unk([4-8C])__f32' % (x, k), lambda m: '%s.%s' % (v, 'xyzw'[int(m[1], 16) // 4]), t)
            t = re.sub(r'\bm%X\.m\[%d\]\[(\d)\]' % (x, k), lambda m: v if m[1] == '0' else '%s.%s' % (v, 'xyzw'[int(m[1])]), t)
            if not k:
                t = re.sub(r'\*\(cVec \*\) &m%X\b|\*\(\(cVec \*\) &m%X\)' % (x, x), v, t)
                t = re.sub(r'\(cVec \*\) &m%X\b' % x, '&' + v, t)
                t = re.sub(r'\bm%X(?= = cVec\(|\.[xyzw]\b)' % x, v, t)
    t = re.sub(r'(?m)\} else \{\n *default:\n *\}', '}', t)
    t = shape.globals_(shape.names(t), set(known.accessor.values()))
    t = shape.loops(shape.searches(t))
    if any(shape.LABEL.match(l) and l.startswith('loop') for l in t.split('\n')):
        t = jumps(t)
        t = shape.loops(t)
    t = jumps(t)
    t = shape.loops(t)
    t = shape.vectors(t)
    t = fold(t, decl)
    t = once(t)
    t = temps(t, decl)
    t = shape.vectors(t)
    t = shape.small(t)
    t = temps(t, decl)
    t = fold(t, decl)
    t = once(t)
    t = steps(known, t, decl)
    t = loops(t)
    t = finish(known, fn, t)
    if not hasattr(known, 'inlines'):
        known.inlines = shape.Inlines(known)
    t = known.inlines.fold(t, fn.cls)
    t = shape.searches(t)
    t = shape.guards(shape.ramps(t))
    t = rooms(known, t, decl)
    t = shape.rows(t)
    t = locals_(known, fn, t, decl)
    return head(fn) + ' {\n' + t.strip('\n') + '\n}\n', ''


def fields(t):
    """x->unk8__s32, a place that no class has a member for: FIELD(s32, x, 0x8). A vector knows its four numbers."""
    while True:
        m = re.search(r'(->|\.|(?<![\w.>]))unk([0-9A-F]+)(?:__(\w+))?\b', t)
        if not m:
            return t
        i, off, ty = m.start(), int(m[2], 16), re.sub(r'(P+)$', lambda x: ' ' + '*' * len(x[1]), m[3] or 's32')
        if not m[1]:
            t = '%sFIELD(%s, this, 0x%X)%s' % (t[:i], ty, off, t[m.end():])
            continue
        while i > 0:                                         # the object in front of it
            c = t[i - 1]
            if c in ')]':
                d = 0
                while i > 0:
                    i -= 1
                    d += (t[i] in ')]') - (t[i] in '([')
                    if not d:
                        break
            elif re.match(r'\w', c):
                while i > 0 and re.match(r'\w', t[i - 1]):
                    i -= 1
            elif c == '.' or t[i - 2:i] == '->':
                i -= 1 if c == '.' else 2
            else:
                break
        x = t[i:m.start()]
        v = re.sub(r'^\(&?(\w+)\)$', r'\1', x)
        if re.fullmatch(r'v[0-9A-F]+', v) and off in (0, 4, 8, 12) and ty == 'f32':
            s = '%s.%s' % (v, 'xyzw'[off // 4])
        else:
            x = x[1:-1] if x.startswith('(') and x.endswith(')') and balanced(x[1:-1]) and m[1] == '->' else x
            s = 'FIELD(%s, %s%s, 0x%X)' % (ty, '&' if m[1] == '.' else '', x, off)
        t = t[:i] + s + t[m.end():]


def rooms(known, t, decl):
    """Objects of the frame with a constructor: T o0(3); several of them side by side are an array."""
    for n in [x for x in decl if re.fullmatch(r'o[0-9A-F]+', x)]:
        c = decl[n][0]
        s = next((x for k, x in known.db.structs.items() if re.sub(r'\W+', '_', k) == c), None)
        if not s or not s.fields:
            continue
        first = s.fields[0][0]
        t = re.sub(r'\((?:u8|s8|u16|s16|s32|u32)\) %s\b(?!\.)' % n, '%s.%s' % (n, first), t)
        at = int(n[1:], 16)
        more = []
        while 'sp%X' % (at + s.size * (len(more) + 1)) in decl and re.search(r'(?m)^ *sp%X = [-\w]+;$' % (at + s.size * (len(more) + 1)), t):
            more.append('sp%X' % (at + s.size * (len(more) + 1)))
        if more and not any(re.search(r'\b%s\b(?! = )' % x, t) for x in more):
            n0 = n
            while True:                                      # every time that all of them are set
                m = re.search(r'(?m)^( *)%s = ([-\w]+);\n' % n, t)
                if not m:
                    break
                got = {n: m[2]}
                L = t.split('\n')
                i = t[:m.start()].count('\n')
                drop = [i]
                for k in list(range(i + 1, min(i + 9, len(L)))) + list(range(i - 1, max(-1, i - 9), -1)):
                    q = re.match(r'%s(sp\w+) = ([-\w]+);$' % m[1], L[k])
                    if q and q[1] in more and q[1] not in got:
                        got[q[1]] = q[2]
                        drop.append(k)
                if len(got) != len(more) + 1:
                    break
                L[i] = '%s%s %s[] = {%s};' % (m[1], c, n, ', '.join(got[x] for x in [n] + more))
                L = [l for k, l in enumerate(L) if k == i - sum(x < i for x in drop) + sum(x < i for x in drop) or k not in drop]
                i -= sum(x < i for x in drop)
                a, b = '\n'.join(L[:i]), '\n'.join(L[i:])
                if ' %s[] = {' % n0 in a:                    # the same place again: another array of another block
                    n1 = n0 + 'bcdefgh'[a.count('[] = {%s' % '') - 1]
                    b = b.replace(' %s[] = {' % n0, ' %s[] = {' % n1, 1)
                    b = re.sub(r'(?<![\w.>])&?%s\b(?! = )' % n0, n1, b)
                else:
                    b = re.sub(r'&%s\b' % n0, n0, b)
                t = a + '\n' + b
        elif len(re.findall(r'(?m)^ *%s = ' % n, t)) == 1:
            t = re.sub(r'(?m)^( *)%s = ([-\w.]+);$' % n, r'\1%s %s(\2);' % (c, n), t)
    for n in decl:
        if n.startswith('o') and re.search(r'(?m)^ *%s %s[(\[]' % (decl[n][0], n), t):
            decl[n] = ('', '')
    return t


def fn_key(n):
    return re.sub(r'[$.]', '_', n)


def finish(known, fn, t):
    t = fields(t)
    t = shape.flags(t)
    t = re.sub(r'\b(if|while) ((?:flagTest|bitTest|bitCk)\((?:[^()]|\([^()]*\))*\))(?= \{)', r'\1 (\2)', t)
    t = re.sub(r'(?m)^( *v[0-9A-F]+)\.x = \(f32\) (cVec\(.*\);)$', r'\1 = \2', t)
    t = re.sub(r'FIELD\(s32, &(v[0-9A-F]+), 0(?:x0)?\)', r'\1', t)
    if fn.cls:
        t = re.sub(r'\b(var_\w+) = %s\(\);' % fn.cls, r'\1 = new (this) %s;' % fn.cls, t)
    t = re.sub(r'(?<![\w.>)])\(\((\(\w+ \*\) [^()]*(?:\([^()]*\))?)\)\)->', r'(\1)->', t)
    t = re.sub(r'\(bitwise (\w+)\) (FIELD\([^()]*\)|%s)' % MEMBER, r'*(\1 *)&\2', t)
    t = re.sub(r'\(bitwise (\w+)\) ', r'(\1) /* the bits */ ', t)
    t = re.sub(r'\((s32|u32|f32)\) ([vmo][0-9A-F]+)\b(?!\.|\[)', r'*(\1 *)&\2', t)
    t = re.sub(r'\bM2C_ERROR\(([^()]*(?:\([^()]*\))*[^()]*)\)', lambda m: '0 /* M2C_ERROR: %s */' % re.sub(r'/\*|\*/', '', m[1]).strip(), t)
    if fn.kind in ('ctor', 'dtor'):
        t = re.sub(r'(?m)^ *(?:vtbl|\w+(?:->\w+)?) = [^\n]*_vt_\w+;\n|^ *vtbl = .*;\n', '', t)
        t = re.sub(r'(?m)^ *(?:this->)?~\w+\(\);\n', '', t)
    if fn.kind == 'ctor':
        t = re.sub(r'(?m)^    return this;\n?', '', t)
        t = re.sub(r'(?m)^    \w+\(\);\n', '', t, count=1)
        t = re.sub(r'(?m)^    [\w.]+ = cVec\(\);\n', '', t)
        # the constructors of an array of members
        t = re.sub(r'(?m)^    (?:for .*|do) \{\n(?:        .*\n)*?    \}.*\n', lambda m: '' if ' = cVec();' in m[0] or re.search(r'\*(\w+) = \w+\(\);', m[0]) else m[0], t)
        t = re.sub(r'(?m)^    var_\w+ = [\w\[\]&]+;\n(?=(?:    var_\w+ = [\w\[\]&]+;\n)*\Z)', '', t)
    # a constructor for a place that is there already
    t = re.sub(r'\*\(\((\w+) \*\) ([\w.>\-]+)\) = \1\(((?:[^()]|\([^()]*\))*)\)', r'new (\2) \1(\3)', t)
    t = re.sub(r'(= (?:\(\w+ \*\) )?)\((new \([^()]*\) \w+\([^()]*\))\);', r'\1\2;', t)
    t = re.sub(r'(?m)^( *)(\S+) = \2 ([-+*/&|^]|<<|>>) (\S+);$', r'\1\2 \3= \4;', t)
    t = re.sub(r'(?m)^( *)(\S+) ([-+])= 1;$', r'\1\2\3\3;', t)
    t = re.sub(r'\(f32\) ftoi\(((?:[^()]|\([^()]*\))*)\)', r'fpuTruncate(\1)', t)
    t = re.sub(r'\bCOPY\(((?:[^()]|\([^()]*\))*)\)', r'cVec(\1)', t)
    t = re.sub(r'(?<![\w.])(\d+|0x[0-9A-F]+)U\b', r'\1', t)
    t = re.sub(r'\b0x([0-9A-F])\b', lambda m: str(int(m[1], 16)), t)
    for a, b in (('3.1415927f', 'PI'), ('1.5707964f', 'PI / 2.0f'), ('0.7853982f', 'PI / 4.0f'), ('0.5235988f', 'PI / 6.0f'), ('0.3926991f', 'PI / 8.0f'),
                 ('0.017453294f', 'PI / 180.0f'), ('0.19634955f', 'PI / 16.0f'), ('0.09817477f', 'PI / 32.0f'), ('0.049087387f', 'PI / 64.0f'), ('6.2831855f', 'PI * 2.0f')):
        t = re.sub(r'(?<=[*/] )%s' % re.escape(a), '(%s)' % b if ' ' in b else b, t)
        t = t.replace(a, b)
    t = re.sub(r'\((?:u8|s8|u16|s16)\) ((?:m_|field_0x)\w+)\b(?!->|\.|\[)', r'\1', t)
    if re.search(r'\bbitTest\(', known.pretext):
        t = re.sub(r'\(\(\(?(?:s64\) )?(%s)\)? >> (0x\w+|\d+)\) & 1\)' % MEMBER, lambda m: 'bitTest(%s, %d)' % (m[1], int(m[2], 0)), t)
        t = re.sub(r'\(\((?:\(s64\) )?(%s) >> (0x\w+|\d+)\) & 1\)' % MEMBER, lambda m: 'bitTest(%s, %d)' % (m[1], int(m[2], 0)), t)
        t = re.sub(r'\(\(((?:\w|->|\.)+) >> (0x\w+|\d+)\) & 1\)', lambda m: 'bitTest(%s, %d)' % (m[1], int(m[2], 0)), t)
    ids = {v: n for n, v in known.db.enums['eObjId'].values} if 'eObjId' in known.db.enums else {}

    def ident(m):
        v = int(m[2], 0)
        return m[1] + (ids.get(v) or ('OBJ_ID_EM%02X' % (v - 0x200) if 0x200 <= v < 0x280 else m[2]))
    t = re.sub(r'(\b(?:m_Id|m_EmKind) (?:[=!]=|[<>]=?) )(0x\w+|\d+)', ident, t)
    t = re.sub(r'(?ms)^( *)switch \((?:[\w>.-]*(?:->|\.))?(?:m_Id|m_EmKind)\) \{\n.*?^\1\}', lambda q: re.sub(r'(?m)^(%scase )(0x\w+|\d+)' % q[1], ident, q[0]), t)

    def states(m):                                           # the four numbers of the state in their order
        x = re.findall(r'(?m)^.*$', m[0])
        x = [y for y in x if y]
        return '\n'.join(sorted(x, key=lambda y: re.search(r'm_Rno(\d)', y)[1])) + '\n'
    t = re.sub(r'(?m)(?:^ *(?:\w+->)?m_Rno\d = \w+;\n){2,}', states, t)
    t = re.sub(r'(?m)^ *[\w.>()-]*vtbl(?:->\w+)?;\n', '', t)
    t = re.sub(r'\*&(?=\w)', '', t)
    t = re.sub(r'(?<![\w.>)])\(((?:[\w.\[\]]|->)+\((?:[^()]|\([^()]*\))*\))\)->', r'\1->', t)
    t = re.sub(r'(?<=[(,] )0x([0-9A-F]{2})(?=[,)])|(?<=\w\()0x([0-9A-F]{2})(?=[,)])', lambda m: str(int(m[1] or m[2], 16)), t)
    t = conditions(t)
    t = re.sub(r'\n    return;\n*\s*$', '\n', '\n' + t)
    t = re.sub(r'(?m)^( *)\} else \{\n\1    if (.*\{)\n((?:\1    .*\n)*?)\1    \}\n\1\}$', lambda m: m[0] if re.search(r'(?m)^%s    \}' % m[1], m[3]) else '%s} else if %s\n%s%s}' % (
        m[1], m[2], re.sub(r'(?m)^    ', '', m[3]), m[1]), t)
    return t


def locals_(known, fn, t, decl):
    out = []
    for n, (ty, tail) in decl.items():
        if not ty or not re.search(r'\b%s\b' % n, t):
            continue
        if re.fullmatch(r'v[0-9A-F]+', n) and ty == 'cVec' and not tail:
            # its first line declares it, if it stands in a block that holds all uses
            m = re.search(r'(?m)^( *)%s = (.*);$' % n, t)
            first = re.search(r'\b%s\b' % n, t)
            if m and first.start() == m.start() + len(m[1]):
                L = t.split('\n')
                i = t[:m.start()].count('\n')
                inside = set(tree_after(L, i)) | {i}
                if all(k in inside for k, l in enumerate(L) if re.search(r'\b%s\b' % n, l)):
                    e = m[2]
                    c = re.fullmatch(r'cVec\((.*)\)', e)
                    s = 'cVec %s%s;' % (n, '' if e == 'cVec()' else '(%s)' % c[1] if c and balanced(c[1]) else ' = ' + e)
                    t = t[:m.start()] + m[1] + s + t[m.end():]
                    continue
        if ty == 'void *':                                   # m2c counts its bytes
            ty = 'u8 *'
        out.append('    %s%s%s%s;' % (ty.replace('s32', 'int') if ty != 'char' else ty, '' if ty.endswith('*') else ' ', n, tail))
    return '\n'.join(out) + ('\n\n' if out else '') + t.lstrip('\n')


def head(fn):
    a = []
    for i, x in enumerate(fn.args):
        if x == 'void *' and not fn.decl:
            x = 'u8 *'
        n = fn.names[i] if i < len(fn.names) and fn.names[i] else 'arg%d' % (i + 1)
        x = x.replace('M2C_UNK', 's32').replace('unsigned char', 'u8').replace('unsigned short', 'u16').replace('unsigned int', 'u32').replace('float', 'f32').replace('signed char', 's8')
        x = re.sub(r'\bshort\b', 's16', x)
        x = re.sub(r'\s*([*&]+)$', r' \1', x)
        if x == '...':
            a.append(x)
        elif '(*)' in x or '(&)' in x:
            a.append(re.sub(r'\(([*&])\)', lambda m: '(%s%s)' % (m[1], n), x))
        else:
            a.append(x + ('' if x[-1] in '*&' else ' ') + n)
    if fn.kind == 'dtor':
        a = []
    q = fn.cls + '::' if fn.cls else ''
    r = '' if fn.kind in ('ctor', 'dtor') else re.sub(r'\s*([*&]+)$', r' \1', fn.ret)
    r += '' if not r or r[-1] in '*&' else ' '
    return '%s%s%s(%s)%s' % (r, q, fn.base, ', '.join(a), ' const' if fn.const else '')
