#!/usr/bin/env python3
"""Does a form that only the code shows vanish when a called function returns something else? (process/idioms/order.md, "Around a call")

  callee_types.py SRC FUNC FILE [--pairs]

SRC holds FUNC (mangled) in the form that matches; its code is the target. FILE holds the changes that take the form away:
blocks `<<<` old text `===` new text `>>>`. Each void function that FUNC calls is declared `int` in turn, each other one `void`, and FUNC compared
again. --pairs: also two at a time. Only a hint: the last word is tools/try.py.
"""
import concurrent.futures as cf
import itertools
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'process', 'tools')]
os.chdir(ROOT)
import json  # noqa: E402
import compiler_copy  # noqa: E402

CC = compiler_copy.cc1plus()
FL = '-O2 -G0 -fno-exceptions -fbyte-bool -mvu0-use-vf0-vf15 -g0'.split()
conf = json.load(open('config/compiler.json'))
CPPFL = conf['profiles'][conf['default']]['cppflags'].split()
DIR = 'build/callee/%d' % os.getpid()


def cpp(text, near, tag):
    p = os.path.join(os.path.dirname(near), '.callee_%d%s.cpp' % (os.getpid(), tag))
    open(p, 'w').write(text)
    try:
        r = subprocess.run(['wibo', os.path.join(os.path.dirname(compiler_copy.FROM), 'cpp.exe'), '-lang-c++', '-P'] + CPPFL + [p, '%s/%s.ii' % (DIR, tag)], capture_output=True, text=True)
    finally:
        os.remove(p)
    if r.returncode:
        sys.exit(r.stderr[-600:])
    return open('%s/%s.ii' % (DIR, tag)).read()


def code(ii, func, tag):
    p = '%s/%s' % (DIR, tag)
    open(p + '.ii', 'w').write(ii)
    r = subprocess.run(['wibo', CC, '-quiet'] + FL + [p + '.ii', '-o', p + '.s'], capture_output=True, text=True)
    if r.returncode:
        return None, r.stderr[-300:]
    s = open(p + '.s').read()
    os.remove(p + '.s')
    os.remove(p + '.ii')
    m = re.search(r'(?ms)^\s*\.ent\s+%s\s(.*?)\.end' % re.escape(func), s)
    if not m:
        return None, 'no function ' + func
    out, num = [], {}
    for line in m[1].split('\n'):
        line = line.split('#')[0].strip()
        if not line or line.startswith('.') or line.startswith('$L') and line.endswith(':'):
            continue
        out.append(re.sub(r'\$LC?\d+', lambda x: num.setdefault(x[0], 'L%d' % len(num)), re.sub(r'\s+', ' ', line)))
    return out, ''


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 3:
        sys.exit(__doc__)
    src, func, chg = args
    os.makedirs(DIR, exist_ok=True)
    text = open(src).read()
    new = text
    for old, repl in re.findall(r'(?ms)^<<<\n(.*?)^===\n(.*?)^>>>', open(chg).read()):
        if old not in new:
            sys.exit('not in the source: ' + old[:80])
        new = new.replace(old, repl, 1)
    target, e = code(cpp(text, src, 'a'), func, 'target')
    if target is None:
        sys.exit('the form of the source: ' + e)
    ii = cpp(new, src, 'b')
    base, e = code(ii, func, 'base')
    if base is None:
        sys.exit('the changed form: ' + e)

    def wrong(t):
        return sum(a != b for a, b in itertools.zip_longest(target, t))
    print('without the form: %d of %d lines differ' % (wrong(base), len(target)))
    names = sorted({re.sub(r'__.*', '', m) for line in base for m in re.findall(r'^jal (\w+)', line)} - {''})
    flips = []
    for n in names:
        places = [m for m in re.finditer(r'\b(void|int|bool|u8|u16|s16|u32|f32|float)\s+(?=(?:\w+::)*%s\s*\([^;{}]*\)\s*(?:const\s*)?[;{])' % re.escape(n), ii)]
        kinds = {m[1] for m in places}
        for k in kinds:
            flips.append((n, k, 'int' if k == 'void' else 'void', [m.span(1) for m in places if m[1] == k]))
    sets = [(f,) for f in flips]
    if '--pairs' in sys.argv:
        sets += list(itertools.combinations(flips, 2))

    def one(a):
        i, fs = a
        spans = sorted(((s, f[2]) for f in fs for s in f[3]), reverse=True)
        t = ii
        for (x, y), w in spans:
            t = t[:x] + w + t[y:]
        c, e = code(t, func, 'v%d' % i)
        return (9999 if c is None else wrong(c)), ', '.join('%s %s -> %s' % f[:3] for f in fs)
    with cf.ThreadPoolExecutor(6) as ex:
        res = sorted(ex.map(one, enumerate(sets)))
    for n, w in res[:8]:
        print('%5s  %s' % ('error' if n == 9999 else n, w))
    print('%d called functions, %d changes' % (len(names), len(sets)))


main()
