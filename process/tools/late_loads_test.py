"""The two rules of tools/late_loads.py, each switched off alone, against the whole project. Nothing of the build is changed.

    tools/dk.sh python3 process/tools/late_loads_test.py all      finished files as they are: which functions change
    tools/dk.sh python3 process/tools/late_loads_test.py plain    every reference getter of a pointer or number becomes the plain variable
    tools/dk.sh python3 process/tools/late_loads_test.py parked   the drafts of process/parked/
    tools/dk.sh python3 process/tools/late_loads_test.py unchanged   finished files: the compiler of the build against build 1.36 as it is
    tools/dk.sh python3 process/tools/late_loads_test.py lib      atexit and printf of the C library, in C (process/parked/compiler/)

Profiles made here: base (build 1.36 without any change, with the flags of the build), rule1 (late loads only), rule2 (one constant of two widths only), both.
"""
import collections
import copy
import importlib
import os
import re
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import cc  # noqa: E402
import heavy  # noqa: E402
import late_loads as L  # noqa: E402
import quick  # noqa: E402
import retry_parked as R  # noqa: E402
T = importlib.import_module('try')

CFG, OUT = cc.config(), 'build/late_loads_test'
DEFAULT = CFG['default']
GETTER = re.compile(r'^(?:static )?inline (?:[\w:]+ \*|int |f32 |s16 |u16 |u32 |u8 |s8 |bool )&(\w+)\(\) \{ return (\w+); \}[^\n]*$', re.M)


def changed(path, places):
    with open(path, 'rb') as f:
        d = f.read()
    for old, new in places:
        if d.count(old) != 1:
            raise SystemExit('%s: a place to change is not there exactly once' % path)
        d = d.replace(old, new + old[len(new):])
    return d


def profile(name, of, exe, places):
    """A copy of a profile whose compiler is exe with these places changed"""
    prof, dst = copy.deepcopy(CFG['profiles'][of]), exe
    if places:
        dst = '%s/%s/%s' % (OUT, name, os.path.basename(exe))
        data = changed(exe, places)
        if L.read(dst) != data:
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, 'wb') as f:
                f.write(data)
            os.chmod(dst, 0o755)
    for s in prof['steps']:
        s['cmd'] = [dst if x.endswith('/' + os.path.basename(exe)) else x for x in s['cmd']]
    CFG['profiles'][name] = prof


ONE, TWO = (L.START, L.RETURN_0), (L.WIDTHS, L.NEVER)
for n, p in (('base', []), ('rule1', [ONE]), ('rule2', [TWO]), ('both', [ONE, TWO])):
    profile(n, DEFAULT, L.FROM, p)
profile('c-rule1', 'ee-gcc2.95.3-136-c', L.FROM.replace('cc1plus', 'cc1'), [ONE])


def flags(src, image):
    return ' '.join(cc.settings(os.path.join(ROOT, src), None, None, image)[2]['cflags'])


def plain(text):
    return GETTER.sub(lambda m: '#define %s() %s' % (m[1], m[2]), text)


def read(p):
    with open(p, encoding='utf-8') as f:
        return f.read()


def write(p, text):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'w', encoding='utf-8') as f:
        f.write(text)


def one(job):
    src, image, prof, as_plain = job
    try:
        if as_plain:
            pr = CFG['profiles'][prof]
            pr['cppflags'] = pr['cppflags'].replace('-I include', '-I %s/include' % OUT)
            f = '%s/plain_%s/%s' % (OUT, prof, src)
            write(f, plain(read(src)))
            res = T.evaluate(os.path.join(ROOT, f), [], image, every=True, home=src, profile=prof, flags=flags(src, image))[1]
        else:
            res = T.evaluate(os.path.join(ROOT, src), [], image, every=True, profile=prof)[1]
        return src, prof, {r.name: r.match for r in res}
    except (cc.CompileError, SystemExit) as e:
        return src, prof, {'ERROR ' + str(e)[:200]: False}


def files(profs, as_plain):
    if as_plain:
        shutil.rmtree(OUT + '/include', ignore_errors=True)
        shutil.copytree('include', OUT + '/include')
        for d, _, fs in os.walk(OUT + '/include'):
            for f in fs:
                write(os.path.join(d, f), plain(read(os.path.join(d, f))))
    jobs = [(s, i[0], p, as_plain) for p in profs for s, i in quick.built().items() if s.endswith('.cpp')]
    out = collections.defaultdict(dict)
    for src, prof, res in heavy.run(one, jobs, 8):
        for n, ok in res.items():
            out[src, n][prof] = ok
    # the names of start functions and of local types hold the path or a count, so the plain copy has others
    return {k: v for k, v in out.items() if not as_plain or not re.search(r'_GLOBAL_\$|\.\d', k[1])}


def show(out, profs):
    print('functions by (%s):' % ', '.join(profs), dict(collections.Counter(tuple(v.get(p) for p in profs) for v in out.values())))
    a = profs[0]
    print('files where %s breaks: %d' % (a, len({k[0] for k, v in out.items() if not v.get(a)})))
    for k, v in sorted(out.items()):
        if not all(v.get(p) for p in profs[1:]):
            print('  ', *k, {p: v.get(p) for p in profs})


def draft(job):
    path, prof = job
    CFG['default'] = prof

    def compare(text, home, image, static=None):
        mine = text.replace('/retry_parked/', '/late_loads_test/parked_%s/' % prof)
        write(mine, read(text))
        return R.compared(mine, home, image, static)
    try:
        return path, prof, R.one(ROOT, path, compare, T.module_file, R.names_in)
    except (cc.CompileError, LookupError, SystemExit):
        return path, prof, None


def parked():
    out = collections.defaultdict(dict)
    for p in ('base', 'rule1', 'rule2', 'both'):            # one after the other: they write the same text to the same place
        for path, prof, res in heavy.run(draft, [(v, p) for v in R.versions(ROOT)], 8):
            for n, s in (res or {}).items():
                out[path, n][prof] = s
    print('functions compared: %d' % len(out))
    for p in ('rule1', 'rule2', 'both'):
        rows = [(v[p] - v['base'], k, v) for k, v in out.items() if p in v and 'base' in v and v[p] != v['base']]
        print('%s: nearer %d, worse %d, now MATCH %d' % (p, sum(r[0] > 0 for r in rows), sum(r[0] < 0 for r in rows), sum(r[2][p] >= 100 for r in rows)))
        for d, k, v in sorted(rows):
            print('   %+.2f %s %s %.2f -> %.2f' % (d, *k, v['base'], v[p]))


def library():
    for f, spec in (('atexit', 'atexit@main:0x3a7b88'), ('printf', 'printf@main:0x3a6a20')):
        for p in ('ee-gcc2.95.3-136-c', 'c-rule1'):
            r = T.evaluate('%s/process/parked/compiler/%s.c' % (ROOT, f), [spec], 'main', profile=p, flags='-O2 -G0')[1][0]
            print(f, p, 'MATCH' if r.match else '%.1f%%' % r.score)


if __name__ == '__main__':
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what not in ('all', 'unchanged', 'plain', 'parked', 'lib'):
        sys.exit(__doc__)
    with heavy.places(2000, 'late_loads_test.py'):
        if what == 'lib':
            library()
        elif what == 'parked':
            parked()
        else:
            profs = ['base', 'rule1', 'rule2', 'both'] if what == 'all' else [DEFAULT, 'base'] if what == 'unchanged' else ['base', 'rule1']
            show(files(profs, what == 'plain'), profs)
