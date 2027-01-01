#!/usr/bin/env python3
"""Thousands of forms of one function of a class, with the real headers (about 400 per second), for a function whose draft is stuck at the same places.

    from member_variants import Forms                 (a script in scratch/, sys.path with process/tools; run it with tools/dk.sh)
    F = Forms(['cOmBase.h', 'cHeatSys.h', 'bit.h'], 'cOmBase', 'int', 'cDamageTake *take')
    r = F.compile([(name, helper functions, further members, body), ...])      {name: [instructions]}
    F.report(forms, target, traits={'BEQL': function of the instructions, ...})

The body stands in a class of its own that is derived from the given one, so forms do not disturb each other and helpers may have any name.
`target`: compile the parked draft, take its lines and change those that differ in the game.
Give the places that are always wrong as `traits`: the list "with a trait" shows the forms that have one of them right, however far they are in total. That list tells
which part of the source to change; the total does not (cOmBase::checkDamage: 1,800 forms by the total found nothing, 25,000 random combinations of small choices took a minute).
It sees neither the target of a branch nor the `nop` of an alignment, and it takes the flags of main: the last word is always tools/try.py.
"""
import collections
import difflib
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, 'tools')
import compiler_copy  # noqa: E402

FLAGS = '-O2 -G0 -fno-exceptions -fbyte-bool -mvu0-use-vf0-vf15 -g -fno-static-dtors'.split()


def norm(text):
    out = []
    for line in text.split('\n'):
        line = line.split('#')[0].strip()
        if not line or line.startswith('.') or line.endswith(':'):
            continue
        out.append(re.sub(r'\$LM?\d+', 'L', re.sub(r'\s+', ' ', line)))
    return out


class Forms:
    def __init__(self, headers, cls, ret, args, flags=FLAGS):
        self.cls, self.ret, self.args, self.flags = cls, ret, args, flags
        self.cc = compiler_copy.cc1plus()
        self.base = 'build/member_%d' % os.getpid()
        with open(self.base + '.cpp', 'w') as f:
            f.write(''.join('#include "%s"\n' % h for h in headers))
        r = subprocess.run([sys.executable, 'tools/cc.py', self.base + '.cpp', '-E'], capture_output=True, text=True)
        os.remove(self.base + '.cpp')
        if r.returncode:
            raise SystemExit(r.stderr[-800:])
        self.pre = r.stdout + '\n'

    def text(self, form, no):
        _, helpers, members, body = form
        return ('namespace N%dx {\n%s\nstruct C : %s { %s\n%s form(%s); };\n%s C::form(%s) {\n%s\n}\n}\n'
                % (no, helpers, self.cls, members, self.ret, self.args, self.ret, self.args, body))

    def one(self, forms, tag):
        """{number in forms: instructions}, or the text of the error"""
        path = '%s_%s' % (self.base, tag)
        with open(path + '.ii', 'w') as f:
            f.write(self.pre + ''.join(self.text(x, i) for i, x in enumerate(forms)))
        r = subprocess.run(['wibo', self.cc, '-quiet'] + self.flags + [path + '.ii', '-o', path + '.s'], capture_output=True)
        try:
            if r.returncode:
                return r.stderr.decode(errors='replace')[-400:]
            parts = re.split(r'(?m)^\s*\.ent\s+(\S+)', open(path + '.s').read())
        finally:
            for ext in ('.ii', '.s'):
                if os.path.exists(path + ext):
                    os.remove(path + ext)
        out = {}
        for i in range(1, len(parts), 2):
            m = re.match(r'form__.*?N(\d+)x', parts[i])
            if m:
                out[int(m.group(1))] = norm(parts[i + 1].split('.end')[0])
        return out

    def compile(self, forms, per_file=15, jobs=12):
        res = {}

        def work(a):
            no, part = a
            got = self.one(part, no)
            for i, x in enumerate(part):
                if isinstance(got, str):  # one of them has an error: each alone
                    alone = self.one([x], '%d_%d' % (no, i))
                    res[x[0]] = ['ERROR ' + alone] if isinstance(alone, str) else alone[0]
                else:
                    res[x[0]] = got[i]
        parts = [forms[i:i + per_file] for i in range(0, len(forms), per_file)]
        with ThreadPoolExecutor(jobs) as ex:
            list(ex.map(work, enumerate(parts)))
        return res

    def report(self, forms, target, traits=None, top=6, diff=1):
        """prints the nearest texts, then those with a trait; gives [(score, instructions, names)]"""
        res = self.compile(forms)
        groups = collections.defaultdict(list)
        for x in forms:
            groups[tuple(res[x[0]])].append(x[0])
        out = sorted(((difflib.SequenceMatcher(None, target, list(t), autojunk=False).ratio(), t, n)
                      for t, n in groups.items()), key=lambda x: -x[0])
        bad = [x for x in out if x[1] and x[1][0].startswith('ERROR')]
        out = [x for x in out if x not in bad]
        print('%d forms, %d texts, %d with an error%s' % (len(forms), len(groups), sum(len(x[2]) for x in bad), ': ' + bad[0][1][0][-160:] if bad else ''))

        def has(t):
            return [k for k, f in (traits or {}).items() if f(list(t))]
        for no, (s, t, n) in enumerate(out[:top]):
            print('%.4f x%d %s: %s' % (s, len(n), ' '.join(has(t)), ' '.join(n[:4])))
            if no < diff:
                print('\n'.join('    ' + x for x in list(difflib.unified_diff(target, list(t), lineterm='', n=1))[2:]))
        if traits:
            print('with a trait:')
            for s, t, n in [x for x in out if has(x[1])][:20]:
                print('%.4f x%d %s: %s' % (s, len(n), ' '.join(has(t)), ' '.join(n[:4])))
        return out
