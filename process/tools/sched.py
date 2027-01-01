#!/usr/bin/env python3
"""What the two schedulings of the compiler do with the longest block of a function, cycle by cycle.

  sched.py SRC "void setTransImage(" [--variants FILE --version NAME --symbol MANGLED] [--pass sched2] [--regs] [--all]

One line per cycle: the instructions that go out together, before (`sched`, r = variables) or after (`sched2`, $ = registers) the
registers are dealt out. --regs: each variable with its register, uses, length (tools/lreg.py shows only the saved ones). --all: every block.
A version replaces the INCLUDE_ASM line of MANGLED in SRC (the format of tools/try.py --variants).
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import compiler_copy  # noqa: E402
from lreg import NAMES, part  # noqa: E402

ap = argparse.ArgumentParser()
ap.add_argument('src')
ap.add_argument('func')
ap.add_argument('--variants')
ap.add_argument('--version')
ap.add_argument('--symbol')
ap.add_argument('--pass', dest='pas', default='sched')
ap.add_argument('--regs', action='store_true')
ap.add_argument('--all', action='store_true')
a = ap.parse_args()
os.chdir(ROOT)
text = open(a.src).read()
if a.variants:
    v = open(a.variants).read()
    body = re.search(r'//== %s\n(.*?)(?=//== |\Z)' % re.escape(a.version), v, re.S)
    line = 'INCLUDE_ASM(%s);' % a.symbol
    if not body or line not in text:
        sys.exit('sched.py: no version "%s" or no line %s' % (a.version, line))
    text = text.replace(line, v[:v.index('//== ')] + body[1])
os.makedirs('scratch', exist_ok=True)
with tempfile.TemporaryDirectory(dir='scratch') as d:
    src = os.path.join(d, os.path.basename(a.src))
    with open(src, 'w') as f:
        f.write(text)
    pre = subprocess.run([sys.executable, 'tools/cc.py', src, '-E'], capture_output=True).stdout
    with open(os.path.join(d, 'x.i'), 'wb') as f:
        f.write(re.sub(rb'(?m)^#pragma interface.*$', b'', pre))
    flags = ['-O2', '-mvu0-use-vf0-vf15', '-G0', '-fno-exceptions', '-fbyte-bool'] + ([] if 'modules/' in a.src else ['-g'])
    r = subprocess.run(['wibo', compiler_copy.cc1plus(), '-quiet'] + flags + ['-da', '-dumpbase', 'x.i', 'x.i', '-o', 'x.s'], cwd=d, capture_output=True)
    if r.returncode:
        sys.exit(r.stderr.decode()[-1500:])
    if a.regs:
        names = NAMES + ['r%d' % i for i in range(32, 200)]
        glob = part(os.path.join(d, 'x.i.greg'), a.func)
        got = {int(x): names[int(y)] for x, y in re.findall(r'(\d+) in (\d+)', glob[glob.index('Register dispositions'):])}
        for m in re.finditer(r'Register (\d+) used (\d+) times across (\d+) insns([^\n;]*)', part(os.path.join(d, 'x.i.lreg'), a.func)):
            print('r%s %s uses %s length %s%s' % (m[1], got.get(int(m[1])), m[2], m[3], m[4]))
    blocks = re.split(r';;   -- basic block', part(os.path.join(d, 'x.i.' + a.pas), a.func))[1:]
    if not a.all:
        blocks = [max(blocks, key=lambda b: b.count('Ready list'))]
    for b in blocks:
        print('block' + b.split('\n')[0])
        for m in re.finditer(r'(?m)^;;   (\d+) +(.*)$', b):
            print(m[1], ' | '.join(re.sub(' +', ' ', x) for x in re.split(r'   +', m[2]) if x and '---' not in x))
