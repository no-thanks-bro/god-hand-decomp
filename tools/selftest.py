#!/usr/bin/env python3
"""Checks the tools that decide what counts, and those around them: cc.py, try.py, wall.py, variants.py, sisters.py, nearest.py, bakeoff.py,
progress.py, check_rules.py, deadstrip.py, tree.py, store.py, split.py, permute.py, joinlines.py, land.sh. About ten real functions are turned back into assembly
source, go through the `selftest` profile and must match; then each is broken on purpose and the class must be right.

    tools/dk.sh python3 tools/selftest.py [-v] [--group NAME]       ends with SELFTEST OK (about 40 s)

The groups of GROUPS do not depend on each other: each one is a process with a folder of its own, and all run at the same time. The scripts
tools/test_*.py are groups too. The last lines name every check that failed, with its group. tools/land.sh runs this on what it lands
when that changes tools/ or config/compiler.json.
Everything it writes is under build/selftest/ (never tracked: it holds game code).
"""
import csv
import hashlib
import importlib
import json
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GROUP = sys.argv[sys.argv.index("--group") + 1] if "--group" in sys.argv[:-1] else ""
REL = "build/selftest/" + (GROUP or "all")
WORK = os.path.join(ROOT, REL)
os.environ["TRY_LOG"] = os.path.join(WORK, "attempts.jsonl")
os.environ["CC_CACHE"] = os.path.join(WORK, "cache")
os.environ["CC_CONFIG"] = os.path.join(WORK, "compiler.json")
os.environ["RESULT_STORE"] = os.path.join(WORK, "store")
sys.path.insert(0, os.path.join(ROOT, "tools"))
VERBOSE = "-v" in sys.argv
COUNT = [0, 0]
MODULE, SISTER = "Event", "McPort"        # two modules with functions in common
REAL = {}         # config/compiler.json as it is


def check(what, ok, info=""):
    COUNT[not ok] += 1
    if VERBOSE or not ok:
        print("%s %s%s" % ("ok  " if ok else "FAIL", what, "" if ok and not VERBOSE else "  " + str(info)[:400]))
    return ok


def disassemble(img, f, syms):
    """Assembly source of one original function (objdump's text with labels and symbols)."""
    p = os.path.join(WORK, "f.bin")
    with open(p, "wb") as fh:
        fh.write(img.read(f.addr, f.size))
    txt = subprocess.run(["mips-linux-gnu-objdump", "-D", "-z", "-b", "binary", "-m", "mips:5900", "-EL", "-M",
                          "no-aliases,gpr-names=numeric,fpr-names=numeric", p], capture_output=True, text=True).stdout
    txt = re.sub(r"\bc[01]_\w+$", lambda m: {"c1_fcsr": "$31", "c0_taglo": "$28", "c0_wired": "$6"}.get(m[0], m[0]), txt, flags=re.M)
    ins = {int(m[1], 16): (m[2], m[3]) for m in re.finditer(r"^\s*([0-9a-f]+):\t[0-9a-f]{8} \t(\S+)\t?([^\n]*)$", txt, re.M)}
    labels, out = set(), []
    for off, (op, arg) in sorted(ins.items()):
        arg = arg.split(" <")[0].strip()
        r = img.reloc_at.get(f.addr + off)
        m = re.search(r"0x([0-9a-f]+)$", arg)
        if r and r[0] in (0, 1, 2):
            t = syms(r, f.addr + off)
            if r[0] == 2:
                arg = t
            elif r[0] == 1:
                arg = re.sub(r"[^,]+$", "%%hi(%s)" % t, arg)
            else:
                arg = re.sub(r"[^,(]+(\(\$\d+\))?$", lambda q: "%%lo(%s)%s" % (t, q[1] or ""), arg)
        elif m and re.match(r"b(?!reak)", op):
            to = int(m[1], 16)
            labels.add(to)
            arg = arg[:m.start()] + ".L%s_%X" % (f.name, to)
        elif m and op in ("j", "jal"):
            arg = arg[:m.start()] + "0x%x" % ((int(m[1], 16)))
        out.append((off, op, arg))
    s = ["/* %s */" % f.name, ".globl %s" % f.name, ".type %s, @function" % f.name, "%s:" % f.name]
    for off, op, arg in out:
        if off in labels:
            s.append(".L%s_%X:" % (f.name, off))
        s.append("    %s %s" % (op, arg))
    return s + [".size %s, . - %s" % (f.name, f.name)]


FAKE = r"""#!/usr/bin/env python3
import re, sys
*flags, src, dst = sys.argv[1:]
t = open(src, encoding="latin-1").read()
assert "-O2" in flags and not any(f.startswith("-D") for f in flags)
out = [".set noreorder", ".set noat", ".set nomacro", ".text"] + ["nop"] * ("-O1" in flags)
for fn, body in re.findall(r'__fn\("(\w+)"\);(.*?)(?:\n}| })', t, re.S):
    out += [".globl " + fn, ".type %s, @function" % fn, fn + ":"]
    out += re.findall(r'__op\("([^"]*)"\);', body) + [".size %s, . - %s" % (fn, fn)]
open(dst, "w").write("\n".join(out) + "\n")
"""
HEAD = [".set noreorder", ".set noat", ".set nomacro", ".text"]


def write(name, lines):
    p = os.path.join(WORK, name)
    with open(p, "w", encoding="latin-1") as f:
        f.write("\n".join(lines) + "\n")
    return p


def functions():
    """The real functions, for the groups that need them."""
    import cc
    import image
    import objcmp
    import wall
    code = Functions(image, objcmp, wall)
    code.prepare(importlib.import_module("try"), cc)
    return code


def set_up():
    """The folder of this group, with its settings and a stand-in compiler."""
    shutil.rmtree(WORK, ignore_errors=True)
    os.makedirs(WORK)
    with open(os.path.join(ROOT, "config", "compiler.json")) as f:
        cfg = json.load(f)
    REAL.update(json.loads(json.dumps(cfg)))
    cfg["units"] = {REL + "/pair.s": {"images": {MODULE: "-DEM=10", SISTER: "-DEM=11"}}}
    # a stand-in compiler with three steps, so that C++ sources, units and a compiler directory are tested
    os.makedirs(os.path.join(WORK, "fakecc"))
    with open(os.path.join(WORK, "fakecc", "cc1plus"), "w") as f:
        f.write(FAKE)
    os.chmod(f.name, 0o755)
    asm = cfg["profiles"]["selftest"]
    cfg["profiles"]["fake"] = {"path": os.path.join(WORK, "fakecc"), "cppflags": "-undef -nostdinc", "cflags": "-O2",
        "asflags": asm["asflags"], "steps": [
            {"name": "cpp", "run": "host", "ext": ".ii", "cmd": ["cpp", "-x", "c", "-std=gnu99", "{cppflags}", "{in}", "-o", "{out}"]},
            {"name": "cc1plus", "run": "native", "ext": ".s", "cmd": ["{dir}/cc1plus", "{cflags}", "{in}", "{out}"]}, asm["steps"][1]]}
    cfg["default"] = "fake"
    cfg["units"][REL + "/unit.cpp"] = {"add": "-DUNIT -fslow"}
    with open(os.environ["CC_CONFIG"], "w") as f:
        json.dump(cfg, f)


GROUPS = {
    "functions": lambda: functions().run(),
    "attempts": lambda: functions().log_and_cli(),
    "c++": lambda: [f() for c in [functions()] for f in (c.variants, c.cplusplus)],
    "names": lambda: functions().names_and_sisters(),
    "keys": lambda: keys(),
    "store": lambda: sharing(),
    "land": lambda: landing(),
    "permute": lambda: permuting(),
    "build": lambda: [build()] + [f() for c in [functions()] for f in (c.deadstrip, c.second_tables, c.module_stubs)],      # they write into asm/ and build/ too
    "tables": lambda: [f() for f in (copy_of_the_source, given_names, compiler_copy, assembler_threads, saving, splitting, join_lines, taken_out)],
    "parked": lambda: parked(),
}
MEMORY = 1500                             # megabytes: all groups together


def scripts():
    return sorted(n[:-3] for n in os.listdir(os.path.join(ROOT, "tools")) if re.fullmatch(r"test_\w+\.py", n))


