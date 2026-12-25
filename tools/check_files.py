#!/usr/bin/env python3
"""Compare the rebuilt files (build/out/) with the game's: config/checksums.sha1, all 82 of them.

    tools/dk.sh python3 tools/check_files.py

A file must have the game's hash; a missing one is an error. For a wrong file the first different places are
shown with their unit and symbol.
Last line: "files: 82 of 82 identical".
Exit 0 only when nothing is wrong.
"""
import bisect
import hashlib
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'build', 'out')
sys.path.insert(0, os.path.join(ROOT, 'tools'))


def show(name):
    """Where a wrong file differs."""
    with open(os.path.join(OUT, name), 'rb') as f:
        new = f.read()
    with open(os.path.join(ROOT, 'disc', name), 'rb') as f:
        old = f.read()
    if len(new) != len(old):
        print('  %s: %d bytes, the original has %d' % (name, len(new), len(old)))
    diff = [i for i in range(0, min(len(new), len(old)), 4) if new[i:i + 4] != old[i:i + 4]]
    print('  %s: %d different words' % (name, len(diff)))
    if name != 'SLUS_215.03':
        show_module(os.path.basename(name)[:-4], diff, new, old)
        return
    import image
    import split
    m = image.load('main')
    starts = sorted((r[0], u, s) for u, d in split.units() for s, r in d.items())
    last = shown = None
    for i in diff:
        a = i + m.bias
        s = m.section(a)
        k = bisect.bisect_right(starts, (a, '~')) - 1
        unit = starts[k][1] if s and s != '.sndata' and k >= 0 else '-'
        key = (unit, s, m.label(a).split('+')[0])
        if key != last:
            last, shown = key, (shown or 0) + 1
            if shown > 12:
                print('    ...')
                break
            print('    0x%08X  %s %s  %s  is %s, should be %s' % (
                a, unit, s or 'file 0x%x' % i, m.label(a), new[i:i + 4][::-1].hex(), old[i:i + 4][::-1].hex()))


def show_module(name, diff, new, old):
    """The first different functions and variables of a module; without any: the tables behind the image."""
    import image
    import modbuild
    m, end = image.load(name), modbuild.image_end(name)
    starts = sorted((r[0], u, s) for u, d in modbuild.units(name) for s, r in d.items())
    seen = []
    for i in diff:
        k = bisect.bisect_right(starts, (i, '~')) - 1
        w = 'the header' if i < 0x80 else '%s %s  %s' % (*starts[k][1:], m.label(i).split('+')[0]) if i < end else \
            'behind the image: %s' % next((t for t, a in (
                ('own relocations', m.header['local_relocs']), ('symbols', m.header['symbols'][0]),
                ('imported relocations', m.header['relocs'][0])) if i >= a), 'names')
        if w not in seen:
            seen.append(w)
            if len(seen) > 12:
                print('    ...')
                break
            print('    0x%05X  %s  is %s, should be %s' % (i, w, new[i:i + 4][::-1].hex(), old[i:i + 4][::-1].hex()))
    if seen and all(w.startswith('behind') or w == 'the header' for w in seen):
        print('    (the image is right: a relocation or a symbol differs)')


def main():
    if len(sys.argv) > 1:
        print(__doc__)
        return 0
    with open(os.path.join(ROOT, 'config', 'checksums.sha1')) as f:
        want = [line.split() for line in f if line.strip()]
    good, wrong = 0, 0
    for sha, name in want:
        p = os.path.join(OUT, name)
        if not os.path.exists(p):
            wrong += 1
            print('MISSING ' + name)
            continue
        with open(p, 'rb') as f:
            new = f.read()
        if hashlib.sha1(new).hexdigest() == sha:
            good += 1
        else:
            wrong += 1
            print('WRONG ' + name)
            show(name)
    print('files: %d of %d identical%s' % (good, len(want), ', %d WRONG' % wrong if wrong else ''))
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
