#!/usr/bin/env python3
"""Tests of tools/propagate.py, without git and without a build: tools/dk.sh python3 tools/test_propagate.py"""
import contextlib
import io
import json
import os
import sys
import tempfile
import types

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import propagate as P  # noqa: E402

bad = 0


def check(what, ok, note=''):
    global bad
    bad += not ok
    print('%s %s%s' % ('ok  ' if ok else 'FAIL', what, '' if ok else ': %s' % (note,)))


def texts():
    src = '#include "cA.h"\n#include "include_asm.h"\n\nINCLUDE_ASM(one__2cA);\n\nINCLUDE_ASM(__tf2cA);\n\nINCLUDE_ASM(two__2cA);\n'
    files = P.Files({'src/a.cpp': src, 'include/cA.h': 'class cA {\n    int a;\n    int b;\n};\n', 'src/none.cpp': None})
    why = P.perform([('include', 'src/a.cpp', 'cB.h'), ('code', 'src/a.cpp', 'one__2cA', '\nvoid cA::one() {\n}\n\n'), ('gone', 'src/a.cpp', '__tf2cA')], files)
    check('a text in the place of its line, a header, a type function that goes', not why and files['src/a.cpp'] ==
          '#include "cA.h"\n#include "cB.h"\n#include "include_asm.h"\n\nvoid cA::one() {\n}\n\nINCLUDE_ASM(two__2cA);\n', files['src/a.cpp'])
    before = dict(files)
    check('a line that is not there: nothing changes', P.perform([('include', 'src/a.cpp', 'cC.h'), ('code', 'src/a.cpp', 'one__2cA', 'x')], files) and files == before)
    P.perform([('code', 'src/a.cpp', 'two__2cA', 'void cA::two() {\n}')], files)
    check('the last line of a file: INCLUDE_DATA', files['src/a.cpp'].endswith('void cA::two() {\n}\n\nINCLUDE_DATA\n'), files['src/a.cpp'])
    check('a file that is missing', P.perform([('code', 'src/none.cpp', 'x', 'y')], files) == 'src/none.cpp is not there')
    P.perform([('new', 'src/none.cpp', 'INCLUDE_ASM(x);\nINCLUDE_ASM(z);\n'), ('code', 'src/none.cpp', 'x', 'y')], files)
    check('a new file', files['src/none.cpp'] == 'y\nINCLUDE_ASM(z);\n', files['src/none.cpp'])
    for old, new in (('a\nb\nc\n', 'a\nx\nc\n'), ('a\na\na\n', 'a\na\nb\na\n'), ('p\nq\n', 'p\nq\nr\n'), ('p\nq\n', 'q\n')):
        x, y = P.hunk(old, new)
        check('hunk %r' % new, old.count(x) == 1 and old.replace(x, y) == new, (x, y))
    t = P.plain('a = "/* no */"; // about another one\nb = 1; /* FAKE: why */\nc = 2; /* that one */\n')
    check('comments of the pattern', t == 'a = "/* no */";\nb = 1; /* FAKE: why */\nc = 2;\n', t)
    t = 'void cA::set(eB size) {\n    m_b = size; x.size = 1;\n}'
    check('parameters: the names of the own declaration', P.own_parameters(t, ['eB size'], ['eB state']) == t.replace('(eB size', '(eB state').replace('= size', '= state'))
    check('parameters: not named there, or taken', P.own_parameters(t, ['eB size'], ['eB']) is None and P.own_parameters(t, ['eB size'], ['eB m_b']) is None)
    check('parameters: types alone', [P.parameter(x) for x in ('unsigned char', 'const char *', 'int *p', 'u8 a[4]', 'int n = 3')] == ['', '', 'p', 'a', 'n'])
    check('constants of a header', {'MAX', 'cA', 'ONE', 'TWO'} <= P.constants('#define MAX 3\nclass cA { enum eX { ONE, TWO = 2 }; };'))


def halves():
    for wrong in ({3}, set(), {0, 7}, set(range(8))):
        kept, out = P.halve(list(range(8)), lambda l, wrong=wrong: not wrong & set(l))
        check('halving, bad: %s' % sorted(wrong), set(out) == wrong and kept == [x for x in range(8) if x not in wrong], (kept, out))


