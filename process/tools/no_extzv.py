#!/usr/bin/env python3
"""Copies of the compiler that never use the instruction pattern `extzv` (a load that need not be aligned), to compare with (process/leads/stl_sort.md).

    tools/dk.sh python3 process/tools/no_extzv.py          build/exp/: 0 (build 1.36 as it is), E (this change alone), 2 and 12 (the rules of tools/late_loads.py), 2E, 12E
    tools/dk.sh env CC_CONFIG=/work/build/exp/E.json python3 tools/try.py src/cGameObj.cpp --all --no-log

E is the compiler of the build since 1 January 2027 (tools/compiler_copy.py); the others are only to compare with.
"""
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT)
sys.path.insert(0, 'tools')
import compiler_copy as C  # noqa: E402
import late_loads as L  # noqa: E402


def refused(data):
    if data[C.PLACE:C.PLACE + 2] != C.JUMP:
        raise ValueError('not build 1.36')
    return data[:C.PLACE] + C.NOPS + data[C.PLACE + 2:]


def main():
    with open(L.FROM, 'rb') as f:
        data = f.read()
    two, both = data.replace(L.WIDTHS, L.NEVER), L.changed(data)
    os.makedirs('build/exp', exist_ok=True)
    with open('config/compiler.json', encoding='utf-8') as f:
        text = f.read()
    for name, program in {'0': data, 'E': refused(data), '2': two, '2E': refused(two), '12': both, '12E': refused(both)}.items():
        path = 'build/exp/cc_%s.exe' % name
        with open(path, 'wb') as f:
            f.write(program)
        conf = json.loads(text)
        for step in conf['profiles'][conf['default']]['steps']:
            if step['name'] == 'cc1plus':
                step['cmd'][0] = path
        with open('build/exp/%s.json' % name, 'w') as f:
            json.dump(conf, f)
    print('build/exp: 0, E, 2, 2E, 12, 12E')


if __name__ == '__main__':
    main()
