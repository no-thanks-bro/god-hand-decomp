#!/usr/bin/env python3
"""The working copy on the fast side: brings it up to date and runs a command on it. tools/dk.sh calls it, on the host.

A look at a file through a shared folder costs 5 to 20 ms, in a folder of the container's own 0.01 ms, on the host itself almost
nothing. So the commands work on a copy of this checkout in a volume, /work; the checkout itself is mounted as /host.

    before a command   The host lists every file with size and times (0.05 s) and sends the list, with the contents of the files that
                       changed since the last list it sent, and the command. In the container the copy is made equal: new, changed and
                       removed files. When this list is not newer than the last one, or a file was written by the container since, or
                       contents are missing, the file itself is read from /host. So nothing depends on what the host remembers.
    after it           What the command wrote, changed or removed in /work goes to /host; every 5 seconds while it runs, too.

Both directions are one comparison of three versions of a file: /host, /work and the one that both had last (Copy.settle). When both
sides changed a file, the one of the host stays, that of the command is saved as scratch/conflict/<time>/<file> and the call says so.

The changed copy of the compiler in tools/compilers/ (tools/compiler_copy.py) is made on the host, before the list, when it is missing or damaged.

Not copied: build/ and asm/ (volumes of their own), .git, .lanes/, iso/, __pycache__/. disc/ and tools/compilers/ are only read: of
a worktree they are those of the clone.
"""
import hashlib
import io
import json
import os
import subprocess
import sys
import threading
import time

LEAVE = ('.git', '.lanes', '.look', 'asm', 'build', 'iso')      # at the top of the checkout
FIXED = ('disc', 'tools/compilers')
READ_ONLY = ('disc/', 'tools/compilers/')
UNKNOWN = 0                                                      # in place of the state of a file: it has to be read


def scan(root, stat, start='', skip=(), files=None, dirs=None):
    """-> {file: its state}, {folder}; paths relative to root"""
    files, dirs = {} if files is None else files, set() if dirs is None else dirs
    try:
        with os.scandir(os.path.join(root, start)) as it:
            entries = list(it)
    except (FileNotFoundError, NotADirectoryError):
        return files, dirs
    for e in entries:
        p = start + '/' + e.name if start else e.name
        if e.name == '__pycache__' or p in skip or (not start and e.name in LEAVE):
            continue
        try:
            if e.is_dir(follow_symlinks=False):
                dirs.add(p)
                scan(root, stat, p, skip, files, dirs)
            elif e.is_file(follow_symlinks=False):
                files[p] = stat(e.stat(follow_symlinks=False))
        except FileNotFoundError:                                # gone since the listing
            pass
    return files, dirs


# ------------------------------------------------------------------ in the container
def on_disk(s):
    return [s.st_size, s.st_mtime_ns, s.st_ctime_ns, s.st_ino]


def sha(data):
    return None if data is None else hashlib.sha1(data).hexdigest()


def read(path):
    try:
        with open(path, 'rb') as f:
            return f.read()
    except (FileNotFoundError, NotADirectoryError, IsADirectoryError):
        return None


