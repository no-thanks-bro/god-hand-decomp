#!/usr/bin/env python3
"""Tests of tools/look.py.

    tools/dk.sh python3 tools/test_look.py       the comparison of both sides, on two folders (a part of tools/selftest.py)
    python tools/test_look.py --real             on the host: the same through tools/dk.sh, with files in this checkout's scratch/look/
"""
import concurrent.futures as cf
import os
import random
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import look  # noqa: E402

bad = 0


def check(what, ok, note=''):
    global bad
    bad += not ok
    print('%s %s%s' % ('ok  ' if ok else 'FAIL', what, '' if ok else ': %s' % (note,)))


def put(root, name, text, like=None):
    p = os.path.join(root, name)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'w', newline='') as f:
        f.write(text)
    if like:
        os.utime(p, ns=(like.st_atime_ns, like.st_mtime_ns))
    return os.stat(p)


def tree(root):
    """{file: its text} and the folders (value None)"""
    files, dirs = look.scan(root, lambda s: s.st_size)
    return {**{p: (look.read(os.path.join(root, p)) or b'').decode() for p in files}, **dict.fromkeys(dirs)}


class Pair:
    """A checkout and its copy."""

    def __init__(self, top, files):
        self.host, self.work = os.path.join(top, 'host'), os.path.join(top, 'work')
        os.makedirs(self.host)
        for n, t in files.items():
            put(self.host, n, t)
        self.copy, self.sent = look.Copy(self.host, self.work), {}

    def list(self):
        x = look.look_at(self.host, self.host, self.sent)
        self.sent = x['files']
        return x

    def call(self, command=None, meanwhile=None):
        """One call of tools/dk.sh; command and meanwhile (on the host) are functions -> what was told"""
        told = self.copy.settle(self.list())
        if command:
            command()
        if meanwhile:
            meanwhile()
        return told + self.copy.settle()

    def same(self, what, told=()):
        a, b = tree(self.host), tree(self.work)
        check(what, a == b and not told, (told, {p for p in a.keys() | b.keys() if a.get(p, '-') != b.get(p, '-')}))


FILES = {'src/a.cpp': 'int a;\n', 'src/b.cpp': 'int b;\n', 'src/m/c.cpp': 'int c;\n', 'config/x.csv': '1\n', 'tools/t.py': 'V = 1\n',
         'disc/G': 'game', 'tools/compilers/p/cc1': 'one', 'scratch/old.txt': 'old\n'}


def one_side(top):
    p = Pair(top, dict(FILES, **{'.git': 'x', 'build/b.o': 'x', 'iso/i': 'x', 'src/__pycache__/t.pyc': 'x'}))
    told = p.call()
    check('a new copy, without what stays away', not told and tree(p.work) == tree(p.host) and len(tree(p.work)) > len(FILES)
          and not [n for n in ('.git', 'build', 'iso', 'src/__pycache__') if os.path.exists(os.path.join(p.work, n))], (told, tree(p.work)))

    def h(n):
        return os.path.join(p.host, n)

    def w(n):
        return os.path.join(p.work, n)
    # the host changes something right before a command
    for what, do in (('edited', lambda: put(p.host, 'src/a.cpp', 'int A;\n')), ('added', lambda: put(p.host, 'src/new/n.cpp', 'int n;\n')),
                     ('renamed', lambda: os.rename(h('src/b.cpp'), h('src/B2.cpp'))), ('deleted', lambda: os.remove(h('src/m/c.cpp'))),
                     ('a folder deleted', lambda: shutil.rmtree(h('src/new'))), ('an empty folder', lambda: os.makedirs(h('scratch/d/e'))),
                     ('one renamed over another', lambda: os.replace(h('src/B2.cpp'), h('src/a.cpp'))),
                     ('a file in place of a folder', lambda: (shutil.rmtree(h('scratch/d')), put(p.host, 'scratch/d', 'x'))),
                     ('a folder in place of a file', lambda: (os.remove(h('scratch/d')), put(p.host, 'scratch/d/x', 'x'))),
                     ('a compiler', lambda: put(p.host, 'tools/compilers/p/cc1', 'ONE'))):
        do()
        p.same('on the host: ' + what, p.call())
    times = []
    for i in range(20):                                         # same size, one right after the other
        put(p.host, 'src/a.cpp', 'int %s;\n' % 'abcdefghij'[i % 10])
        p.copy.settle(p.list())
        times.append(os.stat(w('src/a.cpp')).st_mtime_ns)
        if tree(p.work)['src/a.cpp'] != tree(p.host)['src/a.cpp']:
            check('20 edits at once, same size', False, i)
    check('20 edits at once, same size: each is there and is later than the last', times == sorted(set(times)), times)
    runs = []
    for i in (1, 2, 3):
        put(p.host, 'tools/t.py', 'V = %d\n' % i)
        p.call()
        runs.append(subprocess.run([sys.executable, '-c', 'import sys; sys.path.insert(0, %r); import t; print(t.V)' % w('tools')],
                                   capture_output=True, text=True).stdout.strip())
    check('a tool changed three times in a second runs in its new form', runs == ['1', '2', '3'], runs)
    # a command changes something
    for what, do in (('edited', lambda: put(p.work, 'src/a.cpp', 'int z;\n')), ('added', lambda: put(p.work, 'src/x/n.cpp', 'int n;\n')),
                     ('renamed', lambda: os.rename(w('src/x/n.cpp'), w('src/x/o.cpp'))), ('deleted', lambda: os.remove(w('src/x/o.cpp'))),
                     ('a folder deleted', lambda: shutil.rmtree(w('src/x'))), ('an empty folder', lambda: os.makedirs(w('scratch/q/r'))),
                     ('same size and time', lambda: put(p.work, 'src/a.cpp', 'int y;\n', os.stat(w('src/a.cpp')))),
                     ('other line ends', lambda: put(p.work, 'src/a.cpp', 'int y;\r\n'))):
        before = tree(p.work)
        p.same('by a command: ' + what, p.call(do))
        check('by a command: %s, and it stays so' % what, not p.call() and tree(p.work) == tree(p.host) != before)
    # the program that brings the files back was ended
    p.copy.settle(p.list())
    put(p.work, 'src/late.cpp', 'late\n')
    os.remove(w('scratch/old.txt'))
    p.same('a call that was ended: the next one brings its files back', p.call())
    check('a call that was ended: nothing is lost', tree(p.host).get('src/late.cpp') == 'late\n' and 'scratch/old.txt' not in tree(p.host))
    told = p.call(lambda: (put(p.work, 'disc/G', 'lame'), put(p.work, 'tools/compilers/p/new', 'x'), os.remove(w('tools/compilers/p/cc1'))))
    check('the files of the disc and the compilers cannot be changed by a command', len(told) == 2 and tree(p.host)['disc/G'] == 'game' and
          'tools/compilers/p/new' not in tree(p.host) and 'tools/compilers/p/cc1' in tree(p.host), told)
    p.same('and are as before')
    for n in os.listdir(p.work):                                # the copy is lost, not removed by a command
        if n != '.look':
            shutil.rmtree(w(n))
    before = tree(p.host)
    p.same('a lost copy is made again', p.call())
    check('a lost copy takes nothing with it', tree(p.host) == before)


