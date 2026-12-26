#!/usr/bin/env python3
"""Tests of the names and units in tools/card.py and image.find(): tools/dk.sh python3 tools/test_card.py"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import card  # noqa: E402
import demangle  # noqa: E402
import given  # noqa: E402
import image  # noqa: E402
import units  # noqa: E402


def main():
    bad = 0

    def check(what, ok, note):
        nonlocal bad
        bad += not ok
        print('%s %s%s' % ('ok  ' if ok else 'FAIL', what, '' if ok else ': %s' % (note,)))

    m = image.load('main')
    names = given.names('main')
    a, n = next((a, n) for a, n in sorted(names.items()) if m.func(a) and sum(n in r.values() for r in given.every().values()) == 1)
    for x in n, 'main:' + n:
        f = image.find(x)
        check('a given name is found: ' + x, f and f.addr == a, f)
    f = next(f for f in m.funcs if f.named)
    check('a name of the game is found as before', image.find(f.name) is m.func(f.name), image.find(f.name))
    check('a name that nobody has is not found', image.find('noSuchName__4cNot') is None, '')
    # the first function of every unit, also of those that the table of functions still counts to the unit before it
    row = {r: x['unit'] for r, x in card.table().items()}
    late = [f for u in units.load() for f in u['funcs'][:1] if row.get(f.ref) not in (None, '', u['unit'])]
    f = m.func(0x146ef0)
    for g in [f] + late[:2]:
        text = '\n'.join(card.card(g.ref, ['parked'], 60))
        want = names.get(g.addr, g.name)
        check('the head line of %s has its unit and its name' % g.ref, 'unit %s' % units.unit_of(g.addr) in text and (demangle.demangle(want) or want) in text, text[:400])
    print('test_card: %s' % ('OK' if not bad else '%d wrong' % bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
