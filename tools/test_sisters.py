#!/usr/bin/env python3
"""Tests of tools/sisters.py: names by address, what has no name is held, new members: tools/dk.sh python3 tools/test_sisters.py"""
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import cppscan  # noqa: E402
import given  # noqa: E402
import image  # noqa: E402
import sisters as S  # noqa: E402

A, B = 0x17AEA0, 0x2376C0                               # two functions that store a number into a member of 2 bytes
HEADER = """#ifndef PAIR_TEST_H
#define PAIR_TEST_H
class cPairA {
public:
    void setKind();
    unsigned char field_0x00[0x606];    /* 0x00 */
    short m_Kind;                       /* 0x606 */
};
class cPairB {
public:
    void setKind();
    void setOther();
%s};
#endif
"""
SOURCE = '#include "pair_test.h"\n\nvoid cPairA::setKind() {\n    m_Kind = 6;\n}\n'
bad = 0


def check(what, ok, note=''):
    global bad
    bad += not ok
    print('%s %s%s' % ('ok  ' if ok else 'FAIL', what, '' if ok else ': %s' % (note,)))


def pair(name_b, members):
    """What becomes of B with this name and these members of its class."""
    given.names('main').update({A: 'setKind__6cPairA', B: name_b})
    if not name_b:
        del given.names('main')[B]
    text = HEADER % members
    with open(os.path.join(S.ROOT, DIR, 'pair_test.h'), 'w', encoding='utf-8') as f:
        f.write(text)
    cppscan._files.clear()
    items = [x._replace(path=PATH) for x in cppscan.items(DIR + '/pair_test.h')]
    cppscan._files[PATH] = items
    cppscan.headers = lambda: [PATH]
    cppscan.read = lambda p: text if p == PATH else READ(p)
    f = S.locate('main:0x%x' % A)
    src = DIR + '/pair.cpp'
    return S.nearly(f, src, f.name, SOURCE.split('\n\n')[1], ['main:0x%x' % B])['main:0x%x' % B]


def main():
    global DIR, PATH, READ
    DIR, PATH, READ = 'build/test_sisters', 'include/pair_test.h', cppscan.read
    S.SCRATCH = os.path.join(S.ROOT, 'build', 'variants')
    os.makedirs(S.SCRATCH, exist_ok=True)
    os.makedirs(os.path.join(S.ROOT, DIR), exist_ok=True)
    with open(os.path.join(S.ROOT, DIR, 'pair.cpp'), 'w', encoding='utf-8') as f:
        f.write(SOURCE)
    m = image.load('main')
    off = m.word(next(a for a in range(B, B + 16, 4) if m.word(a) >> 26 == 41)) & 0xFFFF
    known = given.names('main')
    check('locate(): a given name, mangled and plain', all(S.locate(x).addr == 0x161500 for x in ('load__11cSubScrBasePc', 'cSubScrBase::load')))
    got = pair('setOther__6cPairB', '    unsigned char field_0x00[0x%X]; /* 0x00 */\n    short m_Other; /* 0x%X */\n' % (off, off))
    check('the name and the member of the near-copy', got[1] and 'void cPairB::setOther()' in got[3] and 'm_Other = ' in got[3] and len(got) == 5, got)
    got = pair('setOther__6cPairB', '    unsigned char field_0x00[0x%X]; /* 0x00 */\n' % (off + 0x20))
    new = ' '.join(got[5][PATH].split()) if len(got) > 5 else ''
    check('a member that is missing, in an unknown stretch', got[1] and 'short m_Kind; /* 0x%X */' % off in new
          and 'field_0x%02x[0x1E];' % (off + 2) in new, (got, new))
    got = pair('setOther__6cPairB', '    unsigned char field_0x00[0x10]; /* 0x00 */\n')
    check('a member that is missing, behind the end', got[1] and len(got) > 5 and 'field_0x10[0x%X];' % (off - 0x10) in got[5][PATH], got)
    got = pair('setOther__6cPairB', '    int m_all[0x400]; /* 0x00 */\n')
    check('no place for the member', not got[1] and got[4].startswith('held') or 'm_all' in got[3], got)
    got = pair('setOther__6cPairC', '')
    check('a class that is not declared: held', got[4] == 'held\nthe class cPairC is not declared yet', got)
    got = pair('', '')
    check('a function without a name: held', got[4] == 'held\nfunc_%08X has no name and class yet' % B, got)
    known.pop(A, None)
    # something that the near-copy refers to
    import types
    facts, ops = S.facts, S.similar.opstring
    S.facts, S.similar.opstring, S.FILES[:] = lambda o, f: f.facts, lambda i, f: 'x' * len(f.facts), []
    try:
        org, lack = types.SimpleNamespace(img=None), []
        a, b = (types.SimpleNamespace(name=n, facts=[{'name': x}]) for n, x in (('open__5cDoori', 'play__4cSndi'), ('shut__5cDoori', 'func_00123458')))
        S.candidates('void cDoor::open(int a) { snd.play(3); }', org, a, org, b, a.name, '', ('', ''), {}, lack)
    finally:
        S.facts, S.similar.opstring = facts, ops
    check('a callee without a name is told', lack == ['func_00123458 has no name yet (cSnd::play(int) in the pattern)'], lack)
    shutil.rmtree(os.path.join(S.ROOT, DIR))
    print('test_sisters: %s' % ('OK' if not bad else '%d wrong' % bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