def classes():
    bases = {'cA': ['cA', 'cBase'], 'cB': ['cB', 'cBase'], 'cC': ['cC']}
    b = lambda c: bases.get(c, [c])                          # noqa: E731
    check('classes that belong together', P.related('cA', 'cB', b) and P.related('cOm49', 'cOmbb', b) and P.related('cC', 'cC', b))
    check('classes that do not', not P.related('cA', 'cC', b) and not P.related('', 'cA', b) and not P.related('cRel', 'cSnd', b))


def runs():
    """The part on the PC, with a git and a round that are made up."""
    real = P.git, P.once, P.concerns
    main, rounds = ['m1'], []
    try:
        with tempfile.TemporaryDirectory() as d:
            place = P.Place(d, True)
            P.git, P.concerns = lambda *a, at=None: main[0] + '\n', lambda a, b: True

            def refuse(*a):
                rounds.append(1)
                raise P.Refused('RESULT: NOT LANDED - the check failed')
            P.once = refuse
            for n in range(P.LIMIT):
                P.run(place)
            check('three refusals: it has stopped and says why', 'the check failed' in P.Place(d, True).state['stopped'] and len(rounds) == P.LIMIT, place.state)
            with open(place.log_file, encoding='utf-8') as f:
                check('the log says it too', 'STOPPED after 3 refusals' in f.read())
            place.save(stopped='', refusals=2, seen='')

            def works(*a):
                rounds.append(1)
                if len(rounds) == 1:
                    main[0] = 'm2'
                    return True
                return False
            rounds.clear()
            P.once = works
            check('a commit, then once more on the new main', P.run(place) == 0 and len(rounds) == 2 and place.state['seen'] == 'm2' and place.state['refusals'] == 0, place.state)
            P.run(place)
            check('main has not moved: nothing to do', len(rounds) == 2)
            with P.lock(os.path.join(d, 'x.lock')) as a, P.lock(os.path.join(d, 'x.lock')) as b:
                check('one run at a time', a and not b)
            with P.lock(os.path.join(d, 'x.lock')) as a:
                check('the lock is free again', a)
    finally:
        P.git, P.once, P.concerns = real


def answers():
    check('RESULT line', P.landed('x\nRESULT: LANDED abc | y\n')[1] and not P.landed('RESULT: NOT LANDED - z')[1] and not P.landed('broke off')[1])
    check('the answer of the container', P.result_of('noise\nRESULT_JSON {"done": []}\n') == {'done': []})
    with contextlib.suppress(P.Refused):
        P.result_of('killed')
        check('no answer is a refusal', False)
    os.environ['ALLOW_UNDO'] = os.environ['ALLOW_PROTECTED'] = '1'
    code, out = P.call(P.ROOT, '-c', 'echo "[$ALLOW_UNDO$ALLOW_PROTECTED]"')
    check('ALLOW_UNDO and ALLOW_PROTECTED do not reach land.sh', out.strip() == '[]', out)
    m = P.message([{'like': 'cA::x', 'unit': 'cB'}, {'like': 'cA::x', 'unit': 'cC'}])
    check('the line of the commit', m == 'cB, cC: 2 functions like cA::x', m)
    keep, sys.stdin = sys.stdin, io.StringIO(json.dumps({'busy': {}}))
    work, P.Work = P.Work, lambda *a: types.SimpleNamespace(run=lambda: 1 / 0, log=['a line'])
    out = io.StringIO()
    try:
        with contextlib.redirect_stdout(out):
            P.inside(1)
    finally:
        sys.stdin, P.Work = keep, work
    got = P.result_of(out.getvalue())
    check('an error in the container is told, with the log', 'ZeroDivisionError' in got['error'] and got['log'] == ['a line'], got)


if __name__ == '__main__':
    for part in (texts, halves, classes, runs, answers):
        part()
    print('test_propagate: %s' % ('OK' if not bad else '%d wrong' % bad))
    sys.exit(1 if bad else 0)
