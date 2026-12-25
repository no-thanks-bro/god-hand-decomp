#!/usr/bin/env python3
"""Near-copies of finished functions, written, checked and committed without anyone at it.

    python tools/propagate.py               one run, with its log on the screen (on the PC itself, not in the container)
    python tools/propagate.py --start       the same in the background; returns at once (what tools/land.sh can call)
    python tools/propagate.py --dry         everything but the commit; the files stay in .lanes/propagate to be looked at
    python tools/propagate.py --status      the last lines of the log, and whether it has stopped
    python tools/propagate.py --again       after a stop, when its cause is gone; then a run

A run takes the current main into a working copy of its own (.lanes/propagate) and looks for functions that are still assembly and have
the same or nearly the same code as a finished one. tools/sisters.py writes their text. One that is a MATCH is put in the
place of its INCLUDE_ASM line, and its source file is compared as a whole in every image. Then tools/verify.sh checks everything together;
when it refuses, the functions are halved until the bad one is found. What is left becomes one commit by tools/land.sh, with its full check.
Then once more, as long as main moves or new functions came in.

What it never does:
  - invent something. A function without a name, a class that no header declares, a member that only an unrelated class has, a text that would
    use constants of an unrelated class: held, with the reason (build/propagate.json in its container). It is tried again when the text
    of the pattern, the names or the headers of the two classes are others;
  - touch a file that another working copy has changed (or the main folder);
  - set ALLOW_UNDO or ALLOW_PROTECTED: it takes them out of its environment;
  - run twice at a time: a lock of the kernel on .git/propagate.lock, which ends with its process.
After LIMIT refusals in a row (a commit that was not taken, or an error) it stops: the log says why, and every further call
only says so until --again. Log and state: build/propagate.log and build/propagate.state in the main folder.
"""
import collections
import contextlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
import traceback

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LANE = 'propagate'
LIMIT = 3                       # refusals in a row
ROUNDS = 6                      # commits in one run
MINUTES = 15                    # for writing texts in one round; what is left comes in the next one
LEAST = 0.85                    # how similar the opcodes must be
OUTSIDE = re.compile(r'(CLAUDE\.md$|\.claude/|include/(vu0|eectrl|include_asm))')     # headers and files that it leaves alone


# ================================================================== on the PC: git, the lock, the commit
class Refused(Exception):
    """This run ends and counts as a refusal."""


def git(*args, at=None):
    env = dict(os.environ, GIT_OPTIONAL_LOCKS='0', GIT_ASK_YESNO='false')
    r = subprocess.run(['git', '-C', at or ROOT, *args], capture_output=True, text=True, encoding='utf-8', errors='replace', env=env)
    if r.returncode:
        raise Refused('git %s: %s' % (' '.join(args[:3]), (r.stderr.strip().split('\n') or [''])[0][:200]))
    return r.stdout


def bash():
    """The bash that belongs to git: on Windows the first one that a program finds by itself is another."""
    if os.name != 'nt':
        return 'bash'
    x = os.path.dirname(os.path.abspath(subprocess.run(['git', '--exec-path'], capture_output=True, text=True).stdout.strip() or '.'))
    while os.path.dirname(x) != x:
        for p in (os.path.join(x, 'bin', 'bash.exe'), os.path.join(x, 'usr', 'bin', 'bash.exe')):
            if os.path.exists(p):
                return p
        x = os.path.dirname(x)
    return shutil.which('bash') or 'bash'