def group(name):
    """One group, or one script tools/test_*.py -> (name, number of checks, [what failed], output, seconds, did it come to its end)"""
    import heavy
    t0 = time.time()
    env = dict(os.environ)
    if name in GROUPS:
        cmd = [sys.executable, os.path.join(ROOT, "tools", "selftest.py"), "--group", name] + ["-v"] * VERBOSE
    else:                                 # with the real compiler
        cmd = [sys.executable, os.path.join(ROOT, "tools", name + ".py")]
        env = {k: v for k, v in env.items() if not k.startswith("CC_") and k not in ("TRY_LOG", "RESULT_STORE") + ("HEAVY_HELD",) * (name == "test_heavy")}      # that one shares out places of its own
    p = subprocess.run(cmd, cwd=ROOT, env=env, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", preexec_fn=heavy.child)
    if name not in GROUPS:
        return name, 1, [] if p.returncode == 0 else [name + ".py"], p.stdout if p.returncode or VERBOSE else "", time.time() - t0, p.returncode >= 0
    end = re.search(r"^(\d+) checks, (\d+) failed\n\Z", p.stdout, re.M)
    bad = re.findall(r"^FAIL (.*?)(?:  |$)", p.stdout, re.M)
    if not end or bool(bad) != bool(int(end[2])) or bool(p.returncode) != bool(bad):
        bad.append("the group broke off (exit %d): %s" % (p.returncode, (p.stdout.strip().split("\n") or [""])[-1][:200]))
    return name, int(end[1]) if end else 0, bad, p.stdout[:end.start()] if end else p.stdout, time.time() - t0, p.returncode >= 0


def everything():
    import concurrent.futures as cf
    import heavy
    t0 = time.time()
    with heavy.places(MEMORY, "selftest.py"):
        t1 = time.time()
        names = list(GROUPS) + scripts()
        with cf.ThreadPoolExecutor(len(names)) as ex:
            got = list(ex.map(group, names))
    for name, _, bad, out, _, _ in got:
        if out.strip():
            print("--- %s\n%s" % (name, out.strip()[-6000:]))
    print("seconds: " + ", ".join("%s %.0f" % (n, s) for n, _, _, _, s, _ in sorted(got, key=lambda g: -g[4])) + ", waited for memory %.0f" % (t1 - t0))
    failed = [(n, b) for n, _, bad, _, _, _ in got for b in bad]
    print("%d checks, %d failed, %.1f s" % (sum(g[1] for g in got), len(failed), time.time() - t0))
    for n, b in failed[:12]:
        print("FAILED in %s: %s" % (n, b[:300]))
    if not all(g[5] for g in got):
        print("SELFTEST BROKE OFF: a process was killed")
        return 2
    print("SELFTEST FAILED" if failed else "SELFTEST OK")
    return 1 if failed else 0


def main():
    if not GROUP:
        return everything()
    if GROUP not in GROUPS:
        sys.exit("selftest.py: the groups are: " + " ".join(GROUPS))
    set_up()
    GROUPS[GROUP]()
    print("%d checks, %d failed" % (sum(COUNT), COUNT[1]))
    return 1 if COUNT[1] else 0


def landing():
    """tools/land.sh in a repository of its own: what begins with '-' is no message, and nothing is landed."""
    repo = os.path.join(WORK, "landing")
    os.makedirs(os.path.join(repo, "tools"))
    shutil.copy(os.path.join(ROOT, "tools", "land.sh"), os.path.join(repo, "tools"))
    env = dict(os.environ, GIT_AUTHOR_NAME="t", GIT_AUTHOR_EMAIL="t@localhost", GIT_COMMITTER_NAME="t", GIT_COMMITTER_EMAIL="t@localhost",
               GIT_CONFIG_GLOBAL="/dev/null", GIT_CONFIG_SYSTEM="/dev/null")

    def sh(*cmd, cwd=repo):
        p = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        return p.returncode, p.stdout + p.stderr
    for cmd in (("init", "-q", "-b", "main"), ("add", "-A"), ("commit", "-q", "-m", "one"), ("worktree", "add", "-q", "-b", "lane/1", "lane")):
        sh("git", *cmd)
    lane = os.path.join(repo, "lane")
    put(lane, "new.txt", "work\n")
    before = sh("git", "log", "--all", "--format=%H")
    for args in (["--help"], ["-h"], ["--mian", "text"], ["- text"]):
        rc, out = sh("bash", "tools/land.sh", *args, cwd=lane)
        check("land.sh %s: the description, nothing landed" % args[0], rc == 1 and "snapshot taken: " not in out and "Land this lane's work" in out
              and out.strip().split("\n")[-1].startswith("RESULT: NOT LANDED"), (rc, out[-300:]))
    rc, out = sh("bash", "tools/land.sh", "--main", "--help", "tools/land.sh")
    check("land.sh --main --help: nothing landed", rc == 1 and "RESULT: NOT LANDED" in out and sh("git", "log", "--all", "--format=%H") == before, out[-300:])
    rc, out = sh("bash", "tools/land.sh", "a message", cwd=lane)      # there is no container here, so it stops at the check
    check("land.sh with a message begins to land", rc == 1 and "snapshot taken" in out, (rc, out[-300:]))
    landed()


STAND_IN = """#!/usr/bin/env bash
# In place of tools/dk.sh: the check of the source is only an answer, everything else runs here.
[ "$1" = -i ] && shift
[ "$1" = --first ] && exit 0
case "$*" in
*quick.py*)
    cat > "$STAND/quick.tar"; echo "$@" | tr ' ' '\n' | grep -E '^(src|include|config)/' > "$STAND/quick.files"
    if [ -s "$STAND/quick" ]; then cat "$STAND/quick"; rm "$STAND/quick"; exit 1; fi
    echo "QUICK OK - 1 changed sources" ;;
*verify.sh*)
    n="$(ls "$STAND" | grep -c '^check')"; cat > "$STAND/check$n.tar"
    [ ! -x "$STAND/meanwhile" ] || { mv "$STAND/meanwhile" "$STAND/once"; "$STAND/once" > "$STAND/once.txt" 2>&1; }
    v="VERIFY PASS - files: 1 of 1 identical"; rc=0
    if [ -s "$STAND/answers" ]; then v="$(head -1 "$STAND/answers")"; sed -i 1d "$STAND/answers"; rc=1; fi
    if tar xOf "$STAND/check$n.tar" src/wrong.txt >/dev/null 2>&1; then echo "wrong: size 0x10, 0x20 in the game"; v="VERIFY FAIL - the build"; rc=1; fi
    if tar xOf "$STAND/check$n.tar" src/secret.txt >/dev/null 2>&1; then v="VERIFY FAIL - a rebuilt file differs"; rc=1; fi
    echo "$v"
    for a in "$@"; do last="$a"; done
    if [ "$last" = tools ]; then
        echo "=== tools/selftest.py"; echo x >> "$STAND/selftests"
        if [ -s "$STAND/tests" ]; then cat "$STAND/tests"; rm "$STAND/tests"; [ $rc != 0 ] || rc=1; else echo "SELFTEST OK"; fi
    fi
    exit $rc ;;
*) exec "$@" ;;
esac
"""


def queue(repo, stand, env, sh, main):
    """tools/land.sh when several land at the same time: they wait during the check of the first and are then checked together."""
    names = ["q%d" % i for i in range(5)]
    folder = os.path.join(repo, ".git", "land.queue")
    for n in names:
        sh("git", "worktree", "add", "-q", "-b", "lane/" + n, n, "main")

    def start(n, files):
        for f, t in files.items():
            put(os.path.join(repo, n), f, t)
        return subprocess.Popen(["bash", "tools/land.sh", "work of " + n], cwd=os.path.join(repo, n), env=env, text=True, stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, start_new_session=True)

    def together(first, others, kill=False):
        """The first is in its check until the others stand in the queue -> {name: last line}, the checks, all that was printed"""
        for n in names:
            sh("git", "reset", "-q", "--hard", "main", cwd=os.path.join(repo, n))
            sh("git", "clean", "-f", "-d", "-q", cwd=os.path.join(repo, n))
        before = len([x for x in os.listdir(stand) if x.startswith("check")])
        put(stand, "meanwhile", "#!/usr/bin/env bash\ntouch '%s/begun'; for i in $(seq 600); do [ $(ls '%s' | grep -c '^[0-9]') -ge %d ] && break; %s 0.1; done\n" % (
            stand, folder, len(others) + 1, "sleep"))
        os.chmod(os.path.join(stand, "meanwhile"), 0o755)
        p = {"q0": start("q0", first)}
        for _ in range(600):
            if os.path.exists(os.path.join(stand, "begun")):
                break
            time.sleep(0.1)
        os.remove(os.path.join(stand, "begun"))
        for n, files in others.items():                     # in this order
            k = len(os.listdir(folder))
            p[n] = start(n, files)
            for _ in range(100 if n != list(others)[-1] else 0):
                if len(os.listdir(folder)) > k:
                    break
                time.sleep(0.1)
        if kill:
            gone = p.pop("q0")
            os.killpg(gone.pid, signal.SIGKILL)
            gone.communicate()                              # it has to be gone wholly, or its number still counts as alive
        out = {n: q.communicate(timeout=300)[0] for n, q in p.items()}
        return {n: o.strip().split("\n")[-1] for n, o in out.items()}, len([x for x in os.listdir(stand) if x.startswith("check")]) - before, "\n".join(out.values())
    good = lambda x: x.startswith("RESULT: LANDED ")  # noqa: E731
    clean = lambda n: sh("git", "status", "--porcelain", cwd=os.path.join(repo, n))[1] == ""  # noqa: E731
    log = lambda k: sh("git", "log", "-%d" % k, "--format=%s", "main")[1].split("\n")[:k]  # noqa: E731
    end, n, out = together({"src/w0.txt": "0\n"}, {"q%d" % i: {"src/w%d.txt" % i: "%d\n" % i} for i in (1, 2, 3)})
    check("land.sh: three that wait are checked once and land, each as a commit of its own", all(map(good, end.values())) and n == 2 and
          sorted(log(4)) == ["work of q%d" % i for i in range(4)] and all(main("src/w%d.txt" % i) == "%d\n" % i for i in range(4)), (n, end, log(4), out[-900:]))
    check("land.sh: ... with the lines of their own commits, and their lanes are on main", all(clean(x) for x in end) and all(
        sh("git", "show", "--format=%s", "--name-only", x.split()[2])[1].split() == ["work", "of", k, "src/w%s.txt" % k[1]] for k, x in end.items()), end)
    end, n, out = together({"src/x0.txt": "0\n"}, {"q1": {"src/x1.txt": "1\n"}, "q2": {"src/wrong.txt": "2\n"}, "q3": {"src/x3.txt": "3\n"}, "q4": {"src/x4.txt": "4\n"}})
    check("land.sh: of four that wait one is wrong: only this one is refused, with its reason", [k for k in end if not good(end[k])] == ["q2"] and "the check failed" in end["q2"]
          and "wrong: size" in out and main("src/x4.txt") == "4\n", (n, end, out[-900:]))
    check("land.sh: ... the message names its file: the others are checked without it first", n == 4 and "names a file of: q2;" in out, (n, out[-900:]))
    check("land.sh: ... and its work is still in its lane", os.path.exists(os.path.join(repo, "q2", "src/wrong.txt")) and sh("git", "cat-file", "-e", "main:src/wrong.txt")[0] != 0)
    end, n, out = together({"src/v0.txt": "0\n"}, {"q1": {"src/v1.txt": "1\n"}, "q2": {"src/v2.txt": "2\n"}, "q3": {"src/secret.txt": "3\n"}, "q4": {"src/v4.txt": "4\n"}})
    check("land.sh: ... and when nothing is named, halves find it", [k for k in end if not good(end[k])] == ["q3"] and "names a file" not in out and n <= 6
          and main("src/v4.txt") == "4\n", (n, end, out[-900:]))
    end, n, out = together({"src/y0.txt": "0\n"}, {"q1": {"src/w1.txt": "one\n"}, "q2": {"src/w1.txt": "two\n"}, "q3": {"tools/y.py": "3\n"}})
    refused = [k for k in end if not good(end[k])]
    check("land.sh: two that wait change the same file: one lands, the other has the conflict", len(refused) == 1 and refused[0] in ("q1", "q2") and
          "conflict with main in: src/w1.txt" in end[refused[0]] and n == 3, (n, end, out[-900:]))
    k = (tree_read(os.path.join(stand, "selftests")) or b"").count(b"x")
    check("land.sh: only what changes the tools waits for their tests", k == 1, k)
    os.remove(os.path.join(stand, "selftests"))
    end, n, out = together({"src/z0.txt": "0\n"}, {"q1": {"src/z1.txt": "1\n"}, "q2": {"src/z2.txt": "2\n"}}, kill=True)
    check("land.sh: the one that has the lock is killed: the others go on without it", len(end) == 2 and all(map(good, end.values())) and main("src/z2.txt") == "2\n"
          and sh("git", "cat-file", "-e", "main:src/z0.txt")[0] != 0, (n, end, out[-900:]))
    check("land.sh: nothing is left in the queue", not os.listdir(folder) and not os.path.exists(os.path.join(repo, ".git", "land.lock")), os.listdir(folder))
    for x in names:
        sh("git", "worktree", "remove", "--force", x)


def landed():
    """tools/land.sh from the snapshot to main, with two lanes: joins, conflicts, what is refused before the check and what is tried twice."""
    repo, stand = os.path.join(WORK, "landed"), os.path.join(WORK, "stand")
    os.makedirs(stand)
    env = dict(os.environ, STAND=stand, GIT_AUTHOR_NAME="t", GIT_AUTHOR_EMAIL="t@localhost", GIT_COMMITTER_NAME="t", GIT_COMMITTER_EMAIL="t@localhost",
               GIT_CONFIG_GLOBAL="/dev/null", GIT_CONFIG_SYSTEM="/dev/null")

    def sh(*cmd, cwd=repo):
        p = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        return p.returncode, p.stdout + p.stderr
    for n in ["land.sh", "check_personal.sh", "push.sh"] + [n for n in os.listdir(os.path.join(ROOT, "tools")) if n.endswith(".py")]:
        put(repo, "tools/" + n, tree_read(os.path.join(ROOT, "tools", n)).decode())
    put(repo, "tools/dk.sh", STAND_IN)
    os.chmod(os.path.join(repo, "tools/dk.sh"), 0o755)
    os.chmod(os.path.join(repo, "tools/check_personal.sh"), 0o755)
    os.chmod(os.path.join(repo, "tools/push.sh"), 0o755)
    for n in ("README.md", ".gitattributes", "config/compiler.json", "config/functions.csv", "config/vector_functions.csv"):
        shutil.copy(os.path.join(ROOT, n), put(repo, n, "") and os.path.join(repo, n))
    import check_rules
    for u in sorted({os.path.splitext(os.path.basename(p))[0] for p, _ in check_rules.WHOLE.values()}):
        if os.path.exists(os.path.join(ROOT, "config", "symbols", u + ".csv")):
            put(repo, "config/symbols/%s.csv" % u, tree_read(os.path.join(ROOT, "config", "symbols", u + ".csv")).decode())
    put(repo, "config/symbols.csv", "image,addr,name\n" + "".join("main,0x%x,name%d\n" % (i, i) for i in range(16, 24)))
    put(repo, "src/u.cpp", '#include "a.h"\n\n' + "".join("/* %s */\n" % x for x in ("one", "two", "three", "four")))
    put(repo, "include/a.h", "struct A {\n    int a;\n};\n")
    for cmd in (("init", "-q", "-b", "main"), ("add", "-A"), ("commit", "-q", "-m", "one"), ("worktree", "add", "-q", "-b", "lane/1", "lane1"),
                ("worktree", "add", "-q", "-b", "lane/2", "lane2")):
        rc, out = sh("git", *cmd)
        check("land.sh: the repository of the test, git " + cmd[0], rc == 0, out)
    lanes = [os.path.join(repo, "lane%d" % i) for i in (1, 2)]

    def land(i, changes=(), **more):
        """Changes [(file, old, new)] (old None: a new file) in a lane, landed -> (LANDED?, output, number of checks)"""
        for f, old, new in changes:
            t = (tree_read(os.path.join(lanes[i], f)) or b"").decode()
            assert old is None or old in t, (f, old, t)
            put(lanes[i], f, new if old is None else t.replace(old, new))
        before = len([x for x in os.listdir(stand) if x.startswith("check")])
        env.update(more)
        rc, out = sh("bash", "tools/land.sh", "a change", cwd=lanes[i])
        for k in more:
            env.pop(k)
        last = out.strip().split("\n")[-1]
        ok = last.startswith("RESULT: LANDED ")
        return ok if ok == (rc == 0) and (ok or last.startswith("RESULT: NOT LANDED - ")) else None, out, len(os.listdir(stand)) and len(
            [x for x in os.listdir(stand) if x.startswith("check")]) - before

    def main(f):
        return sh("git", "show", "main:" + f)[1]

    def sync(i):
        rc, out = sh("bash", "tools/land.sh", "--sync", cwd=lanes[i])
        check("land.sh --sync", rc == 0 and "conflict marks" not in out, out)

    def answers(*x):
        put(stand, "answers", "".join(a + "\n" for a in x))
    ok, out, n = land(0, [("src/new.txt", None, "new\n")])
    check("land.sh: a landing", ok is True and n == 1 and main("src/new.txt") == "new\n", out[-600:])
    # the check of the changed files alone, in the lane
    put(stand, "quick", "src/new.txt: function 2 of the file is a in the game, b in the source\nQUICK FAIL - src/new.txt (above)\n")
    ok, out, n = land(0, [("src/new.txt", "new", "bad")])
    check("land.sh: a changed file that is wrong is refused before the queue", ok is False and n == 0 and "function 2 of the file" in out and
          "the check of the changed files: src/new.txt (above)" in out.strip().split("\n")[-1] and main("src/new.txt") == "new\n", out[-600:])
    put(stand, "quick", "Killed\n")
    ok, out, n = land(0, [("src/new.txt", "bad", "new"), ("src/beside.txt", None, "more\n")])
    check("land.sh: ... one that breaks off says nothing", ok is True and n == 1 and "did not come to its end" in out and
          tree_read(os.path.join(stand, "quick.files")) == b"src/beside.txt\n", out[-600:])
    # neighbouring lines: a conflict for git, none line by line
    ok, out, n = land(0, [("config/symbols.csv", "0x12,name18", "0x12,Mine"), ("src/u.cpp", "/* two */", "/* two, mine */")])
    check("land.sh: the first of two that change neighbouring lines", ok is True, out[-600:])
    ok, out, n = land(1, [("config/symbols.csv", "0x13,name19", "0x13,Theirs"), ("src/u.cpp", "/* three */", "/* three, theirs */")])
    check("land.sh: the second is joined line by line, checked and landed", ok is True and n == 1 and "joined with main line by line" in out and
          "0x12,Mine\nmain,0x13,Theirs\n" in main("config/symbols.csv") and main("config/symbols.csv").count("\n") == 9 and
          "/* two, mine */\n/* three, theirs */\n" in main("src/u.cpp"), out[-600:])
    check("land.sh: the lane has what was landed", sh("git", "status", "--porcelain", cwd=lanes[1])[1] == "" and
          sh("git", "rev-parse", "HEAD", cwd=lanes[1]) == sh("git", "rev-parse", "main"), out[-600:])
    sync(0)
    # the check decides about such a join too
    land(0, [("src/u.cpp", "/* one */", "/* one, mine */")])
    was = sh("git", "rev-parse", "main")
    answers("VERIFY FAIL - the build")
    ok, out, n = land(1, [("src/u.cpp", "/* two, mine */", "/* two, again */")])
    check("land.sh: a join line by line that does not pass the check is refused, without a second check", ok is False and n == 1 and "joined with main" in out and
          sh("git", "rev-parse", "main") == was, out[-600:])
    ok, out, n = land(1)
    check("land.sh: ... and the work is still there", ok is True and "/* one, mine */\n/* two, again */" in main("src/u.cpp"), out[-600:])
    # the same line on both sides
    sync(0)
    land(0, [("src/u.cpp", "/* four */", "/* four, mine */")])
    ok, out, n = land(1, [("src/u.cpp", "/* four */", "/* four, theirs */")])
    t = tree_read(os.path.join(lanes[1], "src/u.cpp")).decode()
    check("land.sh: the same line on both sides stays a conflict", ok is False and n == 0 and "conflict with main in: src/u.cpp" in out and "<<<<<<<" in t and
          "four, mine" in t and "four, theirs" in t, out[-600:])
    ok, out, n = land(1)
    check("land.sh: conflict marks do not land", ok is False and n == 0 and "conflict marks" in out.strip().split("\n")[-1], out[-600:])
    put(lanes[1], "src/u.cpp", re.sub(r"<<<<<<<.*?>>>>>>>[^\n]*", "/* four, both */", t, flags=re.S))
    ok, out, n = land(1)
    check("land.sh: ... and land without them", ok is True and "/* four, both */" in main("src/u.cpp"), out[-600:])
    # a type that two headers declare: each lane alone is right
    sync(0)
    land(0, [("include/b.h", None, "struct B {\n    int b;\n};\n")])
    ok, out, n = land(1, [("include/c.h", None, "struct B {\n    int c;\n};\n")])
    check("land.sh: a type that main declares in another header is refused before the check", ok is False and n == 0 and "type B is declared in include/b.h:1 too" in out
          and "the rules for the source" in out.strip().split("\n")[-1] and os.path.exists(os.path.join(lanes[1], "include/b.h")), out[-900:])
    os.remove(os.path.join(lanes[1], "include/c.h"))
    # a check that breaks off is made once more, one that says no is not
    for what, x, want, checks in (("that breaks off once", ("Killed",), True, 2), ("that breaks off twice", ("Killed", "Killed"), False, 2),
                                  ("that says no", ("VERIFY FAIL - the build",), False, 1)):
        answers(*x)
        ok, out, n = land(0, [("src/new.txt", None, what + "\n")])
        check("land.sh: a check " + what, ok is want and n == checks and (main("src/new.txt") == what + "\n") is want, (n, out[-600:]))
    # main moves on during the check, by somebody who does not ask for the lock
    sync(1)
    put(stand, "meanwhile", "#!/usr/bin/env bash\ncd '%s' && echo other > other.txt && git add other.txt && git commit -q -m other\n" % repo)
    os.chmod(os.path.join(stand, "meanwhile"), 0o755)
    ok, out, n = land(0, [("src/new.txt", None, "last\n")])
    check("land.sh: main moves on during the check: it is joined and checked again", ok is True and n == 2 and "main has moved" in out and
          main("other.txt") == "other\n" and main("src/new.txt") == "last\n", (n, out[-600:]))
    queue(repo, stand, env, sh, main)
    for i in (0, 1):
        sync(i)
    put(lanes[1], "src/other.txt", "other\n")
    land(1)
    tests = lambda: (tree_read(os.path.join(stand, "selftests")) or b"").count(b"x")  # noqa: E731
    # a change of the tools has to pass the tests of the tools, one of the source does not run them
    check("land.sh: the tests of the tools do not run for a change of the source", tests() == 0, tests())
    ok, out, n = land(0, [("tools/new.py", None, "one\n")])
    check("land.sh: a change of tools/ lands with the tests of the tools", ok is True and n == 1 and tests() == 1 and main("tools/new.py") == "one\n", (n, tests(), out[-600:]))
    was = sh("git", "rev-parse", "main")
    put(stand, "tests", "noise\n3 checks, 1 failed, 2 s\nFAILED in store: store: six at the same time\nSELFTEST FAILED\n")
    ok, out, n = land(0, [("tools/new.py", None, "two\n")])
    end = out.strip().split("\n")
    check("land.sh: a failed test of the tools refuses it, once, and the last lines name the test", ok is False and n == 1 and sh("git", "rev-parse", "main") == was
          and "store: six at the same time" in end[-1] and "FAILED in store" in "\n".join(end[-4:]), (n, out[-700:]))
    put(stand, "tests", "the source is right all the same\n")
    ok, out, n = land(0)
    check("land.sh: tests of the tools that break off are made once more", ok is True and n == 2 and main("tools/new.py") == "two\n", (n, out[-600:]))
    answers("VERIFY FAIL - the build")
    ok, out, n = land(0, [("tools/new.py", None, "three\n")])
    check("land.sh: good tests of the tools do not cover a failed check", ok is False and n == 1 and "the check failed" in out.strip().split("\n")[-1], (n, out[-600:]))
    ok, out, n = land(0, [("config/compiler.json", "{", "{ ")])
    check("land.sh: config/compiler.json is protected", ok is False and n == 0, out[-300:])
    k = tests()
    ok, out, n = land(0, ALLOW_PROTECTED="1")
    check("land.sh: a change of config/compiler.json needs the tests of the tools", ok is True and tests() == k + 1, (tests(), k, out[-600:]))
    # a file that goes, and files that only are not there
    sync(1)
    os.remove(os.path.join(lanes[1], "src/other.txt"))
    ok, out, n = land(1)
    check("land.sh: a file that the lane had and deletes", ok is True and sh("git", "cat-file", "-e", "main:src/other.txt")[0] != 0, out[-600:])
    sync(0)
    land(0, [("src/fresh.txt", None, "fresh\n")])
    sh("git", "reset", "--soft", "main", cwd=lanes[1])
    ok, out, n = land(1, [("src/mine.txt", None, "mine\n")])
    check("land.sh: a file that the lane never had is not deleted by it (git reset --soft main)", ok is False and n == 0 and "src/fresh.txt" in out and
          "undo what others landed" in out.strip().split("\n")[-1], out[-600:])
    sh("git", "reset", "-q", "--hard", "main", cwd=lanes[1])
    ok, out, n = land(1, [("src/new.txt", None, "new\n")])
    check("land.sh: an older state of a file is still refused", ok is False and n == 0 and "src/new.txt" in out and "undo what others landed" in out, out[-600:])
    # what runs after a landing
    sync(0)
    put(repo, "tools/propagate.sh", "echo \"$1 $(git rev-parse --show-toplevel)\" > \"$STAND/propagated\"\n")
    ok, out, n = land(0, [("src/more.txt", None, "more\n")])
    for _ in range(50):
        if os.path.exists(os.path.join(stand, "propagated")):
            break
        time.sleep(0.1)
    time.sleep(0.1)
    got = (tree_read(os.path.join(stand, "propagated")) or b"").decode().split()
    check("land.sh: tools/propagate.sh is started when it is there, with the commit", ok is True and got == [sh("git", "rev-parse", "main")[1].strip(), repo], (got, out[-300:]))
    os.remove(os.path.join(repo, "tools/propagate.sh"))
    ok, out, n = land(0, [("tools/land.sh", "set -u\n", "set -u \n")])
    check("land.sh: a protected file is refused", ok is False and n == 0 and "protected files changed: tools/land.sh" in out, out[-600:])


def taken_out():
    """check_headers.taken_out(): what a source file of the main program shows as removed, and nothing from one that cannot show it."""
    import check_headers as H
    import progress
    old, old_cc = progress.removed, H.cc.compile
    asked = []
    progress.removed = lambda src, obj: asked.append(src) or ({"gone__2cX"} if src == "src/cRelSys.cpp" else set())
    H.cc.compile = lambda src: type("R", (), {"obj": ""})
    try:
        got = H.taken_out([])
    finally:
        progress.removed, H.cc.compile = old, old_cc
    check("check_headers.py: the removed functions of the files of main", got == {"gone__2cX"} and "src/cRelSys.cpp" in asked and
          not any("modules/" in x for x in asked), (got, asked))
    H.taken_out.__defaults__[0].clear()
    real = H.taken_out()
    check("check_headers.py: no function that the game has counts as removed", not [n for n in real if H.places(n)], real)


def join_lines():
    """tools/joinlines.py on places that git calls a conflict."""
    import joinlines as J
    rows = "main,0x10,a\nmain,0x20,b\nmain,0x30,c\n"
    text = "one\ntwo\nthree\n"
    for what, name, base, ours, theirs, want in (
            ("neighbouring lines", "src/u.cpp", text, text.replace("one", "1"), text.replace("two", "2"), "1\n2\nthree\n"),
            ("the same line", "src/u.cpp", text, text.replace("two", "2"), text.replace("two", "zwei"), None),
            ("a line taken out next to a changed one", "src/u.cpp", text, "two\nthree\n", text.replace("two", "2"), "2\nthree\n"),
            ("a line changed and taken out", "src/u.cpp", text, "one\nthree\n", text.replace("two", "2"), None),
            ("new functions at the same place", "src/u.cpp", "", "void a()\n{\n}\n", "void b()\n{\n}\n", "void a()\n{\n}\nvoid b()\n{\n}\n"),
            ("the same new line and others", "src/u.cpp", "", "void a();\nvoid b();\n", "void b();\nvoid c();\n", None),
            ("the same #include", "src/u.cpp", "", '#include "a.h"\n#include "b.h"\n', '#include "b.h"\n#include "c.h"\n',
             '#include "a.h"\n#include "b.h"\n#include "c.h"\n'),
            ("new members of a class", "include/u.h", "", "    int m_a; /* 0x10 */\n", "    int m_b; /* 0x14 */\n", None),
            ("new members without a place", "include/u.h", "", "    unsigned char m_a[4];\n", "    cX *m_pB;\n", None),
            ("new virtual functions", "include/u.h", "", "    virtual void a();\n", "    virtual void b();\n", None),
            ("new functions in a class", "include/u.h", "", "    void a();\n", "    int b(int x);\n", "    void a();\n    int b(int x);\n"),
            ("new constants of an enum", "include/u.h", "", "    K_A,\n", "    K_B,\n", None),
            ("the same with values", "include/u.h", "", "    K_A = 1,\n", "    K_B = 2,\n", "    K_A = 1,\n    K_B = 2,\n"),
            ("a new member next to a changed one", "include/u.h", "    int m_a;\n", "    short m_a;\n", "    int m_a;\n    int m_b;\n", None),
            ("new rows", "config/symbols.csv", "", "main,0x18,x\nmain,0x40,y\n", "main,0x8,z\nmain,0x20,w\n",
             "main,0x8,z\nmain,0x18,x\nmain,0x20,w\nmain,0x40,y\n"),
            ("the same new row", "config/symbols.csv", "", "main,0x18,x\nmain,0x40,y\n", "main,0x18,x\n", "main,0x18,x\nmain,0x40,y\n"),
            ("two names for one address", "config/symbols.csv", "", "main,0x18,x\n", "main,0x18,y\n", None),
            ("one address in two images", "config/symbols.csv", "", "main,0x18,x\n", "Event,0x18,y\n", "Event,0x18,y\nmain,0x18,x\n"),
            ("a changed row and a new one for the same address", "config/symbols.csv", rows, rows.replace("0x20,b", "0x20,B"), rows.replace("0x30,c", "0x20,d\nmain,0x30,c"), None),
            ("neighbouring rows", "config/symbols.csv", rows, rows.replace("0x20,b", "0x20,B"), rows.replace("0x30,c", "0x30,C"),
             "main,0x10,a\nmain,0x20,B\nmain,0x30,C\n")):
        marked = "top\n<<<<<<< ours\n%s||||||| base\n%s=======\n%s>>>>>>> theirs\nend\n" % (ours, base, theirs)
        try:
            got = J.resolve(name, marked)
        except J.Conflict as e:
            got = None
            info = e
        else:
            info = got
        check("joinlines.py: " + what, got == (want and "top\n%send\n" % want), info)


def put(root, name, text, like=None):
    """Write a file; with like (an os.stat), it keeps that time, so that only its contents tell the change."""
    p = os.path.join(root, name)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w") as f:
        f.write(text)
    if like:
        os.utime(p, ns=(like.st_atime_ns, like.st_mtime_ns))
    return os.stat(p)


def copy_of_the_source():
    """tools/tree.py: the copy that is built follows every change of the source, seen by content alone."""
    import tree
    a, b = os.path.join(WORK, "tree_from"), os.path.join(WORK, "tree_to")
    conf = json.dumps({"default": "p", "profiles": {"p": {"path": "ours"}, "q": {"path": "other"}}, "units": {}})
    files = {"configure.py": "x = 1\n", "README.md": "x\n", "src/a.cpp": "int a;\n", "src/modules/m.cpp": "int m;\n", "include/a.h": "#define A 1\n",
             "tools/t.py": "V = 1\n", "tools/__pycache__/t.pyc": "-", "config/compiler.json": conf, "disc/G": "game",
             "tools/compilers/ours/cc1": "one", "tools/compilers/other/cc1": "two",
             "config/checksums.sha1": hashlib.sha1(b"game").hexdigest() + "  G\n"}
    st = {n: put(a, n, t) for n, t in files.items()}
    first = tree.sync(a, b)
    check("tree.py: a new copy", os.path.exists(os.path.join(b, "disc/G")) and "tools/compilers/ours/cc1" in first and "src/modules/m.cpp" in first
          and not [n for n in first if "other" in n or "pycache" in n], first)
    check("tree.py: nothing changed", tree.sync(a, b) == [])
    for what, n, text in (("a header", "include/a.h", "#define A 2\n"), ("a source", "src/a.cpp", "int b;\n"),
                          ("the compiler", "tools/compilers/ours/cc1", "ONE"),
                          ("a compiler setting", "config/compiler.json", conf.replace('"units"', '"UNITS"'))):
        before = os.stat(os.path.join(b, n)).st_mtime_ns
        put(a, n, text, st[n])
        got = tree.sync(a, b)
        check("tree.py: %s changed, same size and time" % what, got == [n] and tree.read(os.path.join(b, n)) == text.encode()
              and os.stat(os.path.join(b, n)).st_mtime_ns > before, got)
    put(b, ".ninja_log", "x")
    ahead = os.stat(os.path.join(b, "include/a.h")).st_mtime_ns + 5 * 10 ** 9
    os.utime(os.path.join(b, ".ninja_log"), ns=(ahead, ahead))
    put(a, "include/a.h", "#define A 3\n", st["include/a.h"])
    tree.sync(a, b)
    check("tree.py: later than the last build although the clock was set back", os.stat(os.path.join(b, "include/a.h")).st_mtime_ns > ahead)
    value = [sys.executable, "-c", "import sys; sys.path.insert(0, %r); import t; print(t.V)" % os.path.join(b, "tools")]
    run = [subprocess.run(value, capture_output=True, text=True).stdout.strip()]
    put(a, "tools/t.py", "V = 2\n", st["tools/t.py"])
    old = os.stat(os.path.join(b, "tools/t.py"))
    tree.sync(a, b)
    os.utime(os.path.join(b, "tools/t.py"), ns=(old.st_atime_ns, old.st_mtime_ns))
    run.append(subprocess.run(value, capture_output=True, text=True).stdout.strip())
    check("tree.py: a changed tool runs in its new form", run == ["1", "2"], run)
    for n in ("src/a.cpp", "disc/G"):
        x = tree.read(os.path.join(b, n))
        put(b, n, "oops")
        tree.sync(a, b)
        check("tree.py: a damaged copy is repaired: " + n, tree.read(os.path.join(b, n)) == x)
    os.remove(os.path.join(a, "src/modules/m.cpp"))
    check("tree.py: a removed file", tree.sync(a, b) == ["src/modules/m.cpp"] and not os.path.exists(os.path.join(b, "src/modules/m.cpp")))
    put(a, "disc/G", "lame")
    put(b, "disc/G", "lame")
    try:
        tree.sync(a, b)
        check("tree.py: a wrong file of the disc is an error", False)
    except SystemExit as e:
        check("tree.py: a wrong file of the disc is an error", "disc/G" in str(e), e)


def parked():
    """tools/retry_parked.py: what a header changes in the saved versions, and that they stay as they are."""
    import types
    import retry_parked as R
    T, root = importlib.import_module("try"), os.path.join(WORK, "parked_root")
    text = "/* 90%, the type of the member */\nvoid cA::one() {\n    use(m_a);\n}\n\nvoid cA::two() {\n}\n"
    put(root, "process/parked/u/one.cpp", text)
    put(root, "process/parked/m/m.cpp", "/* complete */\n#include <a.h>\nvoid three() { }\n")
    put(root, "process/parked/gone/x.cpp", "void x() { }\n")
    put(root, "src/u.cpp", '#include "a.h"\nINCLUDE_ASM(one__2cA);\nvoid cA::two() { old(); }\nvoid kept() { }\n')
    put(root, "src/modules/m.cpp", "")
    now = {"one__2cA": 90.0, "two__2cA": 100.0, "three__Fv": 50.0}
    seen, fail = [], []

    def compared(path, home, image):
        with open(path, encoding="utf-8") as f:
            seen.append((f.read(), home, image))
        if fail:
            raise T.cc.CompileError(fail[0])
        return {n: s for n, s in now.items() if re.search(r"\b%s\(" % n.split("__")[0], seen[-1][0])}
    files = {p: tree_read(p) for p in tree_files(root)}
    run = lambda: R.retry(root, compared, lambda src: ["r001"] if src == "src/modules/m.cpp" else [], lambda t: [n for n in now if re.search(r"\b%s\(" % n.split("__")[0], t)])  # noqa: E731
    first, again = run(), run()
    by = {r.path: r for r in first}
    u = next(s for s in seen if s[1] == "src/u.cpp")
    check("retry_parked.py: a function takes its place in the source file", "INCLUDE_ASM" not in u[0] and "old()" not in u[0] and "kept()" in u[0]
          and u[0].index("a.h") < u[0].index("use(m_a)") and u[2] == "main", u)
    check("retry_parked.py: a complete file, compared with its module", any(s[1:] == ("src/modules/m.cpp", "r001") and s[0].startswith("/* complete") for s in seen), seen)
    check("retry_parked.py: the first run and one without a change: nothing improved", len(first) == 3 and not [r for r in first + again if r.better], (first, again))
    check("retry_parked.py: a folder that is no source file is told", "no source file" in by["process/parked/gone/x.cpp"].error, first)
    now["one__2cA"] = 95.0
    got = [r for r in run() if r.better]
    check("retry_parked.py: a better score is told, with both numbers", [r.better for r in got] == [[("one__2cA", 90.0, 95.0)]], got)
    now["one__2cA"] = 80.0
    worse = run()
    now["one__2cA"] = 95.0
    check("retry_parked.py: a worse one, and back to the best: nothing improved", not [r for r in worse + run() if r.better], worse)
    fail.append("x.cpp:1: parse error")
    broken = run()
    del fail[:]
    now["one__2cA"] = 100.0
    got = [r for r in run() if r.better]
    check("retry_parked.py: a version that does not compile is told", all(r.error for r in broken) and any("parse error" in r.error for r in broken), broken)
    check("retry_parked.py: ... and does not count as its best", [r.better for r in got] == [[("one__2cA", 95.0, 100.0)]] and "MATCH" in R.line(got[0]), got)
    check("retry_parked.py: no file of the source changes", {p: tree_read(p) for p in tree_files(root) if "/build/retry_parked/" not in p} == files)
    real = R.retry(ROOT)
    check("retry_parked.py: every version that is saved here gets a result", len(real) == len(R.versions(ROOT)) and all(r.scores or r.error for r in real), real)


def permuting():
    """tools/permute.py reads C as well as C++, and comments inside a function."""
    env = {k: v for k, v in os.environ.items() if k not in ("CC_CONFIG", "CC_CACHE", "RESULT_STORE")}
    text = "int func_00328CD8(int* p, int a, int b)\n{\n%s    p[7] = a;\n    p[6] = b;%s\n    return 1;\n}\n"
    plain, noted = text % ("", ""), text % ("    /* two values,\n       one after the other */\n", " // the second")
    for what, name, body in (("a C file", "permute.c", plain), ("comments inside a function", "permute_notes.c", noted),
                             ("a C++ file", "permute.cpp", 'extern "C" {\n%s}\n' % noted)):
        put(WORK, name, body)
        p = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "permute.py"), REL + "/" + name, "-f", "func_00328CD8", "--image", "main", "--print"], cwd=ROOT, env=env,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=300)
        last = (p.stdout.strip().split("\n") or [""])[-1]
        check("permute.py: " + what, p.returncode == 0 and "100.00% in the whole file, 100.00% here, cost 0" in last, p.stdout[-400:])
    import permute
    got = permute.uncommented('a /* x\ny */ = "/* no */"; // z\nb')
    check("permute.py: comments go, literals and lines stay", got == 'a  \n = "/* no */";  \nb', repr(got))
    import random
    import cppforms
    ctx = cppforms.Context("struct cObj { int y; };\n")
    for what, body in (("a value that changes something is no link of a chain", "y = p->y += 8;"), ("chains", "y = p->y = 8;")):
        f = cppforms.Function("void f(cObj* p)\n{\n    int y;\n    %s\n    p->y = y;\n}\n" % body, ctx)
        try:
            new = {g.text() for g in (cppforms.change(f, random.Random(k), 1, ["chain"]) for k in range(40)) if g}
        except ValueError as e:
            new = e
        check("cppforms.py: " + what, new == set() if "+=" in body else new and not isinstance(new, ValueError), new)