class Copy:
    """work: the copy of host. In work/.look/ stand the time of the last list, and state.json: the folders, and for every
    file [state on the host, state in work, hash of the contents that both had]."""

    def __init__(self, host, work):
        self.host, self.work, self.own = host, work, os.path.join(work, '.look')
        os.makedirs(self.own, exist_ok=True)

    def load(self):
        try:
            s = json.loads(read(os.path.join(self.own, 'state.json')) or b'')
        except ValueError:
            s = {}
        return s or {'files': {}, 'dirs': []}

    def save(self, name, text):
        p = os.path.join(self.own, name)
        with open(p + '.new', 'w') as f:
            f.write(text)
        os.replace(p + '.new', p)

    def now(self, p):
        try:
            return on_disk(os.lstat(os.path.join(self.work, p)))
        except (FileNotFoundError, NotADirectoryError):
            return None

    def real(self, p, exact):
        """The contents on the host as they are now, past every cache. exact: the case of the name matters."""
        path = os.path.join(self.host, p)
        try:
            if exact and os.path.basename(p) not in os.listdir(os.path.dirname(path)):
                return None
        except (FileNotFoundError, NotADirectoryError):
            return None
        try:
            fd = os.open(path, os.O_RDONLY | os.O_DIRECT)
            try:
                return b''.join(iter(lambda: os.read(fd, 1 << 20), b''))
            finally:
                os.close(fd)
        except OSError:                                         # no such file, or no such way of reading here
            return read(path)

    def put(self, p, data, was):
        """Write or remove a file of the copy, unless somebody has written it since the scan -> done?"""
        path = os.path.join(self.work, p)
        if data is None:
            if self.now(p) != was:
                return False
            if was:
                os.remove(path)
            if p.endswith('.py'):                               # python knows a translation by whole seconds and size alone
                stem, cache = os.path.basename(p)[:-2], os.path.join(os.path.dirname(path), '__pycache__')
                for n in os.listdir(cache) if os.path.isdir(cache) else ():
                    if n.startswith(stem):
                        os.remove(os.path.join(cache, n))
            return True
        os.makedirs(os.path.dirname(path), exist_ok=True)
        tmp = os.path.join(self.own, 'new.%d' % threading.get_ident())
        with open(tmp, 'wb') as f:
            f.write(data)
        os.chmod(tmp, 0o755)
        t = time.time_ns()
        if was:                                                 # always later than the last version, for python by a second
            t = max(t, (was[1] // 10 ** 9 + 1) * 10 ** 9 if p.endswith('.py') else was[1] + 10 ** 6)
        os.utime(tmp, ns=(t, t))
        if self.now(p) != was:
            os.remove(tmp)
            return False
        os.replace(tmp, path)
        return True

    def give(self, p, data):
        """Write or remove a file of the host."""
        path = os.path.join(self.host, p)
        if data is None:
            os.remove(path)
            return
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'wb', buffering=0) as f:
            rest = memoryview(data)
            while rest:
                rest = rest[f.write(rest):]

    def one(self, p, state, was, look, trust):
        """Settle one file -> its new state, what to tell; or None: once more. was: its state in the copy at the scan"""
        (h0, w0, base), seen = state, was
        listed = look and look['files'].get(p)
        fresh = trust and h0 != UNKNOWN                         # the list is right about this file
        if fresh and listed != h0 and not listed:
            theirs = None
        elif fresh and listed != h0 and p in look['data']:
            theirs = look['data'][p]
        else:
            theirs = self.real(p, not listed)
        mine, changed = None, was != w0
        if changed and was:
            mine = read(os.path.join(self.work, p))
            if mine is None or self.now(p) != was:
                return None
            if time.time_ns() - max(was[1:3]) < 2 * 10 ** 7:    # a second change in the same moment would have the same time
                was = UNKNOWN
        a, b = sha(theirs), sha(mine) if changed else base
        told, given = '', False
        if a != b:
            if b != base and a == base and not p.startswith(READ_ONLY):
                self.give(p, mine)                              # only the command changed it
                a, given = b, True
            else:
                if b != base and mine is not None:
                    if p.startswith(READ_ONLY):
                        told = '%s is never changed by a command; it is as before' % p
                    else:
                        keep = time.strftime('scratch/conflict/%H%M%S/') + p
                        self.give(keep, mine)
                        told = '%s was changed by the command and outside of it: the version of the command is in %s' % (p, keep)
                if not self.put(p, theirs, seen):
                    return None
                was = self.now(p)
        if a is None:
            return [UNKNOWN if given else None, None, None], told
        if given:
            h = UNKNOWN
        elif trust:
            h = listed or UNKNOWN
        else:
            h = h0 if a == base else UNKNOWN
        return [h, was, a], told

    def settle(self, look=None):
        """Make both sides equal. look: the list of the host {'time', 'files', 'dirs', 'data'}; without it only what changed
        in the copy goes to the host. -> [what to tell]"""
        import fcntl                                            # the host may have none
        with open(os.path.join(self.own, 'lock'), 'w') as f:
            fcntl.flock(f, fcntl.LOCK_EX)
            told = []
            for _ in range(8):
                again, more = self.round(look)
                told += more
                if not again:
                    break
            else:
                told.append('these files changed all the time: ' + ' '.join(again[:5]))
            return told

    def round(self, look):
        s, last = self.load(), int(read(os.path.join(self.own, 'time')) or 0)
        files, trust = s['files'], bool(look) and look['time'] > last
        work, dirs = scan(self.work, on_disk)
        if files and not any(p.startswith('config/') for p in work):     # the copy is lost, nobody removed all this
            s = {'files': {}, 'dirs': []}
            files = s['files']
        listed, none = look['files'] if look else {}, [None, None, None]
        todo = [p for p in files.keys() | work.keys() | listed.keys()
                if work.get(p) != files.get(p, none)[1] or look and listed.get(p) != files.get(p, none)[0]]
        out, told, again = {}, [], []

        def step(p):
            try:
                out[p] = self.one(p, files.get(p, none), work.get(p), look, trust)
            except OSError as e:
                out[p] = files.get(p, none), '%s: %s' % (p, e)
        # what was removed goes first: for the host A.cpp and a.cpp are one file, and a folder can take the place of a file
        gone = {p for p in todo if p in files and (p not in work or look and p not in listed)}
        for group in ([p for p in todo if p in gone], [p for p in todo if p not in gone]):
            jobs = iter(group)
            lock = threading.Lock()

            def worker():
                while True:
                    with lock:
                        p = next(jobs, None)
                    if p is None:
                        return
                    step(p)
            crew = [threading.Thread(target=worker) for _ in range(min(16, len(group)))] if len(group) > 1 else []
            for t in crew:
                t.start()
            for t in crew:
                t.join()
            worker()
        for p, r in out.items():
            if r is None:
                again.append(p)
                continue
            if r[1]:
                told.append(r[1])
            if r[0] == none:
                files.pop(p, None)
            else:
                files[p] = r[0]
        known = set(s['dirs'])
        left = self.folders(known, set(look['dirs']) if trust else known, dirs)
        if out or left != known:
            s['dirs'] = sorted(left)
            self.save('state.json', json.dumps(s, separators=(',', ':')))
        if trust and not again:
            self.save('time', str(look['time']))
        return again, told

    def folders(self, known, theirs, mine):
        left = set()

        def on(where, how, d):
            try:
                if how is os.rmdir and where == self.work and os.path.isdir(os.path.join(where, d, '__pycache__')):
                    subprocess.call(['rm', '-rf', os.path.join(where, d, '__pycache__')])
                how(os.path.join(where, d))
                return True
            except FileExistsError:
                return True
            except OSError:
                return False
        for d in sorted(known | theirs | mine):
            if (d in theirs) == (d in mine):
                left |= {d} if d in mine else set()
            elif d not in known and on(self.host if d in mine else self.work, os.mkdir, d):
                left.add(d)
        for d in sorted((known & (theirs ^ mine)), reverse=True):
            if not on(self.work if d in mine else self.host, os.rmdir, d):
                on(self.host if d in mine else self.work, os.mkdir, d)
                left.add(d)
        return left


def killed():
    """How many programs the kernel has ended here for want of memory."""
    for line in (read('/sys/fs/cgroup/memory.events') or b'').decode().splitlines():
        if line.startswith('oom_kill '):
            return int(line.split()[1])
    return 0


def inside(get):
    """The part in the container. get(n): the next n bytes from the host"""
    def tell(lines):
        for x in lines:
            sys.stderr.write('dk.sh: %s\n' % x)
        sys.stderr.flush()
        return bool(lines)
    head = json.loads(get(int(get(10))))
    look, copy, wrong = head['look'], None, False
    if look:
        look['data'] = {p: get(n) for p, n in look['data']}
    stdin = subprocess.DEVNULL
    if head['stdin'] is not None:
        stdin = os.memfd_create('stdin')
        rest = memoryview(get(head['stdin']))
        while rest:
            rest = rest[os.write(stdin, rest):]
        os.lseek(stdin, 0, os.SEEK_SET)
    if look:
        copy = Copy('/host', '/work')
        wrong = tell(copy.settle(look))
        del look
    cwd = '/work' + head['cwd']
    before = killed()
    p = subprocess.Popen(['timeout', '-k', '5', str(head['timeout'])] + head['cmd'], stdin=stdin, cwd=cwd if os.path.isdir(cwd) else '/work',
                         env=dict(os.environ, DK_NAME=head['name']))
    if copy:
        end = threading.Event()

        def meanwhile():
            nonlocal wrong
            while not end.wait(5):
                try:
                    wrong |= tell(copy.settle())
                except OSError:                                 # the last one, below, tells it
                    pass
        t = threading.Thread(target=meanwhile)
        t.start()
    rc = p.wait()
    if copy:
        end.set()
        t.join()
        try:
            wrong |= tell(copy.settle())
        except OSError as e:
            wrong = tell(['what the command wrote stays in /work until the next call: %s' % e])
    if rc < 0:
        rc = 128 - rc
    if rc == 124:
        tell(['stopped after %s seconds (DK_TIMEOUT)' % head['timeout']])
    if rc and killed() > before:
        tell(['OUT OF MEMORY: a program was ended because the container %s reached its limit of %s; give it less work at once' %
              (head['name'], head['memory'])])
    return rc or int(wrong)


# ------------------------------------------------------------------ on the host
def listed(s):
    return [s.st_size, s.st_mtime_ns, s.st_ctime_ns]


def look_at(root, clone, sent):
    """The list of a checkout; with the contents of what is not as in sent. clone: where disc/ and tools/compilers/ are"""
    look = {'time': time.time_ns(), 'data': {}}
    look['files'], dirs = scan(root, listed, skip=FIXED)
    for f in FIXED:
        dirs.add(f)
        scan(clone, listed, f, files=look['files'], dirs=dirs)
    look['dirs'] = sorted(dirs)
    for p, s in look['files'].items():
        if s[1] > look['time'] - 10 ** 8:                       # the next change could get the same time: this state counts once only
            s.append(look['time'])
        if sent.get(p) != s:
            look['data'][p] = read(os.path.join(clone if p.startswith(READ_ONLY) else root, p))
            if look['data'][p] is None:                         # the container reads it
                del look['data'][p]
    return look


class Docker:
    """The three calls of Docker's own interface that are needed; the program `docker` takes 0.4 s for each."""

    def __init__(self):
        self.where = [os.environ.get('DOCKER_HOST', '')] + (['npipe:////./pipe/dockerDesktopLinuxEngine', 'npipe:////./pipe/docker_engine']
                                                            if os.name == 'nt' else ['unix:///var/run/docker.sock'])

    def connect(self):
        for i in range(100):
            for w in self.where:
                kind, _, path = w.partition('://')
                try:
                    if kind == 'npipe':
                        return open(path.replace('/', '\\'), 'r+b', buffering=0)
                    if kind == 'unix':
                        import socket
                        s = socket.socket(socket.AF_UNIX)
                        s.connect(path)
                        return s.makefile('rwb', buffering=0)
                except FileNotFoundError:
                    continue
                except OSError:                                 # every place of the pipe is taken for a moment
                    self.where = [w]
                    time.sleep(0.05)
                    break
            else:
                raise SystemExit('dk.sh: Docker does not run')
        raise SystemExit('dk.sh: Docker does not answer')

    @staticmethod
    def send(f, data):
        rest = memoryview(data)
        while rest:
            rest = rest[f.write(rest[:1 << 20]):]

    def ask(self, method, path, body=None, stream=False):
        """-> status, answer, None; stream: -> status, the open connection, a reader of it"""
        data = json.dumps(body).encode() if body is not None else b''
        f = self.connect()
        self.send(f, ('%s %s HTTP/1.1\r\nHost: docker\r\nContent-Type: application/json\r\nContent-Length: %d\r\n%s\r\n' % (
            method, path, len(data), 'Connection: Upgrade\r\nUpgrade: tcp\r\n' if stream else 'Connection: close\r\n')).encode() + data)
        r = io.BufferedReader(f, 1 << 16)
        status, head = int(r.readline().split()[1]), {}
        while True:
            k, colon, v = r.readline().decode('latin-1').partition(':')
            if not colon:
                break
            head[k.lower()] = v.strip()
        if stream and status in (101, 200):
            return status, f, r
        out = b''
        if head.get('transfer-encoding') == 'chunked':
            while True:
                n = int(r.readline(), 16)
                out += r.read(n)
                r.readline()
                if not n:
                    break
        else:
            out = r.read(int(head.get('content-length', 0)))
        f.close()
        return status, json.loads(out or b'null'), None

    def container(self, name):
        """-> setup of the container when it runs, else None"""
        status, c, _ = self.ask('GET', '/containers/%s/json' % name)
        return c['Config']['Labels'].get('godhand.setup', '') if status == 200 and c['State']['Running'] else None

    def run(self, name, cmd, data):
        """Run cmd with data as its input; what it prints goes to our own output -> its exit code"""
        status, x, _ = self.ask('POST', '/containers/%s/exec' % name,
                                {'Cmd': cmd, 'AttachStdin': True, 'AttachStdout': True, 'AttachStderr': True, 'WorkingDir': '/'})
        if status != 201:
            raise SystemExit('dk.sh: %s' % x)
        status, f, r = self.ask('POST', '/exec/%s/start' % x['Id'], {'Detach': False, 'Tty': False}, stream=True)
        if r is None:
            raise SystemExit('dk.sh: %s' % f)
        try:
            for d in data:
                self.send(f, d)
        except OSError:                                         # it has ended already; its words say why
            pass
        out = {1: sys.stdout.buffer, 2: sys.stderr.buffer}
        try:
            while True:
                head = r.read(8)
                if len(head) < 8:
                    break
                left = int.from_bytes(head[4:], 'big')
                while left:
                    d = r.read1(min(left, 1 << 16))
                    if not d:
                        break
                    left -= len(d)
                    out[head[0]].write(d)
                    out[head[0]].flush()
        except OSError:                                         # nobody reads our output any more, or the container went away
            sys.stdout = None
        for i in range(500):
            status, x2, _ = self.ask('GET', '/exec/%s/json' % x['Id'])
            if status != 200 or not x2['Running'] or sys.stdout is None and i > 5:
                break
            time.sleep(0.02)
        return 125 if status != 200 or x2.get('ExitCode') is None else x2['ExitCode']


START = """import os, sys
def get(n):
    b = bytearray()
    while len(b) < n:
        x = os.read(0, min(n - len(b), 1 << 20))
        if not x: sys.exit('dk.sh: the connection ended early')
        b += x
    return bytes(b)
exec(compile(get(int(get(10))), 'look.py', 'exec'), {'__name__': 'inside', 'get': get})
"""


UP = 221         # exit code for tools/dk.sh: start the container, or make it anew, and call again


def compiler(clone):
    """The changed copy of the compiler (tools/compiler_copy.py) is made here, when it is missing or damaged: no command can write into tools/compilers/."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import compiler_copy
    if os.path.exists(os.path.join(clone, compiler_copy.FROM)):
        try:
            compiler_copy.make(clone)
        except (OSError, ValueError) as e:
            sys.stderr.write('dk.sh: %s\n' % e)


def outside(args):
    """The part on the host: look.py NAME SETUP MEMORY CLONE CWD WITH_STDIN TRIED CMD..., called by tools/dk.sh in the root of the checkout"""
    name, setup, memory, clone, cwd, stdin, tried = args[:7]
    docker = Docker()
    have = docker.container(name)
    if have != setup and not tried:
        return UP
    if have is None:
        raise SystemExit('dk.sh: the container %s does not run' % name)
    given = sys.stdin.buffer.read() if stdin == 'yes' else None
    look, blobs, note = None, {}, os.path.join('build', 'look.json')
    if have == setup:                                           # an older one that is still at work has the checkout itself as /work
        try:
            sent = json.loads(read(note) or b'{}')
        except ValueError:
            sent = {}
        compiler(clone)
        look = look_at('.', clone, sent)
        blobs = look['data']
        look['data'] = [[p, len(d)] for p, d in blobs.items()]
    if blobs:                                                   # only a help for the next call: what is missing is read from /host
        try:
            with open('%s.%d' % (note, os.getpid()), 'w') as f:
                json.dump(look['files'], f)
            os.replace(f.name, note)
        except OSError:
            pass
    own = read(os.path.abspath(__file__))
    head = json.dumps({'look': look, 'stdin': None if given is None else len(given), 'cwd': cwd, 'cmd': args[7:], 'name': name,
                       'memory': memory, 'timeout': int(os.environ.get('DK_TIMEOUT') or 900)}).encode()
    rc = docker.run(name, ['python3', '-IS', '-c', START],
                    [b'%010d' % len(own) + own + b'%010d' % len(head) + head] + list(blobs.values()) + ([given] if given else []))
    if rc == 137:
        sys.stderr.write('dk.sh: the call was ended from outside, or for want of memory (the container has %s)\n' % memory)
    return 1 if rc == UP else rc


if __name__ == 'inside':
    sys.exit(inside(get))                                       # noqa: F821  (START defines it)
elif __name__ == '__main__':
    sys.exit(outside(sys.argv[1:]))
