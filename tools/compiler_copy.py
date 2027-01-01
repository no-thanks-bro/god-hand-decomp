#!/usr/bin/env python3
"""The program that all C++ files are compiled with: a copy of cc1plus.exe of SN's build 1.36 with two bytes changed.

    python3 tools/compiler_copy.py      makes the copy when it is missing or damaged, and names it

Nobody has to call it: tools/dk.sh does the same before every command (tools/look.py). The copy is
tools/compilers/ee-gcc2.95.3-136-no-extzv/cc1plus.exe, beside the compiler, outside of git like it. The original,
tools/compilers/ee-gcc2.95.3-136/, is only read. Both are known by their sha1; tools/cc.py and tools/tree.py ask for
that of the copy before they use it.

What is changed: gen_extzv, the function of GCC that writes the instruction pattern "extzv". The pattern takes bits out of
memory that need not be aligned, here 8 bytes at once. The function gives up for some operands, and the compiler then puts
the value together from two halves. A jump decides it: "the bits begin at a byte: go on". Two bytes (nop; nop) take the
place of the jump, so the function always gives up, and the pattern is never used. Nothing else is different.

Why, and what is known about it: docs/compiler.md.
"""
import hashlib
import json
import os
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FROM = "tools/compilers/ee-gcc2.95.3-136/lib/gcc-lib/ee/2.95.3/cc1plus.exe"
COPY = "tools/compilers/ee-gcc2.95.3-136-no-extzv/cc1plus.exe"         # the default profile of config/compiler.json names it
SHA1_FROM = "2e7192cd633a2a04f2a78fe84e4ac0fdbd6867ad"
SHA1_COPY = "7c8901e2b0d07e2f88e46a984bd56f20f0ed7cdc"
PLACE = 0x50ED43 - 0x400000                     # in the file; the program is loaded at 0x400000
JUMP, NOPS = b"\x74\x0b", b"\x90\x90"           # je +11; nop, nop


def changed(data):
    """The contents of the original -> those of the copy. Raises ValueError."""
    if hashlib.sha1(data).hexdigest() != SHA1_FROM:
        raise ValueError("%s is not that of build 1.36 (sha1)" % FROM)
    if data[PLACE:PLACE + 2] != JUMP:
        raise ValueError("%s: the place to change is not as expected" % FROM)
    data = data[:PLACE] + NOPS + data[PLACE + 2:]
    if hashlib.sha1(data).hexdigest() != SHA1_COPY:
        raise ValueError("the copy of %s is not as expected (sha1)" % FROM)
    return data


def read(path):
    try:
        with open(path, "rb") as f:
            return f.read()
    except OSError:
        return b""


def wrong(root=ROOT):
    """Why the copy cannot be used ('' = it is right)."""
    data = read(os.path.join(root, COPY))
    if hashlib.sha1(data).hexdigest() == SHA1_COPY:
        return ""
    return "%s is %s (the next call of tools/dk.sh makes it from that of tools/get_compilers.sh)" % (COPY, "not the right one" if data else "missing")


def make(root=ROOT):
    """The copy, made anew when it is missing or damaged -> its path in the repo. Raises ValueError or OSError."""
    if wrong(root):
        data, dst = changed(read(os.path.join(root, FROM))), os.path.join(root, COPY)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        fd, tmp = tempfile.mkstemp(dir=os.path.dirname(dst))        # several may do this at the same time
        try:
            with os.fdopen(fd, "wb") as f:
                f.write(data)
            os.chmod(tmp, 0o755)
            os.replace(tmp, dst)
        except OSError:
            os.remove(tmp)
            if wrong(root):                     # Windows does not replace a file that another one reads just now
                raise
    return COPY


def cc1plus(root=ROOT):
    """The cc1plus that the C++ files are compiled with (the default profile of config/compiler.json) -> its full path."""
    with open(os.path.join(root, "config", "compiler.json"), encoding="utf-8") as f:
        conf = json.load(f)
    prof = conf["profiles"][conf["default"]]
    exe = next(s["cmd"][0] for s in prof["steps"] if s["cmd"][0].endswith("cc1plus.exe"))
    if exe == COPY and wrong(root):
        sys.exit(wrong(root))
    return os.path.join(root, exe.replace("{dir}", os.path.join(root, "tools", "compilers", prof["path"])))


if __name__ == "__main__":
    try:
        print(make())
    except (OSError, ValueError) as e:
        sys.exit("compiler_copy.py: %s" % e)