def saving():
    """tools/image.py: save() writes when, and only when, the content is another."""
    import image
    p = os.path.join(WORK, "saved")
    t = put(WORK, "saved", "one").st_mtime_ns
    image.save(p, "one")
    check("image.save: the same content leaves the file", os.stat(p).st_mtime_ns == t)
    os.utime(p, ns=(1, 1))
    image.save(p, b"two")
    check("image.save: another content of the same length", open(p).read() == "two" and os.stat(p).st_mtime_ns > 1)


def splitting():
    """tools/split.py: its keys change with everything asm/ is made from; a section is divided at any place."""
    import image
    import split
    m, units, old = image.load("main"), split.units, split.keys()
    check("split.py: the same keys again", split.keys() == old)
    for s in (".data", ".text"):
        rows = units()
        d = next(d for u, d in rows if s in d)
        d[s] = (d[s][0] + 4, d[s][1])
        split.units = lambda: rows
        new = split.keys()
        check("split.py: another start of a unit in %s" % s, new[1] != old[1] and (new[0] != old[0]) == (s == ".text"))
    split.units = units
    for what, o, n, v in (("size of a function", m.funcs[5], "size", 4), ("address of a symbol", m.symbols[9], "addr", 4), ("name of a function", m.funcs[7], "name", "x"),
                          ("the program", m, "data", m.data[:5000] + b"?" + m.data[5001:])):
        x = getattr(o, n)
        setattr(o, n, x + v if n in ("size", "addr") else v)
        check("split.py: another " + what, split.keys()[0] != old[0])
        setattr(o, n, x)
    check("split.py: as before", split.keys() == old)
    whole = bytes(range(1, 9)) + b"abc\0\0\0\0\0" + b"xy\0\0" + bytes([9, 0, 0, 0])
    text = """.include "macro.inc"

.section .rodata, "a"

/* Generated by x */

nonmatching D_00001004
dlabel D_00001004
    /* 4 00001004 01020304 */ .word 0x04030201
    /* 8 00001008 05060708 */ .word 0x08070605
enddlabel D_00001004

.align 3
dlabel D_0000100C
    /* C 0000100C */ .asciz "abc"
    /* 61626300 */
.align 3
dlabel D_00001014
    /* 14 00001014 */ .asciz "xy"
    /* 78790000 */
.align 2
    /* 18 00001018 09000000 */ .word 0x00000009
enddlabel D_00001014
"""
    for n in range(0, len(whole) + 1, 4):                       # two units, divided at every word
        places = [(u, a, b) for u, a, b in (("u", 0x1004, 0x1004 + n), ("v", 0x1004 + n, 0x1004 + len(whole))) if a < b]
        got = b""
        for u, t in split.cut(text, places, lambda a, b: whole[a - 0x1004:b - 0x1004]).items():
            put(WORK, "cut.s", t)
            r = subprocess.run("mips-ps2-decompals-as -EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -I include %s/cut.s -o %s/cut.o && "
                               "mips-ps2-decompals-objcopy -O binary -j .rodata %s/cut.o %s/cut.bin" % ((WORK,) * 4), shell=True, cwd=ROOT, capture_output=True, text=True)
            size = dict((x, b - a) for x, a, b in places)[u]
            got += (tree_read(os.path.join(WORK, "cut.bin")) or b"")[:size].ljust(size, b"\0") if not r.returncode else r.stderr.encode()
        check("split.py: a section divided after %d bytes" % n, got == whole, (got, t))
    text = '.section .bss, "wa"\n/* Generated by x */\ndlabel a\n    /* 00001000 */ .space 0x20\n'
    got = split.cut(text, [("u", 0x1000, 0x1008), ("v", 0x1008, 0x1020)], None)
    check("split.py: a variable without contents divided", ".space 0x8" in got["u"] and ".space 0x18" in got["v"] and "dlabel" not in got["v"], got)


def tree_read(p):
    import tree
    return tree.read(p)


def keys():
    """The key of a comparison (tools/progress.py) changes with everything that decides it, and with nothing else."""
    root = os.path.join(WORK, "keys")
    for n in ("config", "tools", "src", "include"):
        shutil.copytree(os.path.join(ROOT, n), os.path.join(root, n), ignore=shutil.ignore_patterns("compilers", "__pycache__"))
    os.symlink(os.path.join(ROOT, "disc"), os.path.join(root, "disc"))
    with open(os.path.join(ROOT, "config", "module_sections.csv"), newline="") as f:
        rows = [x["image"] + " " + x["unit"] for x in csv.DictReader(f)]
    a, unit = rows[0].split()
    b, other = next((x.split() for x in rows if x.split()[1] == unit and x.split()[0] != a), rows[-1].split())     # one file in two modules
    jobs = [("src/x.cpp", "main"), ("src/modules/%s.cpp" % unit, a), ("src/modules/%s.cpp" % other, b)]
    for n, _ in jobs:
        put(root, n, "int x;\n")

    def key(names=None):
        code = "import sys, json; sys.path.insert(0, 'tools'); import progress as P; print(json.dumps([P.inputs(*x) for x in json.loads(sys.argv[1])]))"
        p = subprocess.run([sys.executable, "-c", code, json.dumps([j + (names,) for j in jobs] if names else jobs)], cwd=root, capture_output=True, text=True,
                           env={k: v for k, v in os.environ.items() if not k.startswith("CC_")})
        return json.loads(p.stdout) if p.returncode == 0 else p.stderr[-600:]
    first = key()
    check("keys: one for each source and image", len(set(first)) == 3 and key() == first, first)
    for what, f, old, new, want in (
            ("a new name in main", "config/symbols.csv", None, "main,0x100000,new_name", [0]),
            ("a new name in the table of a source file", "config/symbols/x.csv", "", "image,addr,name\nmain,0x100000,new_name\n", [0]),
            ("a new name in the table of a module's file", "config/symbols/modules/x.csv", "", "image,addr,name\n%s,0x100,new_name\n" % a, [1]),
            ("a place in a module", "config/module_sections.csv", "\n%s,%s," % (b, other), "\n%s,%s,0x4" % (b, other), [2]),
            ("the modules of a source", "config/module_units.csv", "\n%s," % unit, "\n%s,x" % unit, [1, 2] if unit == other else [1]),
            ("the comparing script", "tools/objcmp.py", "", "\n", [0, 1, 2]),
            ("a script it needs", "tools/wall.py", "", "\n", [0, 1, 2]),
            ("a script it does not need", "tools/card.py", "", "\n", []),
            ("a table it does not need", "config/classes.csv", None, "x", [])):
        p = os.path.join(root, f)
        t = (tree_read(p) or b"").decode("utf-8")
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "w", encoding="utf-8", newline="") as fh:
            if old is None:                         # one more row, filled up to the width of the table
                fh.write(t + new + "," * (t.split("\n")[0].count(",") - new.count(",")) + "\n")
            else:
                fh.write(t.replace(old, new, 1) if old else t + new)
        got = key()
        check("keys: " + what, [i for i, (a, b) in enumerate(zip(first, got)) if a != b] == want, got)
        with open(p, "w", encoding="utf-8", newline="") as fh:
            fh.write(t)
        if not t:
            os.remove(p)
    check("keys: as before", key() == first)
    # with the symbols of the object only the given names that it uses count, and those of the functions of its file
    import split
    unit, (_, hi) = next((u, d[".text"]) for u, d in split.units() if ".text" in d)
    jobs[:] = [("src/%s.cpp" % unit, "main"), jobs[1]]
    put(root, jobs[0][0], "int x;\n") if not os.path.exists(os.path.join(root, jobs[0][0])) else None
    names, table = ["used__Fv", "func_00100ABC", "own"], os.path.join(root, "config", "symbols", "x.csv")
    first = key(names)
    for what, row, want in (("that it does not use", "main,0x100ab0,other__Fv,ours", []), ("that it uses", "main,0x100ab0,used__Fv,ours", [0]),
                            ("of a place that it calls by its address", "main,0x100abc,other__Fv,ours", [0]), ("of a function of its file", "main,0x%x,other__Fv,ours" % (hi - 4), [0]),
                            ("that it uses, for another file only", "main,0x100ab0,own,static", [0]), ("that it uses, in another module", jobs[1][1] + ",0x100ab0,used__Fv,ours", [1])):
        with open(table, "w", encoding="utf-8", newline="") as fh:
            fh.write("image,addr,name,from\n" + row + "\n")
        got = key(names)
        check("keys: a new name " + what, [i for i, (a, b) in enumerate(zip(first, got)) if a != b] == want, got)
    os.remove(table)


def given_names():
    """tools/given.py: several tables are read as one, and what contradicts another line or the game names both places."""
    import given
    root, head = os.path.join(WORK, "given"), "image,addr,name\n"
    put(root, "config/functions.csv", "image,addr,size,name,unit,kind,dup_of\nmain,0x100,8,Known__Fv,u,game,\nmain,0x200,8,func_00000200,u,game,\n")
    one, two, mod = "config/symbols/u.csv", "config/symbols/v.csv", "config/symbols/modules/m.csv"
    game = "the game (config/functions.csv)"
    for what, tables, want in (
            ("one table per source file", {given.COMMON: "main,0x200,a\n", one: "main,0x300,b\n", two: "main,0x400,c\n", mod: "m,0x200,a\nn,0x200,a\n"}, ()),
            ("a name with two addresses", {one: "main,0x200,a\n", two: "main,0x300,a\n"}, (one + ":2", two + ":2", "two addresses")),
            ("an address with two names", {given.COMMON: "main,0x200,a\n", two: "main,0x200,b\n"}, (given.COMMON + ":2", two + ":2", "two names")),
            ("two names in a module", {one: "main,0x200,a\n", mod: "m,0x200,a\nm,0x200,b\n"}, (mod + ":2", mod + ":3", "two names")),
            ("the same line twice", {one: "main,0x200,a\n", two: "main,0x200,a\n"}, (one + ":2", two + ":2", "twice")),
            ("a name that the game has", {one: "main,0x200,Known__Fv\n"}, (game, one + ":2", "two addresses")),
            ("an address that has a name in the game", {one: "main,0x100,a\n"}, (game, one + ":2", "two names")),
            ("a name made of another address", {one: "main,0x200,func_00000300__Fv\n"}, (one + ":2", "another address")),
            ("a second name", {one: "main,0x200,a,ours\nmain,0x200,a2,second\nmain,0x300,b,ours\n", two: "main,0x400,c\n", mod: "m,0x200,a\nn,0x200,a\n"}, ()),
            ("a second name without a first one", {one: "main,0x200,b,second\n"}, (one + ":2", "no first name")),
            ("a second name with two addresses", {one: "main,0x200,a,ours\nmain,0x300,b,ours\nmain,0x300,a,second\n"}, (one + ":2", one + ":4")),
            ("a line that is none", {one: "main,200,a\n"}, (one + ":2", "not a line"))):
        shutil.rmtree(os.path.join(root, "config", "symbols"), ignore_errors=True)
        put(root, given.COMMON, head)
        for n, t in tables.items():
            put(root, n, head + t)
        given.every.cache_clear()
        try:
            got = given.every(root)
            ok = not want and got == {"main": {0x200: "a", 0x300: "b", 0x400: "c"}, "m": {0x200: "a"}, "n": {0x200: "a"}}
        except SystemExit as e:
            got, ok = str(e), bool(want) and all(w in str(e) for w in want)
        check("given.py: " + what, ok, got)
    given.every.cache_clear()
    check("given.py: the table of a source file", [given.table_of(x) for x in ("src/u.cpp", "src/modules/m.cpp")] == [one, mod])