def both_sides(top):
    p = Pair(top, FILES)
    p.call()

    def h(n):
        return os.path.join(p.host, n)
    p.same('different files on both sides', p.call(lambda: put(p.work, 'src/a.cpp', 'int tool;\n'), lambda: put(p.host, 'src/b.cpp', 'int person;\n')) + p.call())
    check('different files on both sides: both are there', (tree(p.host)['src/a.cpp'], tree(p.host)['src/b.cpp']) == ('int tool;\n', 'int person;\n'))
    for what, do, now in (('edited', lambda: put(p.host, 'src/a.cpp', 'int person;\n'), 'int person;\n'), ('deleted', lambda: os.remove(h('src/a.cpp')), None)):
        put(p.host, 'src/a.cpp', 'int a;\n')
        told = p.call(lambda: put(p.work, 'src/a.cpp', 'int tool %s;\n' % what), do)
        kept = [t for n, t in tree(p.host).items() if n.startswith('scratch/conflict/') and t == 'int tool %s;\n' % what]
        check('the same file on both sides, %s on the host: the host has its own, the other is saved and told' % what,
              tree(p.host).get('src/a.cpp') == now and len(kept) == 1 and len(told) == 1, (told, kept))
        p.same('the same file on both sides, %s: equal again' % what, p.call())
    p.same('the same change on both sides', p.call(lambda: put(p.work, 'src/b.cpp', 'same\n'), lambda: put(p.host, 'src/b.cpp', 'same\n')))
    # lists that come late: the copy is newer than they are
    put(p.host, 'src/a.cpp', 'int a1;\n')
    first = p.list()
    put(p.host, 'src/a.cpp', 'int a2;\n')
    p.copy.settle(p.list())
    p.copy.settle(first)
    check('an older list after a newer one', tree(p.work)['src/a.cpp'] == 'int a2;\n')
    first = p.list()
    put(p.work, 'src/made.cpp', 'made\n')
    put(p.work, 'src/a.cpp', 'int a3;\n')
    os.remove(os.path.join(p.work, 'src/b.cpp'))
    p.copy.settle()
    told = p.copy.settle(first)
    check('a list from before the end of another command', not told and tree(p.work).get('src/made.cpp') == 'made\n' and
          tree(p.work)['src/a.cpp'] == 'int a3;\n' and 'src/b.cpp' not in tree(p.work), told)
    p.same('and then', p.call())
    os.remove(h('src/made.cpp'))
    p.same('a file of a command, deleted on the host', p.call())
    check('it is gone on both sides', 'src/made.cpp' not in tree(p.host))
    put(p.host, 'src/a.cpp', 'int a4;\n')
    p.list()                                                    # sent, but the call never reached the container
    p.same('contents that never came are read', p.call())
    p.sent = {}
    p.same('the host remembers nothing', p.call())


