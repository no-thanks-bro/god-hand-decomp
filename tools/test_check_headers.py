#!/usr/bin/env python3
"""tools/check_headers.py with the real compiler: a class that was not compared never counts as right.

    tools/dk.sh python3 tools/test_check_headers.py        ends with OK

The headers of the game are changed on purpose, in copies under build/, and the check must name what was changed.
"""
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import check_headers as H  # noqa: E402

FAILED = []
NOT = re.compile(r'(\S+): NOT COMPARED')


def check(what, ok, info=''):
    if not ok:
        FAILED.append(what)
        print('FAIL %s  %s' % (what, str(info)[:1500]))


def changed(name, *edits):
    """The result of check() for a header with other text: [(old, new)]"""
    with open(H.path_of(name), encoding='utf-8') as f:
        t = f.read()
    for a, b in edits:
        check('the text to change is in %s.h: %s' % (name, a), t.count(a) == 1, t.count(a))
        t = t.replace(a, b)
    old, path = H.OUT, H.path_of
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as tmp:
        with open(os.path.join(tmp, name + '.h'), 'w', encoding='utf-8') as f:
            f.write(t)                                     # beside the file that includes it, so it is found before include/
        H.OUT, H.path_of = tmp, lambda x: os.path.join(tmp, x + '.h') if x == name else path(x)
        try:
            return H.check(name)
        finally:
            H.OUT, H.path_of = old, path


def reading():
    more = []
    cs = {c.name: c for c in H.read('''
class A {
public:
    A(int a, u8 b = 1);
    virtual ~A() {}
    virtual int f() = 0;
    virtual int g() { return 1; }
};
class B : public A {
public:
    B(int a) : A(a) { m_X = 0; }
    virtual int g() { return 2; }
    int m_X; /* 0x04 */
};
class C : public B, private D<E, F> {
    virtual int f() { return m_X; }
};
class G {
    int h() { return 0; }
};
template <class T>
class D {
    virtual void d(T *p) {}
};
''', more)}
    known = dict(cs, D=more[0])
    check('the classes and the templates of a header', (sorted(cs), [c.name for c in more]) == (['A', 'B', 'C', 'G'], ['D']))
    text = 'class O {\n    int a, b; /* 0x00 */\n    union {\n        struct P {\n            int c; /* 0x08 */\n        } m_P;\n    };\n};\n'
    l = {c.name: c for c in H.read(text)}
    check('the place of the first of several members', l['O'].members[0][0] == 'a', l['O'].members)
    check('places in a struct with one object count from the outer class', H.start(l['O::P']) == ' + (unsigned)&((O *)0)->m_P' and not H.start(l['O']), H.start(l['O::P']))
    l = []
    check('a struct in a template is a template', not H.read('template <class T>\nclass Q {\n    struct R {\n        int a;\n    };\n};\n', l) and len(l) == 2, l)
    check('the base classes, a template too', cs['C'].bases == ['B', 'D'], cs['C'].bases)
    check('a class has a virtual table by its own functions or those of a base', [n for n in 'ABCG' if H.has_table(cs[n], known)] == ['A', 'B', 'C'])
    check('a class without a body for f() cannot be made', [n for n in 'ABC' if H.pure_ones(cs[n], known)] == ['A', 'B'])
    check('a constructor without a body is defined', H.ways(0, cs['A'], known)[0] == 'A::A(int a, u8 b) { }', H.ways(0, cs['A'], known))
    check('the last way is the destructor', '->B::~B()' in H.ways(0, cs['B'], known)[-1])
    check('a class whose table was not written is named', H.not_compared(list(cs.values()), {'A', 'C'}, known) == ['B'])
    check('all tables were written', H.not_compared(list(cs.values()), {'A', 'B', 'C'}, known) == [])


def real():
    os.makedirs(H.OUT, exist_ok=True)
    name = 'cCollisionUnit'
    shapes = {'cCollisionShape' + x for x in ('', 'Sphere', 'Capsule', 'Cylinder', 'Line', 'Point', 'Box', 'Rectbox')}
    H.taken_out = lambda: set()                            # not what is tested here, and it compiles all files
    unit = H.built_unit
    got = changed(name)
    check('a function that matches only as a part of its source file is no contradiction', not any('updateBoundRadius' in x for x in got[1]), got[1])
    H.built_unit = lambda at: None                         # the source file has the header as it is, not the changed one
    try:
        changes(name, shapes)
    finally:
        H.built_unit = unit


def changes(name, shapes):
    plain = changed(name)
    check('classes with only inline functions are compared', shapes <= plain[6] and not NOT.search('\n'.join(plain[1])), plain[1])
    old = H.ways
    H.ways = lambda i, c, known: []
    try:
        got = changed(name)
    finally:
        H.ways = old
    check('without an object of it a class counts as not compared', shapes <= set(NOT.findall('\n'.join(got[1]))) and
          got[3]['classes that were NOT COMPARED'] >= len(shapes), got[1])
    got = changed(name, ('m_BoundRadius = getHeight() + getRadius();', 'm_BoundRadius = getHeight() - getRadius();'))
    new = set(got[1]) - set(plain[1])
    check('a wrong inline function of such a class is found', len(new) == 1 and 'cCollisionShapeCylinder::updateBoundRadius()' in min(new), new)
    got = changed(name, ('    virtual f32 getRadius() { return 0.0f; }\n', '    virtual f32 getRadius() { return 0.0f; }\n    virtual void more() {}\n'))
    check('a virtual function too many is found', any('_vt$21cCollisionShapeSphere: entry' in x for x in got[1]), got[1])
    got = changed('cEvent', ('u16 getReserveRoomNo() { return ', 'int getReserveRoomNo() { return 1 + '))
    check('an inline function that is only called is compared', any('cEvent::getReserveRoomNo()' in x for x in got[1]), got[1])
    check('a template is compared where a class is made of it', H.templates_seen('cManager', set(), []) and not H.templates_seen('cNoSuchTemplate', set(), []))


if __name__ == '__main__':
    reading()
    real()
    print('%d failed' % len(FAILED) if FAILED else 'OK')
    sys.exit(1 if FAILED else 0)
