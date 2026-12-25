/* More samples for asm_sqrt_review.md, eleven functions of main that samples.cpp does not have. FORM as there.
   try.py process/leads/asm_sqrt/samples2.cpp --all --image main */
#include "types.h"
#include "vec.h"

#ifndef FORM
#define FORM 1
#endif
extern "C" f32 sqrtf(f32);
#if FORM == 1
inline f32 Sq(f32 x) {
    f32 r;
    asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#elif FORM == 2
inline f32 Sq(f32 x) {
    f32 r;
    asm("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#else
inline f32 Sq(f32 x) {
    return sqrtf(x);
}
#endif

typedef f32 Mtx[4][4];
f32 capVu0Atan2(f32 y, f32 x);
f32 fRand1_1();
f32 Turn_dest_dir(f32 from, f32 to, f32 step);
f32 Adjust_theta(f32 a);
void capVu0ApplyMatrixXYZ(f32 *d, const f32 (*m)[4], const f32 *v);
extern "C" {
void sceVu0SubVector(f32 *d, const f32 *a, const f32 *b);
void sceVu0Normalize(f32 *d, const f32 *a);
void sceVu0ScaleVector(f32 *d, const f32 *a, f32 s);
void sceVu0RotMatrixY(Mtx d, Mtx s, f32 a);
void sceVu0MulMatrix(Mtx d, Mtx a, Mtx b);
void sceVu0ApplyMatrix(f32 *d, Mtx m, const f32 *v);
void sceVu0RotMatrixZ(Mtx d, Mtx s, f32 a);
void func_0030A3B0(Mtx d, Mtx s);
void sceVu0RotMatrixX(Mtx d, Mtx s, f32 a);
bool func_00136A88(const f32 *a, const f32 *b, f32 *d);
extern Mtx D_003C3C40;
}
class ESLib {
public:
    static f32 ESCatMullRom(f32 t, f32 a, f32 b, f32 c, f32 d);
};
class cOm60 {
public:
    void setThrow(const cVec &v, f32 s);
};
class cEmManage {
public:
    f32 GetSpeedRate();
};
extern cEmManage g_EmManage;
class cOmBase {
public:
    void dieCommon();
    void calcParabolaVector(cVec &d, const cVec &from, const cVec &to, f32 h, f32 g);
};

/* 1 */
extern "C" bool func_002DB008(const cVec &a, const cVec &b, f32 *out, cVec *pos, f32 ra, f32 h, f32 rb) {
    cVec d = a - b;
    h += rb;
    if (d.y < -h || d.y > h) {
        return false;
    }
    f32 l = Sq(d.x * d.x + d.z * d.z);
    if (l < ra + rb) {
        if (out) {
            *out = l;
        }
        if (pos) {
            *pos = a;
        }
        return true;
    }
    return false;
}

/* 2 to 4: a curve through points */
struct Pt { f32 x, y; };
struct CurveHead { u8 pad[0x5D]; s8 fixed; u8 pad2[0xE]; s16 kind; s16 num; };
struct Curve { Pt *pt; u8 pad[0x18]; CurveHead *head; u8 pad2[0xC]; int flag; u8 pad3[0x6C]; f32 len; u8 pad4[2]; s16 pos; };
extern "C" f32 fabsf(f32);

inline bool HasLine(int kind, int num) { return kind >= 2 && num >= 2; }
inline void SetOff(Curve *c, bool off) {
    if (off) {
        c->flag |= 0x2000;
    } else {
        c->flag &= ~0x2000;
    }
}
inline f32 Dist(const Pt &a, const Pt &b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    x = fabsf(x);
    y = fabsf(y);
    return Sq(x * x + y * y);
}
extern "C" void func_002ABC30(void *, Curve *c) {
    CurveHead *h = c->head;
    s16 kind = h->kind;
    s16 num = h->num;
    c->pos = 0;
    if (h->fixed == 0) {
        SetOff(c, !HasLine(kind, num));
    }
    int n = num - 3;
    c->len = 0.0f;
    Pt *p = c->pt;
    for (int i = 0; i < n; i++, p++) {
        c->len += Dist(p[1], p[2]);
    }
}
extern "C" bool func_002AC878(f32 t, void *, f32 *ox, f32 *oy, Curve *c) {
    f32 len[32];
    if (t > 1.0f) {
        return false;
    }
    int num = c->head->num;
    int i;
    f32 to = 0.0f;
    for (i = 1; i < num - 2; i++) {
        to = t * c->len;
        f32 l = Dist(c->pt[i], c->pt[i + 1]);
        l += len[i - 1];
        len[i] = l;
        if (l > to) {
            break;
        }
    }
    if (num < 4) {
        return false;
    }
    f32 r = (to - len[i - 1]) / (len[i] - len[i - 1]);
    *ox = c->pt[i].x + (c->pt[i + 1].x - c->pt[i].x) * r;
    *oy = c->pt[i].y + (c->pt[i + 1].y - c->pt[i].y) * r;
    return true;
}
extern "C" bool func_002AC6E0(f32 t, void *, f32 *ox, f32 *oy, Curve *c) {
    f32 len[32];
    if (t > 1.0f) {
        return false;
    }
    int num = c->head->num;
    int i;
    f32 to = 0.0f;
    for (i = 1; i < num - 2; i++) {
        to = t * c->len;
        f32 l = Dist(c->pt[i], c->pt[i + 1]);
        l += len[i - 1];
        len[i] = l;
        if (l > to) {
            break;
        }
    }
    if (num < 4) {
        return false;
    }
    f32 r = (to - len[i - 1]) / (len[i] - len[i - 1]);
    Pt *a = &c->pt[i - 1];
    Pt *b = &c->pt[i];
    Pt *d = &c->pt[i + 1];
    Pt *e = &c->pt[i + 2];
    *ox = ESLib::ESCatMullRom(r, a->x, b->x, d->x, e->x);
    *oy = ESLib::ESCatMullRom(r, a->y, b->y, d->y, e->y);
    return true;
}

/* 5 */
struct Thrower { u8 pad[0x80]; Mtx mat; u8 pad2[0x558]; f32 z; u8 pad3[0xC8]; cOm60 *om[1]; };
extern "C" void func_0026A838(Thrower *t, int no) {
    cVec v;
    cOm60 *om = t->om[no];
    if (om) {
        t->om[no] = 0;
        f32 z = Sq(t->z);
        f32 l = (z - 3.0f) * 0.02f;
        if (l < 0.05f) {
            l = 0.05f;
        }
        v.set(fRand1_1() * 0.02f, fRand1_1() * 0.01f + 0.3f, l);
        capVu0ApplyMatrixXYZ(v, t->mat, v);
        om->setThrow(v, 150.0f);
    }
}

/* 6 */
extern "C" void func_0015AF30(Mtx d, const cVec &dir, const f32 *at, f32 roll) {
    Mtx m;
    f32 v[4];
    Mtx t;
    if (dir.x == 0.0f && dir.z == 0.0f) {
        sceVu0RotMatrixZ(m, D_003C3C40, -capVu0Atan2(dir.y, 0.0f));
    } else {
        sceVu0RotMatrixY(m, D_003C3C40, capVu0Atan2(dir.z, dir.x));
        f32 l = Sq(dir.x * dir.x + dir.z * dir.z);
        sceVu0RotMatrixZ(m, m, -capVu0Atan2(dir.y, l));
    }
    func_0030A3B0(t, m);
    sceVu0RotMatrixX(m, m, roll);
    sceVu0MulMatrix(d, t, m);
    sceVu0ApplyMatrix(v, d, at);
    sceVu0SubVector(d[3], at, v);
    d[3][3] = 1.0f;
}

/* 7, 8: two round or ball-shaped bodies */
struct Body { u8 pad[0xF0]; cVec *pos; };
struct Unit { Body *body; int k4; int weight; f32 rate; };
struct Shape { u8 pad[0x60]; cVec c; f32 r; };
struct Ball { u8 pad[0x180]; cVec c; };
inline bool Overlap(const f32 *p, const f32 *q, f32 ra, f32 rb, f32 &in) {
    f32 dx = q[0] - p[0];
    f32 dz = q[2] - p[2];
    f32 r = ra + rb;
    f32 l = dx * dx + dz * dz;
    if (l > r * r) {
        return false;
    }
    in = r - Sq(l);
    return true;
}
extern "C" bool func_00134CB0(void *, Unit *a, Shape *sa, Unit *b, Shape *sb) {
    cVec p = sa->c;
    cVec q = sb->c;
    f32 in;
    if (!Overlap(p, q, sa->r, sb->r, in)) {
        return false;
    }
    if (a->weight == 0) {
        return true;
    }
    f32 k;
    if (a->weight == b->weight) {
        k = b->rate;
    } else if (a->weight > b->weight) {
        k = 1.0f;
    } else {
        k = 0.0f;
    }
    f32 v[4];
    sceVu0SubVector(v, p, q);
    sceVu0Normalize(v, v);
    sceVu0ScaleVector(v, v, in);
    a->body->pos->x += v[0] - v[0] * (1.0f - k);
    a->body->pos->z += v[2] - v[2] * (1.0f - k);
    return true;
}
extern "C" bool func_00135040(void *, Unit *a, Ball *sa, Unit *b, Ball *sb) {
    f32 v[4];
    f32 r;
    if (!func_00136A88(sa->c, sb->c, &r)) {
        return false;
    }
    f32 dx = sb->c.x - sa->c.x;
    f32 dy = sb->c.y - sa->c.y;
    f32 dz = sb->c.z - sa->c.z;
    f32 in = r - Sq(dx * dx + dy * dy + dz * dz);
    if (in <= 0.0f) {
        return false;
    }
    if (a->weight == 0) {
        return true;
    }
    sceVu0SubVector(v, sa->c, sb->c);
    sceVu0Normalize(v, v);
    sceVu0ScaleVector(v, v, in);
    f32 k;
    if (a->weight == b->weight) {
        k = b->rate;
    } else if (a->weight > b->weight) {
        k = 1.0f;
    } else {
        k = 0.0f;
    }
    a->body->pos->x += v[0] - v[0] * (1.0f - k);
    a->body->pos->z += v[2] - v[2] * (1.0f - k);
    return true;
}

inline cVec Mul(const cVec &a, f32 s) {
    cVec r = a;
    r *= s;
    return r;
}

/* 9 */
struct Om : cOmBase { u8 pad[0xEF]; cVec *pos; u8 pad1[0xC]; cVec rot; u8 pad2[0x168]; Om **child; u8 pad3[0x38]; u8 num; u8 pad4[0x41]; u8 step; u8 pad5[0x319]; cVec vel; f32 time; };
extern "C" void func_001C8DD8(Om *o);
struct Num { int n; int Get() const { return n; } };
inline Om *GetChild(Om *o, int no) {
    Num n = {o->num};
    return no < n.Get() ? o->child[no] : 0;
}
extern "C" void func_001C8930(Om *o) {
    f32 rate = g_EmManage.GetSpeedRate();
    Om *c = GetChild(o, 0);
    switch (o->step) {
    case 0: {
        f32 l = Sq(o->vel.x * o->vel.x + o->vel.z * o->vel.z);
        o->rot.x = -capVu0Atan2(o->vel.y, l);
        o->rot.y = capVu0Atan2(o->vel.x, o->vel.z);
        o->rot.z = 0.0f;
        o->time = 15.0f;
        o->step++;
    }
    case 1:
        if (c) {
            c->rot.x += rate * 0.87266463f;
        }
        *o->pos += Mul(o->vel, rate);
        o->vel.y -= rate * 0.013f;
        o->time -= rate;
        if (o->time <= 0.0f) {
            func_001C8DD8(o);
            o->dieCommon();
        }
        break;
    }
}

/* 10 */
inline cVec Div(const cVec &a, f32 s) {
    cVec r = a;
    r *= 1.0f / s;
    return r;
}
void cOmBase::calcParabolaVector(cVec &d, const cVec &from, const cVec &to, f32 h, f32 g) {
    if (h <= 0.0f) {
        d = to - from;
        return;
    }
    if (to.y < from.y) {
        h += from.y;
    } else {
        h += to.y;
    }
    f32 t = Sq((h - from.y) * -2.0f / g);
    t += Sq((h - to.y) * -2.0f / g);
    d = to - from;
    d = Div(Mul(d, 1.0f), t);
    d.y = Sq(g * -2.0f * (h - from.y));
}

/* 11 */
struct EmF { u8 pad[0xF0]; cVec *pos; u8 pad1[0xC]; cVec rot; u8 pad2[0x168]; EmF **child; u8 pad3[0x38]; u8 num; u8 pad4[0x2AF]; int motion; u8 pad5[0x40]; f32 rate; u8 pad6[0x1128]; u32 flag; };
EmF *Getplayer();
inline EmF *GetPart(EmF *o, int no) {
    Num n = {o->num};
    return no < n.Get() ? o->child[no] : 0;
}
inline bool IsMotion(EmF *e, int no) { return e->motion == no; }
extern "C" void func_00274D18(EmF *e) {
    if (!IsMotion(e, 0x20D)) {
        return;
    }
    EmF *head = GetPart(e, 31);
    if (head) {
        if (e->flag & 0x20000) {
            cVec d;
            cVec to;
            to = *Getplayer()->pos;
            to.y += 1.7f;
            d = to - *head->pos;
            f32 l = Sq(d.x * d.x + d.z * d.z);
            head->rot.x += Turn_dest_dir(head->rot.x, -capVu0Atan2(d.y, l), e->rate * 0.09817477f);
        } else {
            head->rot.x += Turn_dest_dir(head->rot.x, 0.0f, e->rate * 0.09817477f);
        }
        head->rot.x = Adjust_theta(head->rot.x);
    }
}
