#!/usr/bin/env python3
"""Copies of the compiler that never use the instruction pattern `extzv` (a load that need not be aligned), to compare with (process/leads/stl_sort.md).

    tools/dk.sh python3 process/tools/no_extzv.py          build/exp/: E (this change alone), 2 and 12 (the rules of tools/late_loads.py), 2E, 12E
    tools/dk.sh env CC_CONFIG=/work/build/exp/E.json python3 tools/try.py src/cGameObj.cpp --all --no-log

Nothing of the build uses them.
"""
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT)
sys.path.insert(0, 'tools')
import late_loads as L  # noqa: E402

REFUSE = 0x50ED43 - 0x400000            # in gen_extzv: "the first bit is that of a byte: go on"; without the jump it always refuses


def refused(data):
    if data[REFUSE:REFUSE + 2] != b'\x74\x0b':
        raise ValueError('not build 1.36')
    return data[:REFUSE] + b'\x90\x90' + data[REFUSE + 2:]


def main():
    with open(L.FROM, 'rb') as f:
        data = f.read()
    two, both = data.replace(L.WIDTHS, L.NEVER), L.changed(data)
    os.makedirs('build/exp', exist_ok=True)
    with open('config/compiler.json', encoding='utf-8') as f:
        text = f.read()
    for name, program in {'E': refused(data), '2': two, '2E': refused(two), '12': both, '12E': refused(both)}.items():
        path = 'build/exp/cc_%s.exe' % name
        with open(path, 'wb') as f:
            f.write(program)
        conf = json.loads(text)
        for step in conf['profiles'][conf['default']]['steps']:
            if step['name'] == 'cc1plus':
                step['cmd'][0] = path
        with open('build/exp/%s.json' % name, 'w') as f:
            json.dump(conf, f)
    print('build/exp: E, 2, 2E, 12, 12E')


if __name__ == '__main__':
    main()
