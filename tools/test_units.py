#!/usr/bin/env python3
"""Tests of tools/units.py: tools/dk.sh python3 tools/test_units.py"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import given  # noqa: E402
import image  # noqa: E402
import split  # noqa: E402
import units  # noqa: E402


def main():
    bad = 0

    def check(what, ok, note):
        nonlocal bad
        bad += not ok
        print('%s %s%s' % ('ok  ' if ok else 'FAIL', what, '' if ok else ': %s' % (note,)))

    m, places = image.load('main'), dict(split.units())
    us = [dict(u) for u in units.load()]
    ro = {u['unit']: places[u['unit']]['.rodata'] for u in us if '.rodata' in places.get(u['unit'], {})}
    n, wrong = units.type_names(m, us, ro)
    check('every type function stands in the file of its type name', n >= 297 and not wrong, (n, wrong))
    # one type function moved into the file before it, as a wrong border would do
    names = given.names('main')
    k, f = next((k, f) for k, u in enumerate(us) if k and u['unit'] in ro and us[k - 1]['unit'] in ro
                for f in u['ordinary'] if names.get(f.addr, '').startswith('__tf'))
    us[k]['funcs'] = [g for g in us[k]['funcs'] if g is not f]
    us[k - 1]['funcs'] = us[k - 1]['funcs'] + [f]
    n2, wrong = units.type_names(m, us, ro)
    check('a wrong border is found', n2 == n and len(wrong) == 1 and names[f.addr] in wrong[0] and us[k]['unit'] in wrong[0], (n2, wrong))
    # the column between of a guessed start
    starts = {0x100, 0x200, 0x300}
    for between, word in ('0x100-0x300', ''), ('', 'needs a range'), ('0x100', 'needs a range'), ('0x300-0x300', 'not in'), ('0x100-0x304', 'not in'):
        got = units.guess_range({'unit': 'x', 'start': 0x200, 'between': between}, starts)
        check('a guessed start with the range %r' % between, word in got and bool(got) == bool(word), got)
    print('test_units: %s' % ('OK' if not bad else '%d wrong' % bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