SLOW = """#!/usr/bin/env python3
import sys, time
t = open(sys.argv[-2]).read()
time.sleep(0.7 if "slow" in t else 0)
open(sys.argv[-1], "w").write(".text\\n" + "nop\\n" * len(t.split()))
"""


def writers(home, n):
    """Many entries under few keys, written and read at the same time by several processes -> wrong ones read."""
    os.environ["RESULT_STORE"] = home
    import store
    store.home.cache_clear()
    bad = 0
    for i in range(150):
        k = store.digest(i % 5)
        store.put("test", k, (k * 3000).encode() + bytes([n]))
        got = store.get("test", k)
        bad += got is None or got[:-1] != (k * 3000).encode()
    return bad


def sharing():
    """tools/store.py: a result is taken only when everything that decides it is the same."""
    import concurrent.futures as cf
    import store
    root, home = os.path.join(WORK, "share"), os.path.join(WORK, "share", "store")
    for n in ("tools", "config"):
        shutil.copytree(os.path.join(ROOT, n), os.path.join(root, n), ignore=shutil.ignore_patterns("compilers", "__pycache__"))
    exe = os.path.join(root, "tools/compilers/slow/cc1plus")
    put(root, "tools/compilers/slow/cc1plus", SLOW)
    os.chmod(exe, 0o755)
    conf = json.loads(tree_read(os.environ["CC_CONFIG"]))
    prof = dict(conf["profiles"]["fake"], path="slow")
    put(root, "config/compiler.json", json.dumps({"default": "slow", "profiles": {"slow": prof}, "units": {}}))
    put(root, "src/a.cpp", '#include "a.h"\nint x;\n')
    put(root, "src/a.h", "int one;\n")
    runs = [0]

    def cc(*more, store_at=home):
        """One compile in a working copy without results of its own -> (made, taken, damaged), the object."""
        runs[0] += 1
        out, log = os.path.join(root, "out%d.o" % runs[0]), os.path.join(root, "count%d" % runs[0])
        env = dict({k: v for k, v in os.environ.items() if not k.startswith("CC_")},
                   CC_CACHE=os.path.join(root, "own%d" % runs[0]), RESULT_STORE=store_at, STORE_COUNT=log)
        p = subprocess.run([sys.executable, "tools/cc.py", "src/a.cpp", "-o", out, *more], cwd=root, env=env, capture_output=True, text=True)
        n = (tree_read(log) or b"").decode().split()
        return tuple(n.count(x) for x in ("made", "taken", "damaged")), tree_read(out) if p.returncode == 0 else p.stderr[-500:]
    made, taken = (1, 0, 0), (0, 1, 0)
    n, first = cc()
    check("store: the first compile is made", n == made and first[:4] == b"\x7fELF", (n, first[:300]))
    check("store: another working copy takes it", cc() == (taken, first))
    for what, f, change in (("header", "src/a.h", "int one, two;\n"), ("compiler", "tools/compilers/slow/cc1plus", SLOW + "# changed\n"),
                            ("script", "tools/ps2as.py", None), ("compiler setting", "config/compiler.json", None)):
        p = os.path.join(root, f)
        old = tree_read(p).decode()
        put(root, f, change or (old + "\n# changed\n" if f.endswith(".py") else old.replace('"cflags": "-O2"', '"cflags": "-O2 -x"')))
        os.chmod(p, 0o755)
        a, b = cc()[0], cc()[0]
        put(root, f, old)
        os.chmod(p, 0o755)
        check("store: a changed %s is compiled anew, and that is shared too" % what, (a, b) == (made, taken), (a, b))
        check("store: the %s as before gives the first object" % what, cc() == (taken, first))
    check("store: a changed flag is compiled anew", cc("--add", "-O2 -DY")[0] == made and cc("--add", "-fz")[0] == made)
    every = {p: tree_read(p) for p in tree_files(os.path.join(home, "v1", "cc"))}
    for what, damage in (("one other byte", lambda b: b[:200] + bytes([b[200] ^ 1]) + b[201:]), ("cut off", lambda b: b[:len(b) // 2]),
                         ("empty", lambda b: b""), ("the entry of another key", lambda b: next(x for x in every.values() if x != b))):
        for p, b in every.items():
            with open(p, "wb") as f:
                f.write(damage(b))
        a, b = cc(), cc()
        check("store: a damaged entry (%s) is noticed and made anew" % what, a == ((1, 0, 1), first) and b == (taken, first), (a[0], b[0]))
    size = len(tree_files(home))
    check("store: switched off, nothing is taken or left", cc(store_at="off") == ((1, 0, 0), first) and len(tree_files(home)) == size)
    put(root, "src/a.h", "int slow;\n")
    with cf.ThreadPoolExecutor(6) as ex:
        got = list(ex.map(lambda _: cc(), range(6)))
    check("store: six at the same time compile once", sorted(x[0] for x in got) == [taken] * 5 + [made] and len({x[1] for x in got}) == 1,
          [x[0] for x in got])
    with cf.ProcessPoolExecutor(6) as ex:
        bad = list(ex.map(writers, [os.path.join(root, "store2")] * 6, range(6)))
    check("store: several write and read the same entries", not any(bad), bad)
    old = os.environ["RESULT_STORE"]
    os.environ["RESULT_STORE"] = os.path.join(root, "store3")
    store.home.cache_clear()
    for i in range(10):
        store.put("test", "%02d" % i, os.urandom(10000))
        os.utime(store.path("test", "%02d" % i), (1000 + i, 1000 + i))
    store.get("test", "00")
    store.tidy(80000, 0)
    left = sorted(os.path.basename(p) for p in tree_files(os.path.join(store.home(), "test")))
    check("store: over the limit the entries that were not used for the longest time go", left == ["00", "05", "06", "07", "08", "09"], left)
    os.environ["RESULT_STORE"] = old
    store.home.cache_clear()


def tree_files(top):
    return [os.path.join(d, f) for d, _, fs in os.walk(top) for f in fs]


def compiler_copy():
    """The changed copies of the compiler, that of the build (tools/compiler_copy.py) and that to compare with (tools/late_loads.py): only the right
    program is changed, only in the bytes that are named, and a damaged copy is made anew. The build does not take a wrong one."""
    import compiler_copy as C
    import late_loads as L
    import tree
    good = L.read(os.path.join(ROOT, L.FROM))
    if not good:
        return print("SKIP the copies of the compiler: %s is not there" % L.FROM)
    for M, places in ((C, [0x10ED43, 0x10ED44]), (L, [0x78A20, 0x78A21, 0x78A22, 0x13B276, 0x13B277])):
        who = os.path.basename(M.__file__)
        new = M.changed(good)
        diff = [i for i, (x, y) in enumerate(zip(good, new)) if x != y]
        check(who + ": the bytes that are changed", len(new) == len(good) and diff == places, diff[:9])
        try:
            M.changed(good[:-1] + bytes([good[-1] ^ 1]))
            check(who + ": another compiler", False, "accepted")
        except ValueError as e:
            check(who + ": another compiler", "sha1" in str(e), e)
        root = os.path.join(WORK, who)
        os.makedirs(os.path.dirname(os.path.join(root, M.FROM)))
        shutil.copyfile(os.path.join(ROOT, M.FROM), os.path.join(root, M.FROM))
        for what in ("missing", "damaged"):
            p = os.path.join(root, M.COPY)
            check("%s: a copy that is %s is told" % (who, what), M is L or what.replace("damaged", "not the right one") in C.wrong(root), C.wrong(root))
            M.make(root)
            check("%s: the copy was %s" % (who, what), M.read(p) == new and M.read(os.path.join(root, M.FROM)) == good)
            with open(p, "r+b") as f:
                f.write(b"XX")
    prof = REAL["profiles"][REAL["default"]]
    check("compiler.json: the C++ files are compiled with the copy", [s["cmd"][0] for s in prof["steps"] if s["name"] == "cc1plus"] == [C.COPY], prof)
    used = [REAL["profiles"][u["profile"]] for u in REAL["units"].values() if "profile" in u]
    check("compiler.json: no file has a compiler of its own", not used, used)
    check("compiler.json: the unchanged compiler differs in the program alone", REAL["profiles"]["ee-gcc2.95.3-136"]["steps"] == [
        dict(s, cmd=["{dir}/lib/gcc-lib/ee/2.95.3/cc1plus.exe"] + s["cmd"][1:]) if s["name"] == "cc1plus" else s for s in prof["steps"]] and
        all(REAL["profiles"]["ee-gcc2.95.3-136"][k] == prof[k] for k in ("cppflags", "cflags", "asflags")))
    check("tree.py: the copy belongs to the compilers in use", C.COPY.split("/")[2] in tree.compilers(ROOT), tree.compilers(ROOT))
    cc, was = importlib.import_module("cc"), C.wrong
    keys = {cc.tool_digest.__wrapped__("", (x,)) for x in (C.COPY, C.FROM)}
    check("cc.py: another program gives another key", len(keys) == 2, keys)
    C.wrong = lambda root: "it is wrong"
    check("cc.py: a wrong copy is not used", cc.missing(prof) == "it is wrong", cc.missing(prof))
    C.wrong = was
    check("cc.py: the right copy is used", cc.missing(prof) == "", cc.missing(prof))
    import check_rules as R
    both = {"profiles": {"old": {"steps": [{"cmd": ["{dir}/cc1plus.exe"]}]}, "new": {"steps": [{"cmd": [C.COPY]}]}}}
    for what, text, names, conf, want in (
            ("nothing to say", "", (), {"default": "old"}, 0), ("a function is not named", "copyAll", ("copy",), {"default": "old"}, 1),
            ("a function is named", "`copy`", ("copy",), {"default": "old"}, 0), ("the changed compiler is not named", "", (), {"default": "new"}, 1),
            ("the changed compiler is named", "tools/compiler_copy.py", (), {"default": "new"}, 0),
            ("the changed compiler for one file", "tools/compiler_copy.py", (), {"default": "old", "units": {"src/x.cpp": {"profile": "new"}}}, 1),
            ("the unchanged compiler for one file", "tools/compiler_copy.py", (), {"default": "new", "units": {"src/x.cpp": {"profile": "old"}}}, 1)):
        got = list(R.check_open(text, names, {**both, **conf}))
        check("check_rules.py: README.md, " + what, len(got) == want, got)
    got = R.helper_names("inline void vu0A(f32 (&d)[4], f32 s) {\n    g(d);\n}\n/* d = 0 */\ninline f32 *vu0B(f32 *d) {\n    return d;\n}\nvoid h();\n")
    check("check_rules.py: README.md has to name the helpers", got == {"vu0A", "vu0B"}, got)
    check("compiler_copy.py: lreg, gcse and loops ask the compiler of the C++ files", C.cc1plus() == os.path.join(ROOT, C.COPY), C.cc1plus())
    for name in ("lreg", "gcse", "loops"):
        with open(os.path.join(ROOT, "tools", name + ".py"), encoding="utf-8") as f:
            text = f.read()
        check("compiler_copy.py: %s.py names no compiler itself" % name, "compiler_copy.cc1plus()" in text and "COPY" not in text)


def assembler_threads():
    """The assembler reads its source without wibo's threads, where the end of a read can be missed (tools/ps2as.py)."""
    import ps2as
    prof = REAL["profiles"][REAL["default"]]
    exe = next(x for s in prof["steps"] for x in s["cmd"] if x.endswith("Ps2EeAs.exe")).replace(
        "{dir}", os.path.join(ROOT, "tools", "compilers", prof["path"]))
    src, dst = os.path.join(WORK, "threads.s"), os.path.join(WORK, "threads.o")
    with open(src, "w") as f:
        f.write("\t.text\n\tnop\n")
    p = subprocess.run(["wibo", exe, "-o", dst, src], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       env=dict(os.environ, WIBO_DEBUG="1"), preexec_fn=ps2as.few_files, timeout=60)
    log = p.stdout.decode("latin-1")
    check("ps2as.py: the source is read without a thread", p.returncode == 0 and os.path.exists(dst) and
          "using no-op backend" in log and "backend initialized" not in log, log[-600:])


def build():
    """The real build: what a change makes it do again (ninja -n), and that a damaged file is found."""
    import compiler_copy
    import late_loads
    import tree
    p = subprocess.run([sys.executable, "tools/tree.py", "bash", "-c", "python3 configure.py && ninja"], cwd=ROOT, capture_output=True, text=True,
                       env={k: v for k, v in os.environ.items() if not k.startswith(("CC_", "RESULT_STORE"))})      # not the stand-in compiler of the tests above
    if p.returncode:
        return check("the build", False, "it fails: run tools/verify.sh\n" + (p.stdout + p.stderr)[-1500:])
    root = os.path.join(ROOT, "build", "tree")
    tree.lock()

    def sh(*cmd):
        p = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
        return p.returncode, p.stdout
    check("build: nothing to do", "no work to do" in sh("ninja", "-n")[1])
    with open(os.path.join(root, "build/manifest.json")) as f:
        jobs = sum(len(u["images"]) for u in json.load(f)["units"])
    rels = sorted(os.listdir(os.path.join(root, "build/out/modules")))
    for n, least in (("tools/cc.py", jobs), ("tools/ps2as.py", jobs), ("config/compiler.json", jobs), ("tools/deadstrip.py", jobs),
                     ("tools/mkrel.py", len(rels)), ("include/include_asm.h", 1), ("tools/image.py", 1), ("config/functions.csv", jobs),
                     (tree.listing(root, "tools/compilers")[0], jobs), (compiler_copy.COPY, jobs), (late_loads.COPY, jobs)):
        p = os.path.join(root, n)
        st = os.stat(p)
        os.utime(p)
        got = sh("ninja", "-n")[1].count("\n")
        os.utime(p, ns=(st.st_atime_ns, st.st_mtime_ns))
        if n == "include/include_asm.h" and not jobs:
            print("SKIP build: a change of %s: it needs a source file in src/" % n)
            continue
        check("build: a change of %s is seen" % n, got >= least, "%d steps, expected %d" % (got, least))
    check("build: as before", "no work to do" in sh("ninja", "-n")[1])
    for n in ("build/out/modules/" + rels[0], "build/out/SLUS_215.03"):
        p = os.path.join(root, n)
        with open(p, "r+b") as f:
            f.seek(0x1000)
            x = f.read(1)
            f.seek(0x1000)
            f.write(bytes([x[0] ^ 1]))
        e, o = sh("python3", "tools/check_files.py")
        check("check_files.py: a damaged output: " + n, e == 1 and "WRONG " + n[10:] in o, o)
        os.remove(p)
        e, o = sh("python3", "tools/check_files.py")
        check("check_files.py: a missing output: " + n, e == 1 and "MISSING " + n[10:] in o, o)
    sh("ninja")
    e, o = sh("python3", "tools/check_files.py")
    check("build: a missing output is made again", e == 0, o)


class Functions:
    def __init__(self, image, objcmp, wall):
        self.image, self.objcmp, self.wall = image, objcmp, wall
        self.org = {n: objcmp.Original(n) for n in ("main", MODULE)}

    def sym(self, org):
        def one(r, at):
            if r[1] is None:                    # a %hi without a %lo
                return "0x%X" % ((org.img.word(at) & 0xFFFF) << 16)
            if isinstance(r[1], str):
                return r[1] + ("+%d" % r[2] if r[2] else "")
            n = org.at.get(r[1] + r[2])
            g = org.img.func(r[1] + r[2])
            return n or (g.name if g else "D_%08X" % (r[1] + r[2]))
        return one

    def choose(self, org, n):
        """n functions with calls, globals and branches, 0x60 to 0x180 bytes, spread over the image."""
        img, out = org.img, []
        for f in img.funcs[::7 if img.name == "main" else 1]:
            if not 0x60 <= f.size <= 0x180:
                continue
            ws = org.words(f)
            kinds = [r[1] for r in img.relocs(f)]
            if kinds.count("R_MIPS_26") >= 2 and kinds.count("R_MIPS_LO16") >= 1 and \
                    any(self.wall.branch(w) for w in ws) and not any(w & 0xFC1FFFFF == 8 and w != 0x03E00008 for w in ws):
                out.append(f)
        return out[::max(1, len(out) // n)][:n]

    def prepare(self, T, cc):
        self.T, self.cc, self.src, self.same = T, cc, {}, {}
        for name, org in self.org.items():
            fs = self.choose(org, 5)
            for f in fs:
                self.src[f.name] = (org, f, disassemble(org.img, f, self.sym(org)))
            self.same[name] = fs, write("same_%s.s" % name, HEAD + sum((self.src[f.name][2] for f in fs), []))

    def run(self):
        T = self.T
        for name, (fs, p) in self.same.items():
            c, res, data, errs = T.evaluate(p, [f.name for f in fs], name)
            check("%s: %d functions taken" % (name, len(fs)), len(fs) == 5 and len(res) == 5 and not errs, errs)
            for r in res:
                check("%s %s matches" % (name, r.name), r.match and not r.unnamed, T.head(r))
        self.breaks()
        self.lone_low()
        self.lone_low_paths()
        self.local_data()
        self.near_copies()
        self.cache()
        self.bakeoff()
        self.progress()
        self.rules()

    # ---- one deliberate mistake each
    def judge(self, what, name, lines, want, text=""):
        org, f, _ = self.src[name]
        c, res, _, errs = self.T.evaluate(write("broken.s", HEAD + lines), [name], org.name)
        r = res[0] if res else None
        return check("%s: %s in %s" % (want, what, name), r and not r.match and r.score < 100 and r.cls == want
                     and text in r.detail, self.T.head(r) if r else errs)

    def breaks(self):
        W = self.wall
        for name, (org, f, s) in self.src.items():
            body = lambda pat: [k for k, l in enumerate(s) if re.match(pat, l)]
            calls = body(r"    jal [A-Za-z_]")
            other = next(l[8:] for n, (o, _, t) in self.src.items() if o is org and n != name
                         for l in t if l.startswith("    jal ") and not any(l[8:] == s[k][8:] for k in calls))
            t = list(s)
            t[calls[0]] = "    jal " + other
            self.judge("another callee", name, t, "referent", other)
            los = body(r"    \w+ .*%lo\((?!D_)[A-Za-z_]\w*\)")
            if los:
                g = re.search(r"%lo\((\w+)\)", s[los[0]])[1]
                self.judge("another global", name, [re.sub(r"\(%s([)+])" % g, r"(errno\1", l) for l in s], "referent", g)
                self.judge("a member of the right global", name, [l.replace("(%s)" % g, "(%s+4)" % g) for l in s], "referent", g + "+0x4")
            imm = [k for k in body(r"    (lw|sw|lbu|lhu|sb|lwc1|addiu) .*,\d+(\(\$(?!29)\d+\))?$") if "$29" not in s[k]]
            if imm:
                t = list(s)
                t[imm[0]] = re.sub(r",(\d+)(\(|$)", lambda m: ",%d%s" % (int(m[1]) + 4, m[2]), t[imm[0]])
                self.judge("another member offset", name, t, "referent", "immediate")
            t = list(s)
            t[calls[0]] = "    nop"
            self.judge("a call left out", name, t, "calls", "-" + s[calls[0]][8:].split("+")[0])
            a = next(((x, y) for x in calls for y in calls if s[x] != s[y]), None)
            if a:
                t = list(s)
                t[a[0]], t[a[1]] = t[a[1]], t[a[0]]
                self.judge("two calls exchanged", name, t, "calls", "other order")
            br = body(r"    (beq|bne|beql|bnel|blez|bgtz|bltz|bgez) ")
            flip = {"beq": "bne", "bne": "beq", "beql": "beq", "bnel": "bne", "blez": "bgtz", "bgtz": "blez",
                    "bltz": "bgez", "bgez": "bltz"}
            if br:
                t = list(s)
                t[br[0]] = re.sub(r"\w+", lambda m: flip[m[0]], t[br[0]], count=1)
                self.judge("a branch turned round", name, t, "flow")
                t = list(s)
                t[br[0]] = re.sub(r"\.L\S+$", ".Lnew", t[br[0]])
                t.insert(br[0] + 2, ".Lnew:")
                self.judge("a branch to another block", name, t, "flow", "block")
            k = body(r"    jal ")[-1]
            self.judge("an instruction added", name, s[:k] + ["    andi $4,$4,0xff"] + s[k:], "code", "+andi")
            mv = [k for k in body(r"    (daddu|addiu|lw|lui) ") if "$29" not in s[k] and "%" not in s[k]]
            if mv:
                self.judge("an instruction missing", name, s[:mv[0]] + s[mv[0] + 1:], "code", "-")
            regs = [l for l in s if re.search(r"\$(16|17)\b", l)]
            if any("$17" in l for l in regs) and any("$16" in l for l in regs):
                swap = lambda l: re.sub(r"\$(16|17)\b", lambda m: "$17" if m[1] == "16" else "$16", l)
                self.judge("two registers exchanged", name, [swap(l) for l in s], "regs", "registers")
            pair = next((k for k in range(5, len(s) - 2) if self.free(s[k], s[k + 1])), None)
            if pair:
                t = list(s)
                t[pair], t[pair + 1] = t[pair + 1], t[pair]
                self.judge("two instructions exchanged", name, t, "order", "order")

    @staticmethod
    def free(a, b):
        op = lambda l: l.split()[0] if l.startswith("    ") else ""
        plain = ("lw", "sw", "addiu", "daddu", "lui", "sq", "sd", "lq", "ld", "swc1", "lwc1", "mov.s", "andi")
        return op(a) in plain and op(b) in plain and op(a) != op(b)

    # ---- strings, constants and jump tables that the object holds itself
    def local_data(self):
        T, org = self.T, self.org["main"]
        img, W = org.img, self.wall
        for f in img.funcs:
            ws = org.words(f)
            jr = [i for i, w in enumerate(ws) if w & 0xFC1FFFFF == 8 and w != 0x03E00008]
            tabs = {r[2] for r in img.relocs(f) if r[1] == "R_MIPS_LO16" and isinstance(r[2], int)
                    and f.addr <= img.word(r[2]) < f.addr + f.size}
            if len(jr) == 1 and len(tabs) == 1 and f.size < 0x200:
                break
        tab = tabs.pop()
        n = 0
        while f.addr <= img.word(tab + 4 * n) < f.addr + f.size:
            n += 1
        s = disassemble(img, f, self.sym(org))
        s = [l.replace("D_%08X" % tab, ".Ltab") for l in s]
        offs = [img.word(tab + 4 * k) - f.addr for k in range(n)]
        at = {}
        k = off = 0
        for k, l in enumerate(s):
            if l.startswith("    "):
                at.setdefault(off, k)
                off += 4
        for o in sorted(set(offs), reverse=True):
            s.insert(at[o], ".Lcase_%X:" % o)
        rod = lambda o: [".section .rodata", ".align 3", ".Ltab:"] + ["    .word .Lcase_%X" % x for x in o] + [".text"]
        run = lambda lines, data=True: T.evaluate(write("table.s", HEAD + lines), [f.name], "main", data=data)
        _, res, data, _ = run(rod(offs) + s)
        check("a jump table of the object matches", res[0].match and data and all(d[0] for d in data), (T.head(res[0]), data))
        k = next(i for i in range(1, n) if offs[i] != offs[0])
        o = list(offs)
        o[0], o[k] = o[k], o[0]
        _, res, data, _ = run(rod(o) + s)
        check("referent: two cases exchanged in the table", not res[0].match and res[0].cls == "referent"
              and "table entry" in res[0].detail and not all(d[0] for d in data), T.head(res[0]))
        # a string
        for g in img.funcs[200:]:
            q = next((r[2] for r in img.relocs(g) if r[1] == "R_MIPS_LO16" and isinstance(r[2], int)
                      and img.section(r[2]) == ".rodata" and re.fullmatch(r"[\w %.:/]{6,30}", img.cstring(r[2]) or "")), None)
            if q and g.size < 0x200 and g.named:
                break
        s = [l.replace("D_%08X" % q, ".Lstr") for l in disassemble(img, g, self.sym(org))]
        for text, good in ((img.cstring(q), True), (img.cstring(q)[:-1] + "?", False)):
            p = write("string.s", HEAD + [".section .rodata", '.Lstr: .asciz "%s"' % text, ".align 3", ".text"] + s)
            _, res, data, _ = T.evaluate(p, [g.name], "main", data=True)
            check("a string of the object: %s" % ("equal" if good else "a wrong letter is a referent miss"),
                  res[0].match == good and data[0][0] == good and (good or res[0].cls == "referent"), T.head(res[0]))
        # a named table and a name nobody knows
        a = next(x for x in img.symbols if x.kind == "global" and img.section(x.addr) == ".data"
                 and any(img.read(x.addr, 16)) and not any(x.addr + k in img.reloc_at for k in range(0, 16, 4)))
        raw = img.read(a.addr, 16)
        for d, good in ((raw, True), (raw[:15] + bytes([raw[15] ^ 1]), False)):
            p = write("named.s", HEAD + s + [".data", ".globl %s" % a.name, "%s: .byte %s" % (a.name, ",".join(map(str, d)))])
            _, res, data, _ = T.evaluate(p, [g.name], "main", data=True)
            check("named data: %s" % ("equal" if good else "a wrong byte"), any(x[0] == good and a.name in x[1] for x in data), data)
        p = write("unnamed.s", HEAD + [l.replace(".Lstr", "sHello") for l in s])
        _, res, _, _ = T.evaluate(p, [g.name], "main")
        check("a name for an unnamed address is accepted and reported", res[0].match and res[0].unnamed == {"sHello": q},
              (T.head(res[0]), res[0].unnamed))

    # ---- a %lo without a %hi in front of it in the relocation table
    def table(self, obj, shn):
        """[(offset, type, symbol)] of a section in the order of the table."""
        s = next(s for s in obj.secs if s[1] == 9 and s[7] == shn)
        return [(o, i & 255, i >> 8) for o, i in struct.iter_unpack("<II", obj.b[s[4]:s[4] + s[5]])]

    def lone_low(self):
        """Real functions with all their data written as one symbol + a distance, so that it has several upper halves."""
        T, C, org = self.T, self.objcmp, self.org["main"]
        img, base, fs = org.img, 0x100000, []
        for f in img.funcs:
            if 0x40 <= f.size <= 0x200:
                rel = [r for r in img.relocs(f) if isinstance(r[2], int)]
                lo = [r[2] for r in rel if r[1] == "R_MIPS_LO16"]
                if len({(a + 0x8000) >> 16 for a in lo}) > 1 and len(lo) > sum(r[1] == "R_MIPS_HI16" for r in rel):
                    fs.append(f)
        old = self.sym(org)
        sym = lambda r, at: old(r, at) if r[0] == 2 or not isinstance(r[1], int) else "D_%08X+%d" % (base, r[1] + r[2] - base)
        run = lambda lines, names: T.evaluate(write("low.s", HEAD + lines), names, "main")
        text = {f.name: disassemble(img, f, sym) for f in fs}
        c, res, _, errs = run(sum(text.values(), []), list(text))
        check("one symbol with several upper halves: %d functions match" % len(fs), len(fs) > 20 and len(res) == len(fs) and not errs
              and all(r.match for r in res), errs or [T.head(r) for r in res if not r.match][:3])
        # one of them alone: a %lo that is not behind its %hi, and another upper half was the last one in the table
        found = None
        for f in fs:
            c, res, _, _ = run(text[f.name], [f.name])
            obj = T.Object(c.obj)
            shn, start, _ = obj.funcs[f.name]
            ws, pend, last = obj.func(f.name)[0], {}, {}
            up = lambda i: (org.target(f.addr + 4 * i)[1] + 0x8000 >> 16) - (base >> 16)     # what the game has there
            his = {(o - start) // 4: ws[(o - start) // 4] >> 16 & 31 for o, t, k in self.table(obj, shn) if t == C.HI16}
            before = lambda i: {his[h]: h for h in sorted(his) if h < i}                     # {register: its last lui}
            for o, t, k in self.table(obj, shn):
                i = (o - start) // 4
                if t == C.HI16:
                    pend.setdefault(k, []).append(i)
                elif t == C.LO16:
                    h = before(i).get(ws[i] >> 21 & 31)
                    if k not in pend and k in last and last[k] not in (up(i), up(max(before(i).values()))) and h is not None and up(h) == up(i):
                        other = next((n for n in before(i).values() if up(n) != up(i)), None)
                        found = found or other is not None and (f, h, i, other)
                    for h in pend.pop(k, []):
                        last[k] = ws[h] & 0xFFFF
            if found:
                break
        if not check("a %lo without a %hi in front of it: a function taken", found):
            return
        f, h, i, other = found
        check("a %%lo without a %%hi in front of it matches: %s" % f.name, res[0].match, T.head(res[0]))
        at = [k for k, l in enumerate(text[f.name]) if l.startswith("    ")]
        reg = re.search(r"\$\d+", text[f.name][at[other]])[0]
        more = lambda n: lambda m: "+%d)" % (int(m[1]) + n)
        place = text[f.name][at[h]].split("%hi")[1]
        same = [j for j in range(len(at)) if j != i and place in text[f.name][at[j]]]           # each %hi and %lo of that address but i
        for what, ns, pat, new in (
                ("a wrong upper half in its %hi", same, r"\+(\d+)\)", more(0x10000)),
                ("a wrong low half", [i], r"\+(\d+)\)", more(4)),
                ("the right low half with another upper half as its base", [i], r"\$\d+(\)?)$|(?<=,)\$\d+(?=,)", lambda m: reg + (m[1] or ""))):
            t = list(text[f.name])
            for n in ns:
                t[at[n]] = re.sub(pat, new, t[at[n]])
            c, res, _, errs = run(t, [f.name])
            r = res[0]
            check("a %%lo without a %%hi in front of it, %s" % what, t != text[f.name] and not errs and not r.match
                  and any(j == i and not ok for _, j, ok, _ in r.rows), T.head(r))
        ref = T.Object(c.obj).func(f.name)[1][i]
        check("its address is then that of the other %hi", ref.off + 0x8000 >> 16 == r.comp[other] & 0xFFFF, ref)

    def lone_low_paths(self):
        """Which %hi a %lo without one in front of it takes: the two upper halves of gX are 0 and 1."""
        C = self.objcmp
        both = ["lui $2,%hi(gX)", "lui $3,%hi(gX+65536)", "addiu $8,$2,%lo(gX)", "addiu $9,$3,%lo(gX+65536)"]
        swap = [both[1], both[0], both[3], both[2]]
        for what, code, want in (
                ("a load", both + ["lw $4,%lo(gX+4)($2)"], 4),
                ("a store after the other order", swap + ["sw $4,%lo(gX+4)($3)"], 0x10004),
                ("base and index", both + ["addu $5,$6,$2", "lw $4,%lo(gX+4)($5)"], 4),
                ("index and base in the same register", both + ["addu $2,$2,$6", "lw $4,%lo(gX+4)($2)"], 4),
                ("a copy", both + ["daddu $5,$2,$0", "lw $4,%lo(gX+4)($5)"], 4),
                ("a copy of a copy", swap + ["or $5,$3,$0", "addu $6,$5,$0", "lw $4,%lo(gX+4)($6)"], 0x10004),
                ("a zero on another way", both + ["daddu $2,$0,$0", "lw $4,%lo(gX+4)($2)"], 4),
                ("the nearest one", both + ["lui $2,%hi(gX+131072)", "lw $4,%lo(gX+4)($2)", "lw $5,%lo(gX+131072)($2)"], 0x20004),
                ("another symbol in the register", both + ["lui $2,%hi(gY)", "addiu $2,$2,%lo(gY)", "lw $4,%lo(gX+4)($2)"], 4),
                ("none in the function: the last one", both + [".globl g", ".type g, @function", "g: lw $4,%lo(gX+4)($2)"], 0x10004),
                ("no lui of that register: the last one", both + ["lw $4,%lo(gX+4)($7)"], 0x10004)):
            p = write("paths.s", HEAD + [".globl f", ".type f, @function", "f:"] + code + ["jr $31", "nop"])
            obj = C.Obj(self.cc.compile(p).obj)
            shn = obj.funcs["f"][0]
            refs = {o: r for o, r in obj.refs(shn).items() if r.sym == "gX" and r.type == C.LO16}
            at = 4 * [l for l in code if not l.startswith(".")].index(next(l for l in code if "%lo(gX+4)" in l))
            check("the address of a %%lo without a %%hi in front of it: %s" % what, refs[at].off == want, refs[at])

    # ---- one source for two modules
    def near_copies(self):
        T, a = self.T, self.org[MODULE]
        b = self.objcmp.Original(SISTER)
        both = [(f, b.func(f.name)) for f in a.img.funcs if f.named and 0x40 < f.size < 0x200 and f.name in b.addr]
        f, g = next((f, g) for f, g in both if g and a.img.masked(f) == b.img.masked(g) and a.img.relocs(f))
        s = disassemble(a.img, f, self.sym(a))
        k = next(i for i, l in enumerate(s) if re.match(r"    addiu \$29,\$29,-\d+$", l) or l.startswith("    lui"))
        alt = re.sub(r"\$\d+,", "$1,", s[k], count=1)
        p = write("pair.s", HEAD + s[:k] + ["#if EM == 11 && defined(BAD)", alt, "#else", s[k], "#endif",
                                            "#ifndef EM", "#error no flags", "#endif"] + s[k + 1:])
        for im, add, good in ((MODULE, "", 1), (SISTER, "", 1), (MODULE, "-DBAD", 1), (SISTER, "-DBAD", 0)):
            _, res, _, errs = T.evaluate(p, [f.name], im, add=add)
            check("one source for two modules: %s %s" % (im, add), res and res[0].match == bool(good), T.head(res[0]) if res else errs)
        o = os.path.join(WORK, "refused.o")
        e, out = self.cli(REL + "/pair.s", "--image", MODULE, "--same", SISTER, "-o", o, tool="cc.py")
        check("one object for two modules with other settings is refused", e == 1 and not os.path.exists(o) and "Error" not in out, out)

    # ---- the command line, the attempt log, STALLED
    def cli(self, *args, tool="try.py"):
        p = subprocess.run([sys.executable, os.path.join(ROOT, "tools", tool)] + list(args), cwd=ROOT,
                           capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr

    def log_and_cli(self):
        name, (org, f, s) = next((n, x) for n, x in self.src.items() if x[0].name == MODULE)
        p, ref = os.path.join(WORK, "log.s"), f.ref
        k = max(i for i, l in enumerate(s) if l.startswith("    jal "))
        def go(n, *args):
            write("log.s", HEAD + s[:k] + ["    andi $4,$4,%d" % (i + n) for i in range(1 + (n > 1))] + s[k:])
            return self.cli(p, "-f", ref, *args)
        c, o = go(1)
        check("try.py: a miss", c == 1 and "[code] +andi" in o and "(run 1)" in o and "original" in o, o)
        c, o = go(1)
        check("attempt log: the same text is no new run", "same text as run 1" in o, o)
        o = [go(n)[1] for n in (2, 3, 4)]
        check("attempt log: best so far", "run 4, best" in o[2] and "in run 1" in o[2] and "STALLED" not in o[2], o[2])
        o = go(5)[1]
        check("attempt log: STALLED after 4 runs without a better score", re.search(r"^STALLED: change the approach or park "
              r"\(best \d+\.\d% in run 1\)", o, re.M), o)
        write("log.s", HEAD + s)
        c, o = self.cli(p, "-f", ref)
        check("try.py: MATCH by image:address", c == 0 and o.startswith("MATCH ") and "STALLED" not in o, o)
        c, o = self.cli(p, "-f", "%s@%s" % (name, ref), "--json", "--no-log")
        check("try.py --json", c == 0 and json.loads(o)[0]["match"], o)
        c, o = self.cli(p, "-f", ref, "--diff", "--no-log")
        check("try.py --diff", c == 0 and len(o.split("\n")) > f.size // 4, o)
        c, o = self.cli(os.path.join(WORK, "same_%s.s" % MODULE), "--all", "--image", MODULE, "--data", "--no-log")
        check("try.py --all --data", c == 0 and "5 of 5 functions match" in o, o)
        write("extra.s", HEAD + s + [l.replace(name, "notInTheGame") for l in s])
        c, o = self.cli(os.path.join(WORK, "extra.s"), "--all", "--image", org.name, "--no-log")
        check("try.py --all: a function that the game does not know is a miss", c == 1 and "1 of 2 functions match" in o
              and "notInTheGame: NOT COMPARED" in o, o)
        c, o = self.cli(os.path.join(WORK, "extra.s"), "--all", "--image", org.name, "--no-log", "--json")
        check("try.py --all --json: the same", c == 1 and "notInTheGame: NOT COMPARED" in o, o)
        x = next(g for g in org.img.funcs if g.named and "(" in g.demangled)
        T = self.T
        import types
        obj = types.SimpleNamespace(funcs={x.name: 0})
        check("an unmangled name finds its function", T.pick(obj, org, x.demangled)[1] is x, x.demangled)

    # ---- the cache and the depfile
    def cache(self):
        cc = self.cc
        write("part.inc", ["    .word 1"])
        p = write("cached.s", ['#include "cached.h"', ".text", '.include "%s/part.inc"' % REL])
        write("cached.h", ["/* one */", "nop"])
        a = cc.compile(p)
        write("cached.h", ["/* two: only a comment */", "", "nop"])
        b = cc.compile(p)
        check("cache: hit after a change in a comment", not a.cached and b.cached and a.obj == b.obj, (a[1:3], b[1:3]))
        write("part.inc", ["    .word 2"])
        c = cc.compile(p)
        check("cache: an .include'd file belongs to the key", not c.cached and c.key != a.key)
        write("cached.h", ["break"])
        check("cache: a changed header compiles again", not cc.compile(p).cached)
        o, d = os.path.join(WORK, "x.o"), os.path.join(WORK, "x.d")
        e, out = self.cli(p, "-o", o, "--dep", d, tool="cc.py")
        dep = open(d).read() if os.path.exists(d) else ""
        check("depfile names the header and the .include'd file", e == 0 and os.path.exists(o) and REL + "/cached.h" in dep
              and REL + "/part.inc" in dep, out + dep)
        t = os.stat(o).st_mtime_ns
        self.cli(p, "-o", o, tool="cc.py")
        check("an unchanged object is not rewritten", os.stat(o).st_mtime_ns == t)
        write("bad.s", ["    frobnicate $1"])
        e, out = self.cli(os.path.join(WORK, "bad.s"), "-f", "main:0x100248", "--no-log")
        check("a compile error is reported", e == 2 and "COMPILE ERROR" in out and "frobnicate" in out, out)

    # ---- templates and variants
    def variants(self):
        name, (org, f, s) = next((n, x) for n, x in self.src.items() if x[0].name == "main")
        import variants as V
        k = next(i for i in range(5, len(s) - 2) if self.free(s[i], s[i + 1]))
        c = max(i for i, l in enumerate(s) if l.startswith("    jal "))
        assert k + 1 < c
        t = "\n".join(HEAD + ["//%% BASE"] + s[:k] + ["@{ORD}"] + s[k + 2:c] + ["@{EXTRA}"] + s[c:]
                      + ["//%% EXTRA and", "    andi $4,$4,255", "//%% EXTRA none", "", "//%%perm ORD", s[k + 1], s[k]])
        out, n, total = V.expand(t + "\n")
        check("variants.py: every combination", n == total == 4 and out.count("//== ") == 4, out)
        check("variants.py: capped", V.expand(t + "\n", cap=3)[1:] == (3, 4))
        p = write("v.s", [out])
        e, o = self.cli("--variants", p, "-f", name, "--image", org.name)
        check("try.py --variants: all scored, the best named", e == 0 and "best: 10_none" in o and o.count("MATCH") == 2
              and all(x in o for x in ("01_and", "10_and", "01_none")), o)
        base = write("unit.s", HEAD + s[:c] + ["    nop"] + s[c:] + ["/* after */"])
        p = write("v2.s", ["//== wrong"] + s[:k] + s[k + 1:] + ["//== broken", "    frobnicate", "//== right"] + s)
        e, o = self.cli(base, "--variants", p, "-f", name, "--image", org.name)
        check("try.py --variants: in place of the function in a unit", e == 0 and "best: right" in o and "ERROR" in o, o)
        sw, n, runs = V.sweep("//== a\nvoid f() {\n    a = 1;\n    b = 2;\n    c = a;\n    p->x = b;\n}\n")
        bad = [v for v in re.split(r"//== .*\n", sw)[1:] if v.index("a = 1") > v.index("c = a") or v.index("b = 2") > v.index("= b;")]
        check("variants.py --sweep: only legal orders", n == 5 and not bad, (n, bad))

    # ---- finding functions in C++ text
    def cplusplus(self):
        T = self.T
        src = ("""// cEm10::move() in a comment { \nstruct cEm10 { void move(int); int get() { return 1; } };
void cEm10::move(int); int x = f(cEm10::move(3));
void
cEm10::move(int a)
{ if (a) { g("}"); } }
cEm10::cEm10() : cEm(1), b(2) { h(); }
static int helper(int a, char *b) { return '{'; }
INCLUDE_ASM("asm/em10", setFindPL__5cEm10);
""")
        get = lambda n: [src[a:b] for a, b in T.spans(src, n)]
        check("C++: a member function is found", get("move__5cEm10i") == [src[src.index("void\n"):src.index("cEm10::cEm10")].rstrip("\n")], get("move__5cEm10i"))
        check("C++: a constructor with initializers", get("__5cEm10") == ["cEm10::cEm10() : cEm(1), b(2) { h(); }"], get("__5cEm10"))
        check("C++: a function inside its class", len(get("get__5cEm10")) == 1 and "return 1" in get("get__5cEm10")[0], get("get__5cEm10"))
        check("C++: a plain function", get("helper__FiPc") == ["static int helper(int a, char *b) { return '{'; }"], get("helper__FiPc"))
        n = T.substitute(src, "setFindPL__5cEm10", "NEW")
        check("C++: a version takes the place of INCLUDE_ASM", "NEW" in n and "INCLUDE_ASM" not in n)
        h = T.text_hash
        check("C++: the hash covers one function, not layout", h(src, ["helper__FiPc"]) == h(src.replace("h();", "k();").replace(
              "int a, char", "int a,  char"), ["helper__FiPc"]) != h(src.replace("'{'", "'}'"), ["helper__FiPc"]))

        # a unit with one function in C++ and one still in assembly, through the three-step profile
        main = [(n, x[1], x[2]) for n, x in self.src.items() if x[0].name == "main"]
        name, f, s = next((x for x in main if re.fullmatch(r"\w+::[a-z]\w*\([\w ,*]*\)", x[1].demangled)), main[0])
        other = next(x[0] for x in main if x[0] != name)
        d = f.demangled if f.named else name + "()"
        cpp = lambda ops: "%s %s\n{\n    __fn(\"%s\");\n%s\n}\n" % ("void", d, name, "\n".join('    __op("%s");' % o.strip() for o in ops))
        ops = [l for l in s if l.startswith((" ", ".L"))]
        top = ("#define INCLUDE_ASM(d, f) { __fn(#f); __op(\".word 0x00DEC0DE\"); __op(\".word 0\"); }\n"
               "#ifndef UNIT\n#error the unit's flags are missing\n#endif\n")
        p = write("unit.cpp", [top + "INCLUDE_ASM(\"asm/x\", %s);\n" % other + cpp(ops)])
        e, o = self.cli(p, "--all")
        check("C++ unit: only what is C is compared", e == 0 and "1 of 1 functions match" in o, o)
        q = write("unit_v.cpp", ["//== worse\n" + cpp(ops[:-1] + ["andi $2,$2,1", ops[-1]]) + "//== right\n" + cpp(ops)])
        write("unit.cpp", [top + "INCLUDE_ASM(\"asm/x\", %s);\nINCLUDE_ASM(\"asm/x\", %s);\n" % (other, name)])
        e, o = self.cli(p, "--variants", q, "-f", name)
        check("C++ unit: versions in place of INCLUDE_ASM", e == 0 and "best: right" in o and "worse " in o and "ERROR" not in o, o)
        e, o = self.cli(p, "-f", other)
        check("C++ unit: a function still in assembly is not a match", e == 1 and "is not in the object" in o, o)
        write("unit.cpp", [top + "INCLUDE_ASM(\"asm/x\", %s);\n" % other + cpp(ops)])
        import progress as P
        done, bad, lost = P.collect({"units": [{"src": REL + "/unit.cpp", "images": ["main"]}]}, False, os.path.join(WORK, "p2.json"))
        check("C++ unit: progress counts it", list(done) == ["main:0x%x" % f.addr] and not bad and not lost, (done, bad, lost))

    # ---- INCLUDE_ASM in a file of main, and functions that the game does not have
    @staticmethod
    def assemble(name, lines):
        p, o = write(name + ".s", lines), os.path.join(WORK, name + ".o")
        subprocess.run(["mips-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi", "-G0", "-no-pad-sections", "-I", "include", "-o", o, p],
                       cwd=ROOT, check=True)
        with open(o, "rb") as f:
            return f.read()

    @staticmethod
    def stub(n):
        return ".align 3\n.globl %s\n.type %s, @function\n%s:\n    .word 0x00DEC0DE\n    .word 0\n.size %s, 8" % (n, n, n, n)

    def fitted(self, u, body, partial, module=None, say=lambda x: None):
        """tools/deadstrip.py on an object of this assembly -> (its .text, {address: name} of the relocations there)"""
        import deadstrip as D
        z = D.Elf(D.fit(self.assemble("ds", HEAD + body), u.info, lambda a, n: u.m.data[a - u.m.bias:a - u.m.bias + n], partial, module, say))
        at, lo = z.name.index(".text"), u.info["sections"][".text"][0]
        return bytes(z.body[at]), {lo + o: (i & 255, z.sym_name(z.syms[i >> 8])) for o, i in z.rels.get(at, [])}

    def deadstrip(self):
        """A file of main: as INCLUDE_ASM alone it becomes the game's code; a function that is written must be the game's."""
        import deadstrip as D
        import split
        split.split()
        org = self.org["main"]
        img = org.img

        def plain(f):                               # with calls, and without addresses that have no name
            rel = [org.target(a) for a in range(f[1], f[1] + f[2], 4) if img.reloc_at.get(a)]
            return f[2] < 0x200 and len(rel) > 1 and all(t and t[0] == "a" and org.at.get(t[1]) for t in rel) and img.func(f[1]).named
        u, k = next((u, k) for n, _ in split.units() if n not in ("crt0", "lib", "inline") for u in [split.Unit(n)]
                    for k, f in enumerate(u.info["functions"][:-1]) if k and plain(f))
        fs = u.info["functions"][max(0, k - 5):k + 6]         # as if these were a file of their own: a real one can have thousands
        k = min(k, 5)
        u.info.update(functions=fs, sections={".text": (fs[0][1], fs[-1][1] + fs[-1][2])}, inline=[],
                      leftovers=[a for a in u.info.get("leftovers", []) if fs[0][1] <= a < fs[-1][1]])
        lo, text = u.info["sections"][".text"][0], disassemble(img, img.func(fs[k][1]), self.sym(org))
        stubs = [self.stub(f[0]) for f in fs]
        written = stubs[:k] + [".align 3"] + text + stubs[k + 1:]
        i = next(i for i, l in enumerate(text) if re.match(r"    (addiu|daddu|lw|sw|sd) ", l))
        wrong = stubs[:k] + [".align 3"] + text[:i] + ["    addiu $2,$2,77"] + text[i + 1:] + stubs[k + 1:]
        for what, body in (("INCLUDE_ASM alone", stubs), ("one written function", written)):
            code, rel = self.fitted(u, body, True)
            off = [hex(a) for f in fs for a in range(f[1], f[1] + f[2], 4) if a not in rel and code[a - lo:a - lo + 4] != img.read(a, 4)]
            check("deadstrip.py --partial: the game's code, %s" % what, not off and len(code) == fs[-1][1] + fs[-1][2] - lo, off)
            check("deadstrip.py --partial: names stay for the linker, %s" % what, all(rel.values()) and bool(rel) == (body is written), rel)
        # a real file as a whole, with everything that removed functions left in it
        w = next(w for n, _ in split.units() if n not in ("crt0", "lib", "inline") for w in [split.Unit(n)]
                 if len(w.info["functions"]) <= 60 and sum(img.read(a, 4) != bytes(4) for a in w.info["leftovers"]) >= 3)
        rows, left = w.info["functions"], w.info["leftovers"]
        lo, hi = w.info["sections"][".text"]
        code, rel = self.fitted(w, [self.stub(f[0]) for f in rows], True)
        want = img.read(lo, hi - lo)
        off = [hex(lo + i) for i in range(0, len(want), 4) if lo + i not in rel and code[i:i + 4].ljust(4, b"\0") != want[i:i + 4]]
        check("deadstrip.py --partial: a whole file with %d leftovers (%s)" % (len(left), rows[0][0]), not off and len(code) <= len(want), off[:9])
        gone = next(a for a in left if img.read(a, 4) != bytes(4))
        w.info["leftovers"] = [a for a in left if a != gone]
        code, _ = self.fitted(w, [self.stub(f[0]) for f in rows], True)
        check("deadstrip.py --partial: ... one that is not listed is missing", code[gone - lo:gone - lo + 4] == bytes(4), hex(gone))
        extra = ['.section ".gnu.linkonce.t.%s", "ax"' % "extra__Fv", self.stub("extra__Fv").replace(".globl", ".weak"), ".text"]
        for what, body, partial, want in (
                ("a wrong function", wrong, True, "differs from the game"),
                ("a missing function", stubs[:k] + stubs[k + 1:], True, "function %d of the file is %s in the game" % (k + 1, fs[k][0])),
                ("a file that should be complete", stubs, False, " of the file " if u.info["inline"] else "INCLUDE_ASM in a file")):
            try:
                self.fitted(u, body, partial)
                check("deadstrip.py: %s is an error" % what, False)
            except D.Error as x:
                check("deadstrip.py: %s is an error" % what, want in str(x), x)
        self.apart(extra)

    def apart(self, extra):
        """A file of main without -g: its inline functions have sections of their own. The game's are compared; one that the game does not have is
        taken out, with its name, and stays an error when it is used."""
        import deadstrip as D
        import split
        org = self.org["main"]
        img, sym = org.img, self.sym(org)
        v = next(v for n, _ in split.units() if n.startswith("sde_") for v in [split.Unit(n)] if v.info.get("apart") and len(v.info["functions"]) > 1)
        stubs = [self.stub(f[0]) for f in v.info["functions"]]
        say = []
        self.fitted(v, stubs + extra, True, say=say.append)
        check("deadstrip.py: an inline function of a file without -g that the game does not have is named", any(x.startswith("taken out: extra__Fv ") for x in say), say)
        check("deadstrip.py: ... and has no place in the game, so it cannot count", v.info["gone"] == ["extra__Fv"] and "extra__Fv" not in v.info["apart"], v.info["gone"])

        def plain(f):
            rel = [org.target(x) for x in range(f.addr, f.addr + f.size, 4) if img.reloc_at.get(x)]
            return f.named and 16 <= f.size < 0x200 and v.info["apart"].get(f.name) == f.addr and all(t and t[0] == "a" and org.at.get(t[1]) for t in rel)
        g = next(f for f in reversed(img.funcs) if f.name in v.info["once"] and f.name not in [x[0] for x in v.info["inline"] + v.info["functions"]] and plain(f))          # the last ones: behind the libraries
        text = disassemble(img, g, sym)
        i = next(i for i, l in enumerate(text) if re.match(r"    (addiu|daddu|lw|lb|lbu|sw|sd|move|li) ", l))
        own = lambda t: stubs + ['.section ".gnu.linkonce.t.%s", "ax"' % g.name, ".align 3"] + t + [".text"]       # noqa: E731
        try:
            self.fitted(v, own(text), True)
            check("deadstrip.py: an inline function of a file without -g that is the game's", True)
        except D.Error as x:
            check("deadstrip.py: an inline function of a file without -g that is the game's", False, x)
        n = v.info["functions"][0][0]
        call = [".align 3", ".globl %s" % n, ".type %s, @function" % n, n + ":", "    jal extra__Fv", "    nop", ".size %s, 8" % n]
        for what, body, want in (("another word in an inline function of a file without -g", own(text[:i] + ["    addiu $2,$2,77"] + text[i + 1:]), "%s differs from the game" % g.name),
                                 ("a call of an inline function that was taken out", call + stubs[1:] + extra, "extra__Fv is used, but the game has no function of this name")):
            try:
                self.fitted(v, body, True)
                check("deadstrip.py: %s is an error" % what, False)
            except D.Error as x:
                check("deadstrip.py: %s is an error" % what, want in str(x), x)

    # ---- a virtual table of main that has its name in another file
    def second_tables(self):
        """The name of a second copy leads to the first one and the bytes stay; every table that is not the game's is refused."""
        import deadstrip as D
        import split
        m = self.org["main"].img
        names, called = split.tables(), split.Unit("crt0").info["called"]
        end = lambda a: next(x for x in range(a + 12, a + 0x4000, 8) if not m.word(x)) + 4       # noqa: E731
        ro, found = m.sections[".rodata"], []
        whole = m.read(ro[0], ro[1] - ro[0])
        for n, a in names.items():
            if ro[0] <= a < ro[1] and end(a) - a >= 32:
                b = m.read(a, end(a) - a)
                k = whole.find(b, a - ro[0] + 4)
                if k >= 0 and not k & 3 and ro[0] + k not in names.values():
                    found.append((n, a, ro[0] + k, len(b)))
        check("deadstrip.py: the game has second copies of virtual tables", bool(found))
        name, first, second, size = found[0]
        words = [m.word(first + i) for i in range(0, size, 4)]
        good = [called.get(w, "func_%08X" % w) if i & 1 and w else str(w) for i, w in enumerate(words)]

        def fitted(rows, at=second, **more):
            """An object with this table and a pointer to it -> the Elf that is linked"""
            info = {"functions": [], "inline": [], "once": set(), "tables": {}, "leftovers": [], "data": {}, "places": names, "called": called,
                    "sections": {".text": (at, at), ".rodata": (at, at + size), ".data": (0x10, 0x14)}, **more}
            body = [".section .rodata", '.weak "%s"' % name, '.type "%s", @object' % name, '"%s":' % name] + ['    .word "%s"' % w if not w.isdigit() else "    .word " + w for w in rows]
            body = [re.sub(r'"(.*)\+4"', r'"\1"+4', x) for x in body] + ['.size "%s", %d' % (name, 4 * len(rows)), ".data", '    .word "%s"' % name]
            return D.Elf(D.fit(self.assemble("vt", HEAD + body), info, m.read, False))
        for what, e, inside in (("a second copy", fitted(good), False), ("the first one", fitted(good, first), True)):
            s = e.syms[e.symbol(name)]
            r = [e.sym_name(e.syms[i >> 8]) for _, i in e.rels[e.name.index(".data")]]
            check("deadstrip.py: the name of a virtual table, %s" % what, (0 < s[5] < len(e.sh)) == inside and s[3] >> 4 == (D.WEAK if inside else D.GLOBAL) and r == [name], (s, r))
            at = e.name.index(".rodata")
            got = {o: e.sym_name(e.syms[i >> 8]) for o, i in e.rels[at]}
            check("deadstrip.py: the bytes of a virtual table stay, %s" % what, len(e.body[at]) == size and got == {4 * i: x for i, x in enumerate(good) if not x.isdigit()}, got)
        k = next(i for i, w in enumerate(good) if not w.isdigit())
        put = lambda i, x: good[:i] + [x] + good[i + 1:]     # noqa: E731
        other = next(a for n, a in names.items() if ro[0] <= a < ro[1] and end(a) - a == size and m.read(a, size) != m.read(first, size))
        for what, rows, more, want in (
                ("another function", put(k, "other__Fv"), {}, "entry %d is %s in the game, other__Fv in the source" % (k // 2, good[k])),
                ("a place behind the function", put(k, good[k] + "+4"), {}, "in the source"),
                ("no function", put(k, "0"), {}, "entry %d is %s in the game" % (k // 2, good[k])),
                ("another offset of the object", put(k - 1, "8"), {}, "entry %d is" % (k // 2)),
                ("an entry too few", good[:-2], {}, "has 0x%X bytes, 0x%X in the game" % (size - 8, size)),
                ("a function in the last entry", put(len(good) - 1, "other__Fv"), {}, "entry %d is 00000000 in the game" % (len(good) // 2 - 1)),
                ("a name that leads to another table", good, {"places": {**names, name: other}}, "the game has another table"),
                ("a name that leads to another place of the file", good, {"places": {**names, name: second + 4}}, "stands at 0x%X in the game" % (second + 4))):
            try:
                fitted(rows, **more)
                check("deadstrip.py: a virtual table with %s is an error" % what, False)
            except D.Error as x:
                check("deadstrip.py: a virtual table with %s is an error" % what, want in str(x), x)

    # ---- INCLUDE_ASM in a module: the code with the relocations of the module's table
    def module_stubs(self):
        import deadstrip as D
        import modsplit
        import modbuild
        u = next(u for n in self.image.names()[1:] for u in (modsplit.Unit(n, x) for x, _ in modbuild.units(n))
                 if 4 <= len(u.info["functions"]) <= 20 and not u.info["functions"][0][0].startswith("func_")
                 and sum(bool(u.reloc(a)) for f in u.info["functions"] for a in range(f[1], f[1] + f[2], 4)) > 8)
        fs = u.info["functions"]
        names = [f[0] if not f[0].startswith("func_") else "static%d" % k for k, f in enumerate(fs)]
        build = lambda names: self.fitted(u, [self.stub(n) for n in names], True, u)        # noqa: E731
        (code, rel), lo = build(names), fs[0][1]
        want = {a: u.reloc(a)[:2] for f in fs for a in range(f[1], f[1] + f[2], 4) if u.reloc(a)}
        off = [a for f in fs for a in range(f[1], f[1] + f[2], 4) if a not in want and code[a - lo:a - lo + 4] != u.m.read(a, 4)]
        check("deadstrip.py --module: the module's code", not off, off)
        check("deadstrip.py --module: its relocations", len(want) > 8 and rel == want, (rel, want))
        extra = ['.section ".gnu.linkonce.t.extra__Fv", "ax"', self.stub("extra__Fv").replace(".globl", ".weak"), ".text"]
        for bad, text in ((names[:-1], "function %d of the file" % len(names)), (["other__Fv"] + names[1:], "function 1 of the file is " + names[0]),
                          (names + [None], "does not have: extra__Fv")):
            try:
                self.fitted(u, [self.stub(n) for n in names] + extra, True, u) if None in bad else build(bad)
                check("deadstrip.py --module: a wrong function is an error (%s)" % text, False)
            except D.Error as x:
                check("deadstrip.py --module: a wrong function is an error (%s)" % text, text in str(x), x)

    # ---- names that do not exist, and near-copies written from a function that matches
    def names_and_sisters(self):
        import nearest as N
        import similar
        import store
        import types
        org = self.org["main"]
        one = next(f for f in org.img.funcs[300:] if f.named and re.fullmatch(r"\w+::[a-z]\w{8,}\(\)", f.demangled)
                   and sum(g.demangled.lower() == f.demangled.lower() for g in org.img.funcs) == 1)
        short = one.demangled[:-2]
        near = lambda x, **k: [g[0] for g in N.function(x, **k)]                   # noqa: E731
        for what, x in (("a letter left out", short[:-3] + short[-2:]), ("two letters exchanged", short[:-4] + short[-3] + short[-4] + short[-2:]),
                        ("another case", short.split("::")[0] + "::" + short.split("::")[1].upper())):
            check("nearest.py: %s: %s" % (what, x), one.name in near(x), near(x))
        x = "main:0x%x" % (one.addr + 4)
        check("nearest.py: an address inside a function", N.function(x)[0][0] == one.ref, N.function(x))
        e, o = self.cli("main:" + short[:-1], tool="card.py")
        check("card.py: an unknown function: three real names", e == 1 and "did you mean" in o and one.name in o and o.count("\n") == 4, o)
        put(ROOT, REL + "/unit.h", "enum { STATE_WALK, STATE_RUN };\nclass cBase {\n    int m_life;\n};\nclass cOne : public cBase {\n    int m_state;\n};\n")
        text = ("x.cpp:5: `struct cOne' has no member named `m_stat'\nx.cpp:6: `STATE_WLK' undeclared (first use this function)\n"
                "x.cpp:7: `struct cOne' has no member named `m_lif'\n")
        got = N.explain(text, REL + "/unit.h")
        check("nearest.py: members, those of the base too, and constants in the errors of the compiler",
              [g.split("did you mean ")[1].split()[0] for g in got] == ["m_state", "STATE_WALK", "m_life"], got)
        # a match of one working copy is seen in the others
        res = types.SimpleNamespace(match=True, name=one.name, addr=one.addr)
        body = "void %s()\n{\n    done();\n}\n" % short
        self.T.share("src/x.cpp", "int a;\n\n" + body + "int b;\n", res, "main")
        self.T.share("src/x.cpp", body, types.SimpleNamespace(match=False, name="other", addr=1), "main")
        store.matches.cache_clear()
        far = similar.shared()
        check("try.py, similar.py: the text of a match is shared, that of a miss is not", [d["text"] for d in far.values()] == [body]
              and list(far) == [similar.first_copy(one)] and not similar.shared(set(far)), far)
        import image
        import sisters as S
        org = types.SimpleNamespace(img=None)
        facts, S.facts = S.facts, lambda o, f: f.facts
        ops, similar.opstring = similar.opstring, lambda i, f: "x" * len(f.facts)
        S.FILES[:] = []
        try:
            a, b = (types.SimpleNamespace(name=n, facts=f) for n, f in (
                ("open__5cDoori", [{"int": 3}, {"name": "play__4cSndi"}, {"int": 7}, {"int": 7}, {"float": 0x3F800000}, {"string": "door"}]),
                ("shut__5cGatei", [{"int": 3}, {"name": "stop__4cSndi"}, {"int": 8}, {"int": 9}, {"float": 0x40200000}, {"string": "gate"}])))
            t = 'void cDoor::open(int a) { /* 7 door */ snd.play(3); f(7, 1.0f); g(0x7, "door"); }'
            got = S.candidates(t, org, a, org, b, a.name, "", ("", ""))
        finally:
            S.facts, similar.opstring = facts, ops
        check("sisters.py: names, numbers one after the other, floats and strings",
              got[0] == 'void cGate::shut(int a) { /* 7 door */ snd.stop(3); f(8, 2.5f); g(0x9, "gate"); }', got)
        # and with the real compiler: the text of one function of the game gives its near-copy with two other numbers. It is named here
        # (--only), so it does not matter whether the project has finished it; that it is found is checked by itself. The names that the project
        # gives are taken away: a near-copy that became the member of a class would bring the header of the class, which is no C.
        env = {k: v for k, v in os.environ.items() if k not in ("CC_CONFIG", "CC_CACHE")}
        index = similar.index()
        a, b = "main:0x17aea0", "main:0x2376c0"
        group = next(({index["fs"][j][0] for _, j in g} for _, g in similar.clusters(index, 0.85) if a in {index["fs"][j][0] for _, j in g}), set())
        check("similar.py: the near-copy of %s is found" % a, b in group, group)
        put(ROOT, REL + "/sample.c", "void func_0017AEA0(char* p)\n{\n    *(short*)(p + 0x606) = 6;\n}\n")
        bare = ("import runpy, sys; sys.path.insert(0, 'tools'); import given; given.every = lambda root=None: {}; "
                "runpy.run_path('tools/sisters.py', run_name='__main__')")
        r = subprocess.run([sys.executable, "-c", bare, a, "--src", REL + "/sample.c", "--only", b], cwd=ROOT, env=env, capture_output=True, text=True)
        got = {x.split()[1] for x in r.stdout.split("\n") if x.startswith("MATCH ")}
        check("sisters.py: %s gives its near-copy" % a, got == {b}, r.stdout + r.stderr)

    # ---- the compiler search
    def bakeoff(self):
        d = os.path.join(WORK, "samples")
        os.makedirs(d)
        n = [x for x in self.src.items() if x[1][0].name == "main"][:3]
        for k, (name, (org, f, s)) in enumerate(n):
            c = next(i for i, l in enumerate(s) if l.startswith("    jal "))
            write("samples/s%d.s" % k, ["/*@ main:0x%x */" % f.addr] + HEAD + s[:c]
                  + (["#ifdef WORSE", "    nop", "#endif"] if k else []) + s[c:])
        e, o = self.cli(d, "--profile", "selftest", "--grid", "-DWORSE|-DBETTER|-DTHIRD", tool="bakeoff.py")
        rows = [l.split() for l in o.split("\n") if re.match(r"\s+\d+ ", l)]
        check("bakeoff.py: ranking", e == 0 and len(rows) == 2 and rows[0][1] == "3/3" and rows[0][-1] == "-DBETTER"
              and "= selftest  -DTHIRD" in o and rows[1][1] == "1/3" and rows[1][-1] == "-DWORSE", o)
        check("bakeoff.py: what tells two candidates apart", "s1.s" in o and "s2.s" in o and "s0.s" not in o, o)

    # ---- the count
    def progress(self):
        import progress as P
        main, em = ([(n, x[1]) for n, x in self.src.items() if x[0].name == i] for i in ("main", MODULE))
        rows = [dict(image=i, addr="0x%x" % f.addr, size=str(f.size), name=n, unit="u", kind="game", dup_of="")
                for i, fs in (("main", main), (MODULE, em)) for n, f in fs]
        rows += [dict(rows[0], addr="0x1", dup_of="main:" + rows[0]["addr"]), dict(rows[1], addr="0x2", kind="lib"),
                 dict(rows[1], addr="0x3")]
        man = {"units": [{"src": REL + "/same_main.s", "images": ["main"]},
                         {"src": REL + "/same_%s.s" % MODULE, "images": [MODULE]}]}
        memo = os.path.join(WORK, "progress.json")
        for again in (0, 1):
            done, bad, lost = P.collect(man, True, memo)
            t, units = P.count(rows, done)
            size = sum(int(r["size"]) for r in rows[:10])
            want = "progress: %.3f%% of game code in matching C (%s / %s bytes; 10 / 11 functions)" % (
                100.0 * size / (size + int(rows[1]["size"])), format(size, ","), format(size + int(rows[1]["size"]), ","))
            check("progress.py: the line%s" % (" from its cache" if again else ""), P.line(t) == want and not bad and not lost, (P.line(t), want, bad, lost))
        check("progress.py: assembly never counts", P.collect(man, False, memo)[0] == {})
        man["units"][0]["src"] = REL + "/broken.s"
        write("broken.s", HEAD + self.src[main[0][0]][2] + [l if "jal" not in l else "    nop" for l in self.src[main[1][0]][2]])
        done, bad, lost = P.collect(man, True, memo)
        check("progress.py: a C function that does not match is an error", len(bad) == 1 and main[1][0] in bad[0] and len(done) == 6, bad)
        self.not_compared(P, rows, main[1])
        old, P.VECTOR = P.VECTOR, write("vector.csv", ["image,addr,unit,name", "main,%s,u,x" % rows[0]["addr"]])
        c, v = P.split_vector(rows)
        P.VECTOR = old
        done = {P.ref(r["image"], r["addr"]) for r in rows}
        n, m = P.count(c, done)[0], P.count(v, done)[0]
        check("progress.py: a function of the vector list counts apart only", len(v) == 1 and [a + b for a, b in zip(n, m)] == P.count(rows, done)[0]
              and P.apart(m).startswith("apart: 1 / 1 "), (n, m))
        import progress_svg as S
        check("progress_svg.py: reads both lines of progress.py", S.parse(P.line(n)) == list(n) and S.parse_apart(P.apart(m)) == [m[2], m[3], m[0], m[1]],
              (P.line(n), P.apart(m)))

    def not_compared(self, P, rows, one):
        """A static function without a given name is an error that says which line to add."""
        import io
        from contextlib import redirect_stderr, redirect_stdout
        name, f = one
        src = REL + "/static.s"
        text = [re.sub(r"\b%s\b" % re.escape(name), "hidden", l) for l in self.src[name][2] if not l.startswith(".globl")]
        write("static.s", HEAD + text)
        write("manifest.json", [json.dumps({"units": [{"src": src, "images": ["main"]}]})])
        objcmp, unit_range, memo = self.objcmp, P.unit_range, os.path.join(WORK, "static.json")
        names = objcmp.project_names()
        given = names["main"][:]
        line_ = "main,0x%x,hidden" % f.addr

        def count(*more):
            """-> (the result of collect(), the exit code of the script, what it prints)"""
            names["main"][:] = given + list(more)
            self.T._ORG.clear()
            if os.path.exists(memo):
                os.remove(memo)
            shutil.rmtree(os.environ["RESULT_STORE"], ignore_errors=True)
            got = P.collect({"units": [{"src": src, "images": ["main"]}]}, True, memo)
            keep, argv, out = (P.MANIFEST, P.collect), sys.argv, io.StringIO()
            P.MANIFEST, P.collect, sys.argv = os.path.join(WORK, "manifest.json"), lambda m: got, ["progress.py"]
            try:
                with redirect_stderr(out), redirect_stdout(out):
                    code = P.main()
            finally:
                (P.MANIFEST, P.collect), sys.argv = keep, argv
            return got, code, out.getvalue()
        P.unit_range = lambda s: (f.addr, f.addr + f.size) if s == src else unit_range(s)
        try:
            (done, bad, lost), code, out = count()
            check("progress.py: a static function that is not compared", not done and not bad and len(lost) == 1 and lost[0].endswith("/static.csv:  " + line_), (done, bad, lost))
            check("progress.py: that is an error", code == 1 and "C, but not compared: " in out and line_ in out, (code, out))
            (done, bad, lost), code, out = count((f.addr, "hidden"))
            check("progress.py: with its line it is compared", list(done) == [P.ref("main", f.addr)] and not bad and not lost and code == 0, (done, bad, lost, code))
            (done, bad, lost), code, out = count((f.addr, "hidden"), (f.addr + 0x10000, "hidden"))
            check("progress.py: two files with a static function of the same name", list(done) == [P.ref("main", f.addr)] and not bad and not lost, (done, bad, lost))
            k = next(k for k, l in enumerate(text) if re.search(r"\bjal\b", l))
            write("static.s", HEAD + text[:k] + ["    nop"] + text[k + 1:])
            (done, bad, lost), code, out = count((f.addr, "hidden"))
            check("progress.py: a wrong static function", not done and len(bad) == 1 and "hidden" in bad[0] and code == 1, (done, bad, lost, code))
        finally:
            P.unit_range = unit_range
            names["main"][:] = given
            self.T._ORG.clear()

        # which function it is: by the neighbours, or all that it can be
        class Game:
            def resolve(self, n):
                return {"a": 0x100, "asm": 0x140, "z": 0x200}.get(n)
        import types
        org = Game()
        org.img = types.SimpleNamespace(funcs=[types.SimpleNamespace(addr=x, size=16) for x in (0xF0, 0x100, 0x120, 0x130, 0x140, 0x150, 0x200, 0x300)])
        res = [types.SimpleNamespace(name=n, addr=x) for n, x in (("a", 0x100), ("z", 0x200))]

        def names_for(order, static):
            at = {n: (1, 16 * k, 16) for k, n in enumerate(order)}
            obj = types.SimpleNamespace(marks={"asm": at.pop("asm")}, funcs=at, syms=[(n, 0, 16, 2, int(n not in static), 1) for n in order])
            return P.not_compared(obj, org, res, 0x100, 0x300, "config/symbols/u.csv")
        got = names_for(["a", "s1", "inline", "s2", "asm", "s3", "z"], ("s1", "s2", "s3"))
        check("progress.py: static functions by their neighbours", len(got) == 3 and all(g.endswith("  main,%s" % w) for g, w in zip(got, ("0x120,s1", "0x130,s2", "0x150,s3"))), got)
        got = names_for(["a", "s1", "s2", "s4", "asm", "z"], ("s1", "s2", "s4"))
        check("progress.py: static functions that cannot be told apart", len(got) == 3 and all("one of these" in g and "s1 s2 s4" in g for g in got), got)

    def ordinary(self, R, listed):
        """The helpers with ordinary instructions: exactly the text of the list, in its file. Tested with one that is made up here,
        and with every one that the list has."""
        sample = {"HALF": ("include/vu0x.h", 'asm("lwc1 $f4, 0(%1)\\n"\n "mul.s $f4, $f4, $f4\\n"\n "swc1 $f4, 4(%0)" : : "r"(a), "r"(b) : "$f4", "memory")')}
        real, R.ORDINARY = R.ORDINARY, {**sample, **R.ORDINARY}
        for name, rel, stmt in sorted((n, e[0], x) for n, e in R.ORDINARY.items() for x in e[1:]):
            made = "#define %s(x) %s\n" if name in R.MACROS else "inline void %s(int p)\n{\n    %s;\n}\n"
            text = made % (name, stmt)
            other = "include/y.h"                             # not vu0*.h: there every vector helper is allowed
            cases = [("the text of the list", rel, text, ""),
                     ("one changed operand", rel, re.sub(r'(%\d|\$v?f?\d+), ', "$2, ", text, count=1), "another text"),
                     ("one more instruction", rel, re.sub(r'"(?=\s*:|\))', r'\\naddu $2, $3, $4"', text, count=1), "another text"),
                     ("other constraints", rel, text.replace(' : "', ' : "m"(q), "', 1), "another text"),
                     ("another name", rel, text.replace(name, "Another"), ""),
                     ("another header", other, text, ""),
                     ("a source file", "src/u.cpp", text, "")]
            if " : " not in stmt:                             # it has no operands
                cases = [c for c in cases if c[0] not in ("one changed operand", "other constraints")]
            if name not in R.MACROS:
                cases += [("not inline", rel, text.replace("inline ", ""), "not an inline"),
                          ("a second statement", rel, text.replace(";\n}", ";\n    %s;\n}" % stmt), "a second asm"),
                          ("one function of the name too many", rel, text * len(R.ORDINARY[name]), "a second asm")]
            else:
                cases += [("a macro with more", rel, re.sub(r"\(x\) (?=(?:__)?asm)", "(x) y; ", text), "outside"),
                          ("a macro with more behind", rel, text.replace("\n", "; y\n"), "outside")]
            if name in real:
                with open(os.path.join(ROOT, rel), encoding="utf-8") as f:
                    t = f.read()
                k = t.find("#define %s(" % name) if name in R.MACROS else max(t.find("%s%s(" % (c, name)) for c in " &*")
                cases += [("the header itself", rel, t, ""),
                          ("a second one behind it in the header", rel, t.replace("\n#endif", "\ninline void f() {\n    asm(\"nop\");\n}\n\n#endif", 1) if rel.endswith(".h") else t + "\ninline void f() {\n    asm(\"nop\");\n}\n", "")]
                check("check_rules.py: %s stands in %s" % (name, rel), k > 0)
            for what, r, t, want in cases:
                got = list(R.check_asm(r, t, listed))
                ok = not got if what.startswith("the ") else len(got) >= 1 and any(want in g for g in got)
                check("check_rules.py: %s, %s" % (name, what), ok, got)
        rel, stmt = sample["HALF"]
        text = "inline void HALF(int p)\n{\n    %s;\n}\n" % stmt
        for a, b in ((' : "$f4", "memory"', ' : "memory"'), (', "memory"', ""), ("asm(", "asm volatile("), ("4(%0)", "8(%0)"),
                     ('"r"(a), "r"(b)', '"r"(b), "r"(a)'), ("mul.s", "add.s")):
            got = list(R.check_asm(rel, text.replace(a, b, 1), listed))
            check("check_rules.py: a helper with %s for %s" % (b or "nothing", a), a in text and len(got) == 1 and "another text" in got[0], got)
        R.ORDINARY = real

    def whole(self, R, listed):
        """The functions of WHOLE: by name, in their file, with exactly the text of the source. Every one of them, as it stands in src/."""
        for name, (rel, _) in sorted(R.WHOLE.items()):
            with open(os.path.join(ROOT, rel), encoding="utf-8") as f:
                t = f.read()
            _, a, _, e = next(d for d in R.functions(R.blank(t)) if d[0] == name)
            text = t[a:e + 1].lstrip()
            k = text.index("__asm__")
            stmt = text[k:text.index(");", k) + 2]
            for what, r, x, want in (
                    ("the text of the source", rel, text, ""),
                    ("other white space", rel, text.replace("\n    ", "\n\t"), ""),
                    ("one changed register", rel, re.sub(r"\$(?:vf|f)?\d+\b|0b\b", "$vf31", text, count=1), "another text"),
                    ("one more instruction", rel, re.sub(r'(__volatile__\(\s*)"', r'\1"addu $2, $3, $4\\\\n"\n"', text, count=1), "another text"),
                    ("one instruction less", rel, re.sub(r'(__volatile__\(\s*)"[^"]*"\s*', r"\1", text, count=1), "another text"),
                    ("another clobber", rel, text.replace(");", ', "memory");', 1), "another text"),
                    ("without volatile", rel, text.replace(" __volatile__", "", 1), "another text"),
                    ("a name that is not listed", rel, text.replace(name + "(", "Another("), "include/vu0"),
                    ("another file", "src/u.cpp", text, "include/vu0"),
                    ("a file of the modules with the same name", rel.replace("src/", "src/modules/"), text, "include/vu0"),
                    ("a header", "include/x.h", text, "include/vu0"),
                    ("a second statement", rel, text.replace(stmt, stmt + "\n    " + stmt), "one asm block"),
                    ("control flow around it", rel, text.replace("__asm__", "if (gX) __asm__", 1), "one asm block")):
                got = list(R.check_asm(r, x, listed))
                ok = not got if not want else len(got) >= 1 and any(want in g for g in got)
                check("check_rules.py: %s of WHOLE, %s" % (name, what), ok and (what.startswith("the text") or x != text or r != rel), got)
        with open(os.path.join(ROOT, "config", "functions.csv"), newline="", encoding="utf-8") as f:
            rows = list(csv.DictReader(f))
        got = list(R.check_whole(rows))
        check("check_rules.py: WHOLE is in the game", not got, got)
        other = next(r["name"].split("__")[0] for r in rows if r["image"] == "main" and r["kind"] == "game" and not r["name"].startswith("func_"))
        real, R.WHOLE = R.WHOLE, {**R.WHOLE, "Nothing": ("src/nothing.cpp", ""), other: ("src/nothing.cpp", "")}
        got = list(R.check_whole(rows))
        R.WHOLE = real
        check("check_rules.py: a name of WHOLE that the game does not have, or not in that file", len(got) == 2 and "Nothing" in got[0] and other in got[1], got)
        import progress as P
        c, v = P.split_vector(rows)
        check("progress.py: each function of the two lists counts apart, once", len(v) == len(R.vector_list()) + len(R.WHOLE) and len(c) + len(v) == len(rows)
              and not any(R.is_whole(r) for r in c) and all(r["kind"] == "game" and not r["dup_of"] for r in v), (len(c), [r["name"] for r in v]))

    def made(self):
        """classes.py: the size of an object whose constructor stands in the code of the function that makes it."""
        import classes
        import classflow as cf
        import demangle
        import image
        img = image.load("r007")
        cf.K = K = cf.Known()
        facts = {k: {} for k in cf.FACTS}
        cf.Walk(img, next(f for f in img.funcs if f.name == "R007Init__Fv"), facts).run()
        got = classes.made(facts, K, demangle)
        check("classes.py: the size given to operator new, with a call of the constructor", {k: list(v) for k, v in got.items()} == {"Poker": [18592]}, got)
        K.vptr = {"cItem": 0x998}                   # the constructor in the code itself: only the store of the virtual table tells the class
        for off, want in ((0x998, [0x9A0]), (0x10, [])):
            got = classes.made({"made": {("main:0x100", 0x9A0): {(off, "_vt$5cItem")}}}, K, demangle)
            check("classes.py: the same without a call, the table stored at 0x%x" % off, list(got.get("cItem", ())) == want, got)

    @staticmethod
    def headers(R):
        """check_rules.twice(): what two headers declare."""
        one = """#ifndef A_H
#define A_H
#include "x.h"
class cFwd;
struct S { int a, b; };
typedef struct { int q; } T1, *pT1;
typedef void (*Fn)(int, int);
enum eK { K_A, K_B = 3, K_C = M(1, 2), };
enum { ANON = 1 };
extern "C" { void f(int); extern int gA; int g(void); }
extern "C" void ff();
extern cFwd gX, *gpX, arr[3][4];
static const float PI = 3.0f;
const int tab[] = { 1, 2, 3 };
inline int foo(int a = 3) { return a; }
template <class T> class cList { T a; int b; };
template <> class cList<int> { int c; };
extern void (*pCall)(int);
class cY : public cX { public: enum eIn { I_A }; int m; virtual void v() { int q; } } __attribute__((aligned(16)));
namespace N { struct In { int a; }; extern int gN; }
struct cX *getX();
#define MAX(a, b) \\
   ((a))
#define HERE 1
#undef HERE
/* struct Text { int a; }; */
#endif
"""
        want = "A_H MAX S T1 pT1 Fn eK K_A K_B K_C ANON gA gX gpX arr PI tab cList pCall cY N::In N::gN".split()
        got = [n for _, n, _ in R.declared(one)]
        check("check_rules.py: what a header declares", sorted(got) == sorted(want), sorted(set(got) ^ set(want)))
        for what, text, bad in (
                ("a type", "\n\nstruct S\n{\n    int c;\n};\n", "include/b.h:3: type S is declared in include/a.h:5 too"),
                ("a type as a typedef", "typedef int S;\n", "type S"), ("an enum", "enum eK { OTHER };\n", "type eK"),
                ("a constant of an enum", "enum eOther {\n    K_B\n};\n", "K_B"), ("a macro", "#define MAX(x, y) 0\n", "macro MAX"),
                ("a global", "extern int gX;\n", "gX is"), ("a global in extern C", 'extern "C" {\nextern int gA;\n}\n', "gA is"),
                ("a type in a namespace", "namespace N { class In { }; }\n", "type N::In"),
                ("only announced", "class cY;\nstruct S;\nvoid use(struct S *p, cY &q);\n", ""), ("a function", "void ff();\nint foo(int a);\n", ""),
                ("the same name in another namespace", "namespace M { struct In { int b; }; }\n", ""),
                ("a class of that name in another class", "class cZ { struct S { int b; }; enum eIn { I_A }; int gX; };\n", ""),
                ("a parameter and a local of that name", "inline int h(int gX) { int gA = gX; return gA; }\n", ""),
                ("a macro for a moment", "#define HERE 2\nextern int q[HERE];\n#undef HERE\n", "")):
            got = R.twice({"include/a.h": one, "include/b.h": text, "src/c.cpp": one})
            check("check_rules.py: two headers declare " + what, (not got) if not bad else len(got) == 1 and bad in got[0], got)
        head = {os.path.relpath(p, ROOT): tree_read(p).decode() for p in tree_files(os.path.join(ROOT, "include"))}
        check("check_rules.py: the headers as they are", not R.twice(head), R.twice(head))

    def unused_static(self):
        """check_rules.in_game(): a static function without a user is right only when the comparison finds it at its own place,
        in every module that has the file."""
        import types
        import check_rules as R
        T = self.T
        old = {n: getattr(T, n) for n in ("module_file", "build", "places", "evaluate")}
        at = {"task__Fv": 0x100, "other__Fi": 0x140}
        result = lambda **k: types.SimpleNamespace(**{**dict(match=True, addr=0x100), **k})
        for what, name, images, where, res, want in (
                ("right", "task", ["a", "b"], at, {}, True), ("a wrong one", "task", ["a"], at, {"a": result(match=False)}, False),
                ("wrong in the second module", "task", ["a", "b"], at, {"b": result(match=False)}, False),
                ("at another place", "task", ["a"], at, {"a": result(addr=0x140)}, False), ("one too many in the file", "task", ["a"], {}, {}, False),
                ("a name that is not there", "nothing", ["a"], at, {}, False), ("a file of no module", "task", [], at, {}, False)):
            T.module_file = lambda p, images=images: images
            T.build = lambda *k: (None, None)
            T.places = lambda *k, where=where, **kk: where
            T.evaluate = lambda p, ours, im, home=None, res=res: (None, [res.get(im, result())], [], [])
            try:
                got = R.in_game("src/modules/x.cpp", name)
            finally:
                for n, f in old.items():
                    setattr(T, n, f)
            check("check_rules.py: a static function without a user, compared: " + what, got is want, got)

    # ---- where asm may stand
    def rules(self):
        import check_rules as R
        good = 'asm("lqc2 vf20, %1\\n"\n "vadd.xyz vf22, vf20, vf21x\\n"\n "sqc2 vf22, 0x10(%0)" : : "r"(a), "m"(*b) : "memory");'
        inl = "extern \"C\" {\ninline void F(Vec *a, const Vec *b)\n{\n    %s\n}\n}\n"
        fun = "f32 cX::Whole(Vec *a, Vec *b) const\n{\n    f32 r;\n    %s\n    return r;\n}\n"
        listed = {("u", "Whole")}
        for what, rel, text, want in (
                ("helper", "include/vu0x.h", inl % good, ""),
                ("helper that is not inline", "include/vu0x.h", (inl % good).replace("inline ", ""), "not an inline"),
                ("helper in another header", "include/x.h", inl % good, "include/vu0"),
                ("whole function of the list", "src/u.cpp", fun % good, ""),
                ("whole function not in the list", "src/v.cpp", fun % good, "include/vu0"),
                ("two blocks", "src/u.cpp", fun % (good + good), "one asm block"),
                ("control flow around it", "src/u.cpp", fun % ("if (a) " + good), "one asm block"),
                ("block in ordinary code", "src/u.cpp", "void G()\n{\n    int i = 0;\n    %s\n}\n" % good, "include/vu0"),
                ("outside of a function", "src/u.cpp", 'asm("vnop");\n', "outside"),
                ("ordinary instruction", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "addu $2, $3, $4"), "is not a vector"),
                ("pointer moved on", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "addiu %0, %0, 16"), ""),
                ("addition", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "addiu %0, %0, 4"), "is not a vector"),
                ("call", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "jal F"), "is not a vector"),
                ("symbol", "include/vu0x.h", inl % good.replace("0x10(%0)", "%lo(gX)(%0)"), "operand"),
                ("directive", "include/vu0x.h", inl % good.replace("vadd.xyz", ".set noreorder; vadd.xyz"), "is not a vector"),
                ("nothing for the vector unit", "include/vu0x.h", inl % 'asm("lq $8, 0(%0)\\n sq $8, 0(%1)" : : "r"(a), "r"(b));', "can produce"),
                ("comment and string", "src/u.cpp", '/* asm("x") */ const char *s = "asm(1)";\n', "")):
            got = list(R.check_asm(rel, text, listed))
            check("check_rules.py: " + what, (not got) if not want else (len(got) >= 1 and any(want in g for g in got)), got)
        real, R.CONTROL = R.CONTROL, {"WaitDma": "bc0t 1f; 0:; nop; nop; nop; nop; bc0f 0b; nop; 1:"}
        dma = "inline void WaitDma()\n{\n    asm volatile(\"bc0t 1f\\n\"\n \"0:\\nnop\\nnop\\nnop\\nnop\\nbc0f 0b\\nnop\\n1:\");\n}\n"
        for what, rel, text, want in (
                ("control function", "include/eectrl.h", dma, ""),
                ("control function with clobbers", "include/eectrl.h", dma.replace('1:"', '1:" : : : "$2", "$6"'), ""),
                ("control function in another header", "include/x.h", dma, "include/vu0"),
                ("control function in a source file", "src/u.cpp", dma, "include/vu0"),
                ("control function in a vector header", "include/vu0x.h", dma, "is not a vector"),
                ("control function that is not inline", "include/eectrl.h", dma.replace("inline ", ""), "not an inline"),
                ("control function with one more instruction", "include/eectrl.h", dma.replace("bc0f 0b", "bc0f 0b\\naddu $2, $3, $4"), "other instructions"),
                ("control function with an operand", "include/eectrl.h", dma.replace('1:"', '1:" : : "r"(p)'), "other instructions"),
                ("unknown control function", "include/eectrl.h", dma.replace("WaitDma", "Wait"), "not one of"),
                ("vector block in the control header", "include/eectrl.h", inl % good, "not one of")):
            got = list(R.check_asm(rel, text, listed))
            check("check_rules.py: " + what, (not got) if not want else (len(got) >= 1 and any(want in g for g in got)), got)
        R.CONTROL = real
        self.ordinary(R, listed)
        self.whole(R, listed)
        both = "#define M(x) y(x)\n" + inl % good
        got = list(R.check_asm("include/vu0x.h", both, listed)) + list(R.check_asm("include/vu0x.h", both.replace("inline ", ""), listed))
        check("check_rules.py: a macro in front of a helper", len(got) == 1 and "asm in F, which is not" in got[0], got)
        main = self.src[next(n for n, x in self.src.items() if x[0].name == "main")][1]
        got = list(R.check_list([dict(image="main", addr="0x%x" % main.addr, unit="u", name=main.name)]))
        check("check_rules.py: ordinary code on the list", len(got) == 1 and "ordinary" in got[0], got)
        got = list(R.check_list(R.vector_list()))
        check("check_rules.py: the list", not got, got)
        # notes about the work in a comment
        for c in ("Next idea: the value in a variable of its own", "the game stores the kind first, ours after it", "not tried: a loop", "97.3%, order only",
                  "91 %, 116 of 116", "p gets $s2", "the game has 42 instructions here", "the permuter finds nothing", "parked"):
            check("check_rules.py: the comment `%s`" % c, R.PROCESS.search("/* %s */" % c))
        for c in ("The polygon that was hit the last time is tried first.", "the game has no else here", "50% of the damage", "20%, 40% and 60% of the life", "The game loads the next room.",
                  "in the order of the buttons only", "colours, hours and yours", "FAKE: the compiler makes one address of the three",
                  "the GS register ALPHA for it", "$ in a name"):
            check("check_rules.py: the ordinary comment `%s`" % c, not R.PROCESS.search("/* %s */" % c), R.PROCESS.search("/* %s */" % c))
        for c in ("does not match yet", "/* matches the original binary */", "a loop: only so it is byte-identical", "see tools/try.py", "TODO", "first draft of the function",
                  "Matching version", "written like this for the match.", "this does not match", "variants.py finds it", "from splat"):
            check("check_rules.py: the comment `%s`" % c, R.process_word("/* %s */" % c))
        for c in ("Does the pad match the pattern?", "the number of the match", "The colours have to match those of the room.", "He waits until the match with the boss begins.",
                  "FAKE: without the variable the loop does not match", "draft of air", "the original position", "matches the name with the table", "a tool for the player",
                  "The batch of polygons", "a lane of the road", "the original matrix comes back"):
            check("check_rules.py: the ordinary comment `%s`" % c, not R.process_word("/* %s */" % c), R.process_word("/* %s */" % c))
        for c in ("FAKE: see tools/try.py", "FAKE: next idea a loop"):
            check("check_rules.py: a FAKE comment is no excuse for `%s`" % c, R.process_word("/* %s */" % c))
        self.headers(R)
        # functions that the game does not have
        names = {"main": ["Kept__Fi", "Turn__2cXi", "__2cX", "Turn__C2cYi", "plain", "func_00123450",
                          "__Q22cX3cIn", "Turn__Q22cX3cIni", "Turn__CQ32cX3cIn5cDeepi", "__Q32cX3cIn5cDeepi"], MODULE: ["InModule__Fi", "func_00000040"]}
        with open(os.path.join(ROOT, "config", "module_units.csv"), newline="", encoding="utf-8") as f:       # a source file of that module, whichever there is
            unit = next(r["unit"] for r in csv.DictReader(f) if r["modules"].split() == [MODULE])
        body = "(int a)\n{\n    return;\n}\n"
        guess = "/* What it does.\n   GUESS: the game removed this function; known is only its text. */\n"
        for what, rel, text, want, waits in (
                ("a function of the game", "src/u.cpp", "void Kept" + body, "", 0),
                ("a member and a constructor of the game", "src/u.cpp", "void cX::Turn" + body + "cX::cX" + body + "void cY::Turn" + body.replace(")", ") const", 1), "", 0),
                ("a nested class: constructor and member", "src/u.cpp", "cX::cIn::cIn" + body + "void cX::cIn::Turn" + body, "", 0),
                ("a class nested twice: constructor and member", "src/u.cpp", "cX::cIn::cDeep::cDeep" + body + "int cX::cIn::cDeep::Turn(int a) const {\n}\n", "", 0),
                ("a nested type as the result", "src/u.cpp", "cX::cIn cX::Turn" + body + "cX::cIn *cX::cIn::Turn" + body, "", 0),
                ("the constructor of a nested class that the game does not have", "src/u.cpp", "cX::cOut::cOut" + body, "neither a name", 0),
                ("the same class in another one", "src/u.cpp", "cY::cIn::cIn" + body, "neither a name", 0),
                ("the same class outside of the other one", "src/u.cpp", "cIn::cIn" + body, "neither a name", 0),
                ("a constructor of the outer class alone", "src/u.cpp", "cX::cIn::cX" + body, "neither a name", 0),
                ("a removed member of a nested class", "src/u.cpp", "void cX::cIn::Gone" + body, "neither a name", 0),
                ("a member of the outer class in the nested one", "src/u.cpp", "void cX::cIn::Kept" + body, "neither a name", 0),
                ("a removed function", "src/u.cpp", "void Gone" + body, "config/symbols/u.csv", 0),
                ("a removed function in C", "src/u.c", "void Gone" + body, "neither a name", 0),
                ("a removed member with the name of another class's", "src/u.cpp", "void cZ::Turn" + body, "neither a name", 0),
                ("a removed member with the name of a function", "src/u.cpp", "void cX::Kept" + body, "neither a name", 0),
                ("a removed function with its mark", "src/u.cpp", guess + "void Gone" + body, "", 0),
                ("the mark of the function before", "src/u.cpp", guess + "void Gone" + body + "void Gone2" + body, "Gone2", 0),
                ("a function by its address", "src/u.c", "void func_00123450" + body, "", 0),
                ("the address of no function", "src/u.c", "void func_00123454" + body, "neither a name", 0),
                ("a file in a folder", "src/st0/u.cpp", "void Gone" + body, "config/symbols/st0/u.csv", 0),
                ("a function of a module", "src/modules/%s.cpp" % unit, "void InModule" + body + "void func_00000040" + body, "", 0),
                ("a removed function of a module", "src/modules/%s.cpp" % unit, "void Kept" + body, "%s,0xADDR,name` in config/symbols/modules/%s.csv" % (MODULE, unit), 0),
                ("a file that no module has", "src/modules/noSuchUnit.cpp", "void InModule" + body, "neither a name", 0),
                ("a static function with a user", "src/u.cpp", "static void own" + body + "void Kept(int a)\n{\n    own(a);\n}\n", "", 0),
                ("a static function declared first", "src/u.cpp", "static void own(int a);\nvoid Kept(int a)\n{\n    own(a);\n}\nvoid own" + body, "", 0),
                ("a static function without a user", "src/u.cpp", "static void own" + body, "nothing in the source uses it", 0),
                ("the same in a module", "src/modules/u.cpp", "static void own" + body, "nothing in the source uses it", 0),
                ("the same with its mark", "src/modules/u.cpp", guess + "static void own" + body, "", 0),
                ("the same in a file that is not complete", "src/u.cpp", "static void own" + body + "INCLUDE_ASM(Kept__Fi);\n", "", 1),
                ("an inline function of a header without a user", "include/u.h", "inline void own" + body, "", 1),
                ("an inline function of a class", "include/u.h", "class cX {\n    void own" + body + "};\n", "", 0),
                ("a name only in a comment", "src/u.cpp", "static void own" + body + "/* own */\n", "nothing in the source uses it", 0)):
            got, wait = R.invented({rel: text}, names)
            ok = (not got if not want else len(got) == 1 and want in got[0]) and len(wait) == waits
            check("check_rules.py: " + what, ok, (got, wait))
        # a static function without a user whose code the game has: only the comparison shows it
        own, asked = "static void own" + body, []

        def shown(ok):
            return lambda p, n: asked.append((p, n)) or ok
        for what, rel, text, ok, want, ask in (
                ("a static function without a user that the game has", "src/modules/u.cpp", own, True, 0, 1),
                ("the same when the comparison does not show it", "src/modules/u.cpp", own, False, 1, 1),
                ("the same in main, where the linker removes it", "src/u.cpp", own, True, 1, 0),
                ("the same as an inline function", "src/modules/u.cpp", own.replace("static", "static inline"), True, 1, 0),
                ("a text that claims it", "src/modules/u.cpp", "/* The game has this function, MATCH. */\n" + own, False, 1, 1)):
            del asked[:]
            got, wait = R.invented({rel: text}, names, shown(ok))
            check("check_rules.py: " + what, len(got) == want and not wait and asked == [("src/modules/u.cpp", "own")] * ask, (got, wait, asked))
        self.unused_static()
        self.made()
        got, wait = R.invented({"src/u.cpp": "void Gone" + body}, None)
        check("check_rules.py: removed functions without the game's files", not got and not wait, (got, wait))


if __name__ == "__main__":
    sys.exit(main())