def call(at, *cmd, text=None, seconds=7200):
    """(exit code, output) of a script of the working copy `at`."""
    env = {k: v for k, v in os.environ.items() if k not in ('ALLOW_UNDO', 'ALLOW_PROTECTED', 'LAND_COPY', 'LAND_ROOT')}
    env['DK_TIMEOUT'] = str(seconds)
    try:
        r = subprocess.run([bash(), *cmd], cwd=at, input=text, stdin=None if text is not None else subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, text=True, encoding='utf-8', errors='replace', env=env, timeout=seconds + 60)
    except subprocess.TimeoutExpired:
        raise Refused('%s did not end in %d minutes' % (cmd[0], seconds // 60)) from None
    return r.returncode, r.stdout


def copies():
    """[(folder, branch)] of all working copies; the first one is the main folder."""
    out, path = [], None
    for x in git('worktree', 'list', '--porcelain').split('\n'):
        if x.startswith('worktree '):
            path = x[9:]
            out.append((path, ''))
        elif x.startswith('branch ') and out:
            out[-1] = path, x[7:].replace('refs/heads/', '')
    return out


def busy():
    """{file: working copy} of all that is changed in another working copy and not in main."""
    out = {}
    for path, branch in copies():
        if branch == 'lane/' + LANE or not os.path.isdir(path):
            continue
        base = git('merge-base', 'main', 'HEAD', at=path).strip()
        for x in (git('diff', '--name-only', '--no-renames', '-z', base, at=path) + git('ls-files', '--others', '--exclude-standard', '-z', at=path)).split('\0'):
            if x.startswith(('src/', 'include/', 'config/')):
                out.setdefault(x, os.path.basename(path))
    return out


class Place:
    """The files of a run in the main folder."""

    def __init__(self, main, quiet=False):
        self.main, self.quiet = main, quiet
        d = os.path.join(main, 'build')
        os.makedirs(d, exist_ok=True)
        self.log_file, self.state_file = os.path.join(d, 'propagate.log'), os.path.join(d, 'propagate.state')
        self.state = {'seen': '', 'refusals': 0, 'stopped': ''}
        with contextlib.suppress(OSError, ValueError), open(self.state_file, encoding='utf-8') as f:
            self.state.update(json.load(f))

    def save(self, **what):
        self.state.update(what)
        with open(self.state_file + '.new', 'w', encoding='utf-8') as f:
            json.dump(self.state, f, indent=1)
        os.replace(self.state_file + '.new', self.state_file)

    def log(self, text):
        text = '\n'.join(time.strftime('%Y-%m-%d %H:%M:%S  ', time.gmtime()) + x for x in str(text).rstrip().split('\n'))
        if not self.quiet:
            print(text, flush=True)
        with contextlib.suppress(OSError):
            if os.path.getsize(self.log_file) > 400000:
                with open(self.log_file, encoding='utf-8') as f:
                    rest = f.read()[-200000:]
                with open(self.log_file, 'w', encoding='utf-8') as f:
                    f.write(rest[rest.index('\n') + 1:])
        with open(self.log_file, 'a', encoding='utf-8') as f:
            f.write(text + '\n')

    def refusal(self, why):
        n = self.state['refusals'] + 1
        self.save(refusals=n)
        self.log('REFUSED (%d of %d in a row): %s' % (n, LIMIT, why))
        if n >= LIMIT:
            self.save(stopped=str(why)[:2000])
            self.log('STOPPED after %d refusals in a row. The last reason is the one above. When its cause is gone: python tools/propagate.py --again' % n)


@contextlib.contextmanager
def lock(path):
    """Yields whether this process has it. The kernel frees it when the process ends."""
    f = open(path, 'a+')
    try:
        try:
            if os.name == 'nt':
                import msvcrt
                f.seek(0)
                msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            yield False
            return
        yield True
    finally:
        f.close()


def concerns(old, new):
    """Can the step from one commit to the other bring new copies?"""
    if not old:
        return True
    with contextlib.suppress(Refused):
        return bool(git('diff', '--name-only', old, new, '--', 'src', 'include', 'config', 'tools').strip())
    return True


def fresh(place):
    """The working copy of this tool, on the current main and without changes -> its folder."""
    lane = os.path.join(place.main, '.lanes', LANE)
    if not os.path.isdir(lane):
        code, out = call(place.main, 'tools/lane.sh', 'new', LANE)
        if code:
            raise Refused('no working copy: ' + out.strip()[-300:])
    if git('rev-parse', '--abbrev-ref', 'HEAD', at=lane).strip() != 'lane/' + LANE or git('rev-list', '--count', 'main..lane/' + LANE).strip() != '0':
        raise Refused('.lanes/%s is not as this tool left it: another branch, or commits that are not in main' % LANE)
    if git('status', '--porcelain', at=lane).strip():         # left by a run that was cut off: kept as a text, and made again
        with open(os.path.join(place.main, 'build', 'propagate.left.patch'), 'w', encoding='utf-8', newline='\n') as f:
            f.write(git('diff', 'HEAD', at=lane))
        git('reset', '-q', at=lane)
        git('checkout', '-q', '--', '.', at=lane)
        git('clean', '-fdq', '--', 'src', 'include', 'config', at=lane)
    code, out = call(place.main, 'tools/lane.sh', 'sync', LANE)
    if 'SYNC: OK' not in out or git('status', '--porcelain', at=lane).strip():
        raise Refused('the working copy could not be brought up to main: ' + out.strip()[-300:])
    return lane


def result_of(out):
    """The answer of the part in the container: the last line that begins with RESULT_JSON."""
    for x in reversed(out.split('\n')):
        if x.startswith('RESULT_JSON '):
            return json.loads(x[12:])
    raise Refused('the part in the container broke off:\n' + '\n'.join(out.strip().split('\n')[-15:])[-1800:])


def message(done):
    """The line of the commit: how many, like which, and where."""
    like, where = (list(dict.fromkeys(x[k] for x in done)) for k in ('like', 'unit'))
    show = lambda l, n: ', '.join(l[:n]) + (' and %d more' % (len(l) - n) if len(l) > n else '')      # noqa: E731
    return '%s: %d function%s like %s' % (show(where, 4), len(done), 's' * (len(done) != 1), show(like, 3))


def landed(out):
    """(the RESULT line of tools/land.sh, was it taken?)"""
    x = next((x for x in reversed(out.strip().split('\n')) if x.startswith('RESULT:')), 'RESULT: NOT LANDED - no RESULT line: ' + out.strip()[-300:])
    return x, x.startswith('RESULT: LANDED ')


def once(place, dry=False, minutes=MINUTES):
    """One round: write, check, commit -> is there anything left to do?"""
    lane = fresh(place)
    head = git('rev-parse', 'HEAD', at=lane).strip()
    for attempt in range(3):
        taken = busy()
        place.log('on %s; %d files are left out because a working copy has changed them' % (head[:7], len(taken)))
        code, out = call(lane, 'tools/dk.sh', '-i', 'python3', 'tools/propagate.py', '--inside', str(minutes), text=json.dumps({'busy': taken}), seconds=7200)
        got = result_of(out)
        for x in got['log']:
            place.log('  ' + x)
        if got.get('error'):
            raise Refused(got['error'])
        touched = set(git('diff', '--name-only', '-z', 'HEAD', at=lane).split('\0') + git('ls-files', '--others', '--exclude-standard', '-z', at=lane).split('\0')) - {''}
        if touched != set(got['files']):
            raise Refused('the working copy has other changes than were written: ' + ' '.join(sorted(touched ^ set(got['files'])))[:300])
        late = sorted(touched & busy().keys())
        if not late:
            break
        place.log('changed by a working copy in the meantime, so once more without: ' + ' '.join(late))
        fresh(place)
    else:
        raise Refused('other working copies change the same files again and again: ' + ' '.join(late)[:300])
    if not got['done']:
        return got['rest']
    if dry:
        place.log('--dry: nothing is committed; %d functions in %s' % (len(got['done']), lane))
        return False
    line, ok = landed(call(lane, 'tools/land.sh', message(got['done']))[1])
    place.log(line)
    if not ok:
        raise Refused(line)
    place.save(refusals=0)
    return True


def run(place, dry=False, minutes=MINUTES):
    for _ in range(ROUNDS):
        now = git('rev-parse', 'main').strip()
        if now == place.state['seen'] and not dry:
            return 0
        if not dry and not concerns(place.state['seen'], now):
            place.save(seen=now)
            continue
        try:
            more = once(place, dry, minutes)
        except Refused as e:
            place.refusal(e)
            return 1
        except Exception:                                   # noqa: BLE001  unattended: nothing may end without a word
            place.refusal('an error of this tool:\n' + traceback.format_exc()[-1500:])
            return 1
        if dry:
            return 0
        if not more:
            place.save(seen=now, refusals=0)
    return 0


def background():
    """This script as a process of its own that does not end with the one that called it."""
    how = {'creationflags': 0x08000000 | 0x00000200} if os.name == 'nt' else {'start_new_session': True}      # no window, a group of its own
    subprocess.Popen([sys.executable, os.path.abspath(__file__), '--quiet'], cwd=os.path.dirname(os.path.abspath(git('rev-parse', '--path-format=absolute', '--git-common-dir').strip())),
                     stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, close_fds=True, **how)


def host(args):
    known = ('--start', '--quiet', '--dry', '--status', '--again', '--minutes')
    if [x for x in args if x.startswith('-') and x not in known]:
        print(__doc__)
        return 0 if args[0] in ('-h', '--help') else 2
    if '--start' in args:
        background()
        return 0
    common = git('rev-parse', '--path-format=absolute', '--git-common-dir').strip()
    place = Place(os.path.dirname(common), '--quiet' in args)
    if '--status' in args:
        with lock(os.path.join(common, 'propagate.lock')) as mine:
            print('stopped: ' + place.state['stopped'] if place.state['stopped'] else 'a run is on' if not mine else 'nothing runs')
        with contextlib.suppress(OSError), open(place.log_file, encoding='utf-8') as f:
            print(''.join(f.readlines()[-20:]), end='')
        return 0
    with lock(os.path.join(common, 'propagate.lock')) as mine:
        if not mine:
            if '--quiet' not in args:
                print('another run is on; at its end it looks whether main has moved')
            return 0
        if '--again' in args:
            place.save(stopped='', refusals=0, seen='')
        if place.state['stopped']:
            if '--quiet' not in args:
                print('stopped: %s\n(--again when the cause is gone)' % place.state['stopped'])
            return 3
        return run(place, '--dry' in args, int(args[args.index('--minutes') + 1]) if '--minutes' in args else MINUTES)


# ================================================================== in the container: the texts and the check
ASM_LINE = r'^[ \t]*INCLUDE_ASM\(%s\)[ \t]*;?[ \t]*\n?'
OPEN_LINE = re.compile(r'^[ \t]*INCLUDE_(ASM|DATA)\b', re.M)
COMMENT = re.compile(r'"(?:\\.|[^"\\\n])*"|[ \t]*/\*.*?\*/|[ \t]*//[^\n]*', re.S)
KEEP = re.compile(r'/\*\s*(FAKE|GUESS)\b|not used')


def read(path):
    try:
        with open(os.path.join(ROOT, path), encoding='utf-8') as f:
            return f.read()
    except FileNotFoundError:
        return None


def write(files):
    """{path: text, or None: the file is not there}"""
    for path, text in files.items():
        p = os.path.join(ROOT, path)
        if text is None:
            with contextlib.suppress(FileNotFoundError):
                os.remove(p)
        elif read(path) != text:
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, 'w', encoding='utf-8', newline='\n') as f:
                f.write(text)


class Files(dict):
    """The files as they are to become; what is not changed yet comes from the disk."""

    def __missing__(self, path):
        self[path] = read(path)
        return self[path]


def perform(ops, files):
    """The steps of one function on the texts -> '' or why not; nothing is changed then."""
    new = dict(files)

    def text(path):
        return new[path] if path in new else files[path]
    for kind, path, *x in ops:
        t = text(path)
        if kind == 'new':
            new[path] = x[0] if t is None else t
            continue
        if t is None:
            return '%s is not there' % path
        if kind == 'code':                                  # its text in the place of its line
            if len(re.findall(ASM_LINE % re.escape(x[0]), t, re.M)) != 1:
                return '%s has no line INCLUDE_ASM(%s)' % (path, x[0])
            t = re.sub(ASM_LINE % re.escape(x[0]), lambda m: x[1].strip('\n') + '\n', t, flags=re.M)
        elif kind == 'gone':                                # a type function, which the compiler writes from now on
            t = re.sub(ASM_LINE % re.escape(x[0]) + r'\n?', '', t, flags=re.M)
        elif kind == 'include':
            line = '#include "%s"\n' % x[0]
            if line not in t:
                k = [m.end() for m in re.finditer(r'^[ \t]*#[ \t]*include[^\n]*\n', t, re.M) if 'include_asm.h' not in m.group()]
                k = k[-1] if k else 0
                t = t[:k] + line + t[k:]
        elif kind == 'swap':                                # some lines of a header
            if t.count(x[0]) != 1:
                return '%s is another one now' % path
            t = t.replace(x[0], x[1])
        new[path] = t
    for path in {o[1] for o in ops if o[0] == 'code'}:
        if not OPEN_LINE.search(new[path]):                 # its data and inline functions still come from the game's file
            new[path] = new[path].rstrip('\n') + '\n\nINCLUDE_DATA\n'
    files.update(new)
    return ''


def hunk(old, new):
    """(lines of old, what stands there in new): the one stretch that differs, with the line before it, so that it is there once."""
    a, b = old.splitlines(True), new.splitlines(True)
    i = 0
    while i < min(len(a), len(b)) and a[i] == b[i]:
        i += 1
    j = 0
    while j < min(len(a), len(b)) - i and a[-1 - j] == b[-1 - j]:
        j += 1
    end = len(a) - j
    while True:
        x = ''.join(a[i:end])
        if x and old.count(x) == 1 or i == 0 and end == len(a):
            return x, ''.join(b[i:len(b) - (len(a) - end)])
        i, end = max(0, i - 1), end + (i == 0)


def halve(items, good):
    """good(list) -> does the whole build hold with these? -> (the items that hold together, [the bad ones])"""
    kept, bad = [], []

    def settle(part):
        if good(kept + part):
            kept.extend(part)
        elif len(part) == 1:
            bad.extend(part)
        else:
            k = len(part) // 2
            settle(part[:k])
            settle(part[k:])
    if items:
        settle(list(items))
    return kept, bad


def family(name):
    """cOm49 and cOmbb, cEm3f and cEm63: classes with the same name and a number of two places."""
    m = re.fullmatch(r'(\w*?[A-Za-z_])[0-9a-f]{2}', name)
    return m.group(1) if m else name


def related(a, b, bases):
    """Do two classes belong together? bases(c): the class and all above it that are declared."""
    return a == b or bool(a and b) and (family(a) == family(b) or bool(set(bases(a)) & set(bases(b))))


def plain(text):
    """Without comments, but for those that have to stay: what they say was said about another function."""
    def one(m):
        return m.group() if m.group()[0] == '"' or KEEP.search(m.group()) else ''
    return re.sub(r'\n[ \t]*\n(?=[ \t]*\n)', '\n', re.sub(r'(?m)^[ \t]+$', '', COMMENT.sub(one, text)))


def parameter(p):
    """The name of a parameter in its declaration, or ''."""
    p = re.sub(r'=.*|\[[^\]]*\]|\b(const|unsigned|signed|struct|class|enum|volatile)\b', ' ', p).strip()
    m = re.search(r'[\s*&](\w+)$', p)
    return m.group(1) if m and m.group(1) not in ('int', 'char', 'short', 'long', 'float', 'double', 'bool') else ''


def own_parameters(text, mine, declared):
    """The text with the parameter names of the function's own declaration -> text, or None when that does not name one.
    mine, declared: the parameters in the text and in the header. What the pattern calls them says nothing about another function."""
    to = {}
    for i, p in enumerate(mine):
        old, new = parameter(p), parameter(declared[i]) if i < len(declared) else ''
        if old and not new:
            return None
        if old != new:
            to[old] = new
    words = set(re.findall(r'\w+', text))
    if any(n in words and n not in to for n in to.values()):
        return None
    return re.sub(r'"(?:\\.|[^"\\\n])*"|(?<![\w.])(?<!->)\w+', lambda m: to.get(m.group(), m.group()), text) if to else text


def constants(text):
    """The enumerators, macros and classes of a header."""
    t = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', text or '', flags=re.S)
    out = set(re.findall(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[^\n]', t, re.M)) | set(re.findall(r'\b(?:class|struct|enum|union)\s+(\w+)', t))
    for m in re.finditer(r'\benum\b[^{;()]*\{([^}]*)\}', t):
        out |= set(re.findall(r'(?:^|,)\s*([A-Za-z_]\w*)', m.group(1)))
    return out


class Work:
    """The part in the container. tools/sisters.py writes, tools/progress.py compares."""

    def __init__(self, taken, minutes):
        sys.path.insert(0, os.path.join(ROOT, 'tools'))
        import card
        import cc
        import cppscan
        import given
        import image
        import newunit
        import progress
        import similar
        import sisters
        import store
        self.card, self.cc, self.cppscan, self.given, self.image = card, cc, cppscan, given, image
        self.newunit, self.progress, self.similar, self.S, self.store = newunit, progress, similar, sisters, store
        self.taken, self.end, self.log = taken, time.monotonic() + 60 * minutes, []
        self.tried_file = os.path.join(ROOT, 'build', 'propagate.json')
        self.tried, self.now = {}, {}
        with contextlib.suppress(OSError, ValueError), open(self.tried_file, encoding='utf-8') as f:
            self.tried = json.load(f)
        sisters.SCRATCH = os.path.join(ROOT, 'build', 'variants')
        os.makedirs(sisters.SCRATCH, exist_ok=True)
        store.SHARE = False                                 # tries: they leave nothing for the others
        self.files, self.items, self.rest, self.info = Files(), [], False, {}
        self.start = Files()                                # the files as they were before the first change
        self.names = store.digest(*[given.digest(i) for i in sorted(given.every())])

    # -------------------------------------------------------------- what there is
    def look(self):
        """rows: the table of all functions; good: the places that are finished; have: {first copy: one of them}"""
        self.rows = self.card.table()
        with open(self.progress.MEMO, encoding='utf-8') as f:
            self.good = {r for res, _ in json.load(f).values() for r, ok, _ in res if ok and r in self.rows}
        self.have = {}
        for r in sorted(self.good):
            self.have.setdefault(self.first(r), r)

    def first(self, ref):
        return self.rows[ref]['dup_of'] or ref

    def source(self, row):
        """The source file of a function: the one that is there, or that would be."""
        stem = 'src/' + ('' if row['image'] == 'main' else 'modules/') + row['unit']
        return next((stem + e for e in ('.cpp', '.c') if self.files[stem + e] is not None), stem + '.cpp') if row['unit'] else None

    def open_lines(self, path):
        """The functions of a file that are still assembly."""
        t = self.files[path]
        if t is not None:
            return set(re.findall(r'^[ \t]*INCLUDE_ASM\(([^)\s]+)\)', t, re.M))
        unit = os.path.splitext(path)[0].split('/', 1)[1]
        if unit not in self.info:
            self.info[unit] = self.newunit.info(unit)
        x = self.info[unit]
        return {x.get('names', {}).get(f[0], f[0]) for f in x['functions']} if x else set()

    def bases(self, cls):
        return [c for c, _ in self.S.class_items(cls)]

    def cls(self, name):
        return '::'.join(self.S.words_of(name)[:-1])

    def hold(self, ref, why, key=''):
        self.now[ref] = {'key': key, 'why': why}

    def targets(self):
        """{finished function: [its copies that are to be written]}, each with the pattern that is nearest."""
        d = self.similar.index()
        fs, near = d['fs'], collections.defaultdict(dict)
        for i, l in enumerate(d['near']):
            for r, j in l:
                for a, b in ((i, j), (j, i)):
                    if r >= LEAST and fs[b][0] in self.have:
                        near[fs[a][0]][fs[b][0]] = r
        out, seen, count = collections.defaultdict(list), set(), collections.Counter()
        self.S.FILES[:] = self.cppscan.headers()
        for ref, row in self.rows.items():
            one = self.first(ref)
            like = dict(near.get(one, {}))
            if one in self.have:
                like[one] = 1.01
            if ref in self.good or row['kind'] != 'game' or not like:
                continue
            b = self.S.named(self.image.find(ref))
            path = self.source(row)
            if not path or (path, b.name) in seen or b.name.startswith('__tf') or b.name not in self.open_lines(path):
                continue                                    # an inline function, a type function, or C++ already
            seen.add((path, b.name))
            count['open'] += 1
            cls = self.cls(b.name)
            if self.S.made_up(b.name):
                self.hold(ref, 'no name yet')
            elif cls and not self.S.class_items(cls):
                self.hold(ref, 'the class %s is not declared yet' % cls)
            elif path in self.taken:
                self.hold(ref, 'a working copy has changed %s' % path)
            else:
                def order(p, b=b, cls=cls, like=like):
                    n = self.S.named(self.image.find(self.have[p])).name
                    return like[p] + .02 * (self.S.words_of(n)[-1] == self.S.words_of(b.name)[-1]) + .01 * (self.cls(n) == cls), p
                for p in sorted(like, key=order, reverse=True)[:3]:
                    if not self.known(ref, b, p):
                        out[self.have[p]].append(ref)
                        break
        self.count = count
        return out

    def key(self, b, pattern):
        """Hash of what decides whether a copy can be written: the text of the pattern, the names, the headers of both classes."""
        try:
            _, name, text = self.pattern(pattern)
        except LookupError:
            return None
        heads = [self.files[h] or '' for h in (self.S.header_of(self.cls(n)) for n in (name, b.name) if self.cls(n)) if h]
        return self.store.digest(text, b.name, self.names, *heads)

    def known(self, ref, b, first):
        """Was this one tried with the same text, names and headers? Then its reason stays."""
        k = self.key(b, self.have[first])
        old = self.tried.get(ref + ' ' + first)
        if k is None:
            return True
        if old and old['key'] == k:
            self.now[ref + ' ' + first] = old
            return True
        return False

    def pattern(self, ref, _memo={}):
        if ref not in _memo:
            try:
                x = self.S.source_of(self.S.named(self.image.find(ref)), self.first(ref), None)
                _memo[ref] = x if x[0] and x[0].startswith('src/') else None
            except LookupError:
                _memo[ref] = None                           # an inline function, or one that the compiler wrote
        if not _memo[ref]:
            raise LookupError(ref)
        return _memo[ref]

    # -------------------------------------------------------------- one copy
    def foreign(self, name, b, text, more):
        """Why this text may not stand for b, though its code is the same; or ''."""
        a, c = self.cls(name), self.cls(b.name)
        if related(a, c, self.bases):
            return ''
        if more and self.S.words_of(name)[-1] != self.S.words_of(b.name)[-1]:
            return 'it would need a member that only %s has, an unrelated class' % a
        head = self.S.header_of(a) if a else None
        words = constants(self.files[head]) - {c} if head else set()
        own = self.S.header_of(c) if c else None
        words -= constants(self.files[own]) if own and own != head else set()
        words -= set(re.findall(r'\w+', b.demangled))
        bad = sorted(words & set(re.findall(r'\w+', plain(text))))
        return 'its text would use %s of %s, an unrelated class' % (', '.join(bad[:4]), a) if bad else ''

    def compared(self, path, ref):
        """'' when the whole file is what the game has, in all its images, this function among it; else the reason."""
        import importlib
        T = importlib.import_module('try')
        T._AT.clear()
        image = ref.split(':')[0]
        names = next((u.get('functions', {}) for u in self.cppscan.manifest() if u['src'] == path), {})
        for i in [image] + [x for x in T.module_file(path) if x != image]:
            c = self.cc.compile(os.path.join(ROOT, path), image=i)
            out, lost, _ = self.progress.comparison((path, i, names, c.key, c.obj))
            wrong = [t for _, ok, t in out if not ok] + lost
            if wrong:
                return '%s: %s' % (i, wrong[0][:200])
            if i == image and ref not in [r for r, ok, _ in out if ok]:
                return '%s: not compared' % ref
        return ''

    def trial(self, ops, ref, path):
        """-> (steps with the type functions that go, '' or why not); the files are as before afterwards."""
        ops = list(ops)
        for _ in range(4):
            files = Files(self.files)
            why = perform(ops, files)
            if why:
                return ops, why
            touched = {p: files[p] for p in {o[1] for o in ops}}
            before = {p: read(p) for p in touched}
            write(touched)
            self.cppscan._files.clear()
            try:
                why = self.compared(path, ref)
            except self.cc.CompileError as e:
                why = 'error: ' + str(e)
            finally:
                write(before)
                self.cppscan._files.clear()
            twice = {n for n in re.findall(r'__tf\w+', why) if n in self.open_lines(path)} - {o[2] for o in ops if o[0] == 'gone'}
            if not twice or 'defin' not in why:
                return ops, why
            ops += [('gone', path, n) for n in sorted(twice)]
        return ops, why

    def install(self, ref, pattern, got):
        """Put a text that matches into its own file -> '' or why not."""
        src, name, _ = self.pattern(pattern)
        b, row, more = self.S.named(self.image.find(ref)), self.rows[ref], got[5] if len(got) > 5 else {}
        text, path, c = got[3], self.source(row), self.cls(self.S.named(self.image.find(ref)).name)
        why = self.foreign(name, b, text, more)
        if why:
            return why
        for h in more:
            if h in self.taken or OUTSIDE.match(h):
                return '%s would get a member, and %s' % (h, 'a working copy has changed it' if h in self.taken else 'this tool leaves it alone')
        if self.S.words_of(name) != self.S.words_of(b.name):
            text = self.named_parameters(b, c, plain(text))
            if text is None:
                return 'the header does not say how its parameters are called'
        ops = []
        if self.files[path] is None:
            ops.append(('new', path, self.newunit.first_text(os.path.splitext(path)[0].split('/', 1)[1], self.info[os.path.splitext(path)[0].split('/', 1)[1]])))
        for h, t in more.items():
            ops.append(('swap', h, *hunk(self.files[h], t)))
        ops.append(('code', path, b.name, text))
        # the headers that it needs: none, its class, then those of the pattern's file that declare a word of the text
        own = [re.sub(r'^include/', '', h) for h in [self.S.header_of(c) if c else None] if h]
        words = set(re.findall(r'\w+', text))
        others = [h for h in re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', self.files[src] or '', re.M)
                  if h != 'include_asm.h' and h not in own and words & self.declared(h)]
        for extra in ([], own, own + others):
            tries, why = self.trial(ops + [('include', path, h) for h in extra], ref, path)
            if not why:
                break
        else:
            m = re.search(r"`(\w+)' undeclared|undeclared[^`]*`(\w+)", why)
            return 'it needs a declaration of %s' % (m.group(1) or m.group(2)) if m else ' '.join(why.split())[:200]
        for h in extra if len(extra) > 1 else ():
            less = [o for o in tries if o != ('include', path, h)]
            if not self.trial(less, ref, path)[1]:
                tries = less
        for o in tries:
            self.start[o[1]]                                # read it before it is written
        perform(tries, self.files)
        write({o[1]: self.files[o[1]] for o in tries})
        self.cppscan._files.clear()
        self.items.append({'ref': ref, 'name': b.demangled if b.named else self.nice(b.name), 'like': self.nice(name).split('(')[0], 'size': b.size,
                           'unit': row['unit'], 'ops': tries, 'first': self.first(pattern)})
        return ''

    def named_parameters(self, b, cls, text):
        k = text.index('(')
        mine = self.cppscan.split_params(text[k + 1:self.cppscan.closing(text, k, '(', ')')])
        base = self.S.words_of(b.name)[-1]
        found = [x for h in self.cppscan.headers() if base in (self.files[h] or '') for x in self.cppscan.items(h)
                 if x.name == base and x.params is not None and x.scope.split('::')[-1] == cls.split('::')[-1] and len(x.params) == len(mine)]
        return own_parameters(text, mine, found[0].params if len(found) == 1 else [])

    def nice(self, name):
        import demangle
        return demangle.demangle(name) or name

    def declared(self, header):
        """The names that a header declares outside of classes, and its classes and constants."""
        p = next((p for p in ('include/' + header, 'src/' + header) if self.files[p] is not None), None)
        return constants(self.files[p]) | {x.name for x in self.cppscan.items(p) if not x.scope} if p else set()

    # -------------------------------------------------------------- all of them
    def write_all(self):
        todo = self.targets()
        self.log.append('%d functions that are still assembly are like a finished one; %d of them can be tried now' % (
            self.count['open'], sum(map(len, todo.values()))))
        for p, refs in sorted(todo.items(), key=lambda x: -sum(int(self.rows[r]['size'], 0) for r in x[1])):
            left = list(refs)
            while left:                                     # a new member changes a header: then the others are written again
                if time.monotonic() > self.end:
                    self.rest = True
                    break
                left = self.write_some(p, left)

    def write_some(self, p, refs):
        src, name, text = self.pattern(p)
        f = self.S.named(self.image.find(p))
        keys = {r: self.key(self.S.named(self.image.find(r)), p) for r in refs}

        def told(r, why):
            self.hold(r + ' ' + self.first(p), why, keys[r])
        try:
            got = self.S.nearly(f, src, name, text, refs, 4)
        except LookupError as e:
            for r in refs:
                told(r, str(e)[:300])
            return []
        again, changed = [], False
        for r in refs:
            g = got.get(r)
            if not g:
                told(r, 'no text')
            elif g[1]:
                if len(g) > 5 and changed:
                    again.append(r)
                    continue
                n, why = len(self.items), self.install(r, p, g)
                changed |= len(g) > 5 and len(self.items) > n
                if why:
                    told(r, why)
            else:
                told(r, g[4][5:].strip() if g[4].startswith('held') else 'another code (%.1f%%)' % g[0] if g[0] >= 0 else 'does not compile: ' + ' '.join(g[4].split())[:160])
        return again

    def check(self):
        """The whole check of this working copy -> (does it hold?, its last lines)"""
        for _ in range(2):
            r = subprocess.run([sys.executable, 'tools/tree.py', 'bash', 'tools/verify.sh', '--inside'], cwd=ROOT, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                               stderr=subprocess.STDOUT, text=True, errors='replace', env={k: v for k, v in os.environ.items() if k != 'HEAVY_HELD'})
            lines = r.stdout.strip().split('\n')
            if r.returncode == 0 and lines[-1].startswith('VERIFY PASS - '):
                return True, lines
            if lines[-1].startswith('VERIFY FAIL - '):
                return False, lines
        raise RuntimeError('the check did not come to its end (exit %d): %s' % (r.returncode, ' / '.join(lines[-3:])[:400]))

    def prove(self):
        """Take out what the whole check refuses."""
        base = self.base

        def good(items):
            files = Files(base)
            for x in items:
                why = perform(x['ops'], files)
                if why:                                     # it stood on something that is out
                    self.reason[x['ref']] = why
                    return False
            write({p: files[p] for p in base})
            self.last = [x['ref'] for x in items]
            ok, lines = self.check() if items else (True, [])
            if not ok and items:
                self.reason[items[-1]['ref']] = ' / '.join(lines[-6:])[:600]
            return ok
        self.reason, self.last = {}, None
        kept, bad = halve(self.items, good)
        if self.last != [x['ref'] for x in kept] and not good(kept):
            raise RuntimeError('what held before does not hold any more')
        for x in bad:
            why = 'the whole check refuses it: ' + self.reason.get(x['ref'], '')
            self.hold(x['ref'] + ' ' + x['first'], why, self.keys[x['ref']])
            self.log.append('REFUSED %s %s: %s' % (x['ref'], x['name'], why))
        self.items = kept

    def run(self):
        ok, lines = self.check()
        if not ok:
            return {'error': 'main itself does not hold here: ' + ' / '.join(lines[-6:])[:600]}
        self.look()
        self.write_all()
        paths = {o[1] for x in self.items for o in x['ops']}
        self.keys = {x['ref']: self.key_of(x) for x in self.items}
        self.base = {p: self.start[p] for p in paths}
        self.prove()
        files = Files()
        changed = sorted(p for p in paths if files[p] != self.base[p])
        for x in self.items:
            self.log.append('MATCH %-14s %s, %d bytes, like %s' % (x['ref'], x['name'], x['size'], x['like']))
        why = collections.Counter(re.sub(r'\b(?=[\w:]*[A-Z_0-9])[\w:]{3,}\b|\d+\.\d%', '...', x['why'])[:90] for x in self.now.values())
        self.log += ['held: %d x %s' % (n, w) for w, n in why.most_common(8)]
        with open(self.tried_file + '.new', 'w', encoding='utf-8') as f:
            json.dump(self.now, f, indent=0, sort_keys=True)
        os.replace(self.tried_file + '.new', self.tried_file)
        return {'done': [{k: v for k, v in x.items() if k != 'ops'} for x in self.items], 'files': changed, 'rest': self.rest}

    def key_of(self, x):
        return self.key(self.S.named(self.image.find(x['ref'])), self.have[x['first']])


def inside(minutes):
    import fcntl
    got = json.load(sys.stdin)
    f = open(os.path.join(ROOT, 'build', 'propagate.lock'), 'a')         # the caller may be gone while its part here still runs
    out, w = {}, None
    try:
        fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        w = Work(got['busy'], minutes)
        out = w.run()
    except BlockingIOError:
        out = {'error': 'the part in the container of an earlier run is still on'}
    except Exception:                                       # noqa: BLE001  told to the caller, which writes the log
        out = {'error': 'an error of this tool:\n' + traceback.format_exc()[-1500:]}
    print('\nRESULT_JSON ' + json.dumps({'done': [], 'files': [], 'rest': False, **out, 'log': w.log if w else []}))
    return 0


if __name__ == '__main__':
    if sys.argv[1:2] == ['--inside']:
        sys.exit(inside(float(sys.argv[2])))
    sys.exit(host(sys.argv[1:]))