def at_random(top, rounds):
    """4 callers at the same time, with edits on the host between their calls, each side in files of its own: nothing old, nothing lost."""
    for seed in range(rounds):
        r = random.Random(seed)
        p = Pair(os.path.join(top, str(seed)), FILES)
        p.call()
        want, wrong = {}, []

        def change(root, who, k, n):
            f = 'src/%s%d/%d.txt' % (who, k, r.randrange(4))
            if r.random() < 0.25 and want.get(f) is not None:
                os.remove(os.path.join(root, f))
                want[f] = None
            else:
                want[f] = '%04d' % n
                put(root, f, want[f])

        def caller(k):
            for n in range(12):
                change(p.host, 'host', k, n)
                x = look.look_at(p.host, p.host, dict(p.sent))
                p.sent = x['files']
                wrong.extend(p.copy.settle(x))
                now = tree(p.work)
                wrong.extend(('old', k, n, f, t, now.get(f)) for f, t in want.copy().items() if f.startswith('src/host%d/' % k) and now.get(f) != t)
                change(p.work, 'work', k, n)
                wrong.extend(p.copy.settle())
                now = tree(p.host)
                wrong.extend(('lost', k, n, f, t, now.get(f)) for f, t in want.copy().items() if f.startswith('src/work%d/' % k) and now.get(f) != t)
        with cf.ThreadPoolExecutor(4) as ex:
            list(ex.map(caller, range(4)))
        wrong += p.call()
        end = tree(p.host)
        wrong += [f for f, t in want.items() if end.get(f) != t]
        check('4 callers at the same time, number %d' % seed, not wrong and tree(p.work) == end, wrong[:4])


def real():
    """On the host: edits right before a call, through tools/dk.sh."""
    root = os.path.dirname(HERE)
    here, bash = os.path.join(root, 'scratch', 'look'), shutil.which('bash')
    shutil.rmtree(here, ignore_errors=True)

    def dk(*cmd, data=None):
        how = {'stdin': subprocess.DEVNULL} if data is None else {'input': data}
        c = subprocess.run([bash, 'tools/dk.sh'] + ['-i'] * (data is not None) + list(cmd), cwd=root, capture_output=True, **how)
        return c.returncode, c.stdout.decode(), c.stderr.decode()
    for i in range(6):
        put(root, 'scratch/look/a.txt', 'edit %d\n' % ((i + 5) % 10))      # the second one follows the first at once
        put(root, 'scratch/look/a.txt', 'edit %d\n' % i)
        got = dk('cat', 'scratch/look/a.txt')
        check('edit %d of the same size' % i, got == (0, 'edit %d\n' % i, ''), got)
    os.rename(os.path.join(here, 'a.txt'), os.path.join(here, 'A.txt'))
    got = dk('ls', 'scratch/look')
    check('renamed, only the case', got[1].split() == ['A.txt'], got)
    os.remove(os.path.join(here, 'A.txt'))
    got = dk('ls', '-A', 'scratch/look')
    check('deleted', got == (0, '', ''), got)
    got = dk('sh', '-c', 'echo x > scratch/look/b.txt; echo two >&2; mkdir scratch/look/d; exit 7')
    check('a command writes, and its exit code', got == (7, '', 'two\n') and look.read(os.path.join(here, 'b.txt')) == b'x\n' and
          os.path.isdir(os.path.join(here, 'd')), got)
    got = dk('mv', 'scratch/look/b.txt', 'scratch/look/B.txt')
    check('a command renames, only the case', got[0] == 0 and sorted(os.listdir(here)) == ['B.txt', 'd'], (got, os.listdir(here)))
    data = os.urandom(3 << 20)
    got = dk('sha1sum', data=data)
    check('the input of -i', got[1].split()[:1] == [look.sha(data)], got)
    got = dk('sh', '-c', 'cat; echo end')
    check('no input without -i', got == (0, 'end\n', ''), got)
    got = dk('head', '-c', str(20 << 20), '/dev/zero')
    check('much output', got == (0, '\0' * (20 << 20), ''), (got[0], len(got[1]), got[2]))

    def one(i):
        put(root, 'scratch/look/p%d.txt' % i, 'call %d' % i)
        got = dk('sh', '-c', 'cat scratch/look/p%d.txt; echo %d > scratch/look/o%d.txt' % (i, i, i))
        return got == (0, 'call %d' % i, '') and look.read(os.path.join(here, 'o%d.txt' % i)) == b'%d\n' % i or got
    with cf.ThreadPoolExecutor(6) as ex:
        got = list(ex.map(one, range(18)))
    check('6 calls at the same time', all(x is True for x in got), got)
    shutil.rmtree(here)
    check('a folder deleted', dk('ls', 'scratch/look')[0] == 2)


if __name__ == '__main__':
    if sys.argv[1:] == ['--real']:
        real()
    else:
        with tempfile.TemporaryDirectory() as t:
            one_side(os.path.join(t, 'one'))
            both_sides(os.path.join(t, 'both'))
            at_random(t, 4)
    print('%d failed' % bad if bad else 'all ok')
    sys.exit(bool(bad))
