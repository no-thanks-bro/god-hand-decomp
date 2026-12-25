/* Functions with a - b, a + b and a * s, for the form of these operators (asm_vec.md, "The form of a - b"). The classes are stand-ins, the names func_... are addresses.
   All match with vec.patch and with the present vec.h; setPad (process/parked/pad/setPad.cpp) matches only with the patch.
   With operator* as { cVec r = *this; r *= s; return r; } GetDistCalcPointSegment and func_002F6BB8 do not match. */
#include "types.h"
#include "vec.h"
#include "math.h"
f32 capVu0LengthSq(const f32 *v);
f32 capVu0Atan2(f32, f32);
f32 Adjust_theta(f32);
extern "C" void sceVu0ApplyMatrix(f32 *, const f32 (*)[4], const f32 *);
extern "C" f32 sceVu0InnerProduct(const f32 *, const f32 *);
struct O {
    char p0[0xF0]; cVec *pos; char p1[0x10]; f32 roty; char p2[0x490 - 0x108]; cVec m490; char p3[0x5b0 - 0x4a0]; u32 flag; char p4[12]; cVec m5c0; char p5[0x60]; cVec m630;
};
extern "C" {
cVec func_0012A578(O *o, f32 s) { cVec v; v = *o->pos - o->m630; v *= s; v += *o->pos; return v; }
bool func_002BB3F0(const cVec &a, const cVec &b, f32 r1, f32 r2) {
    cVec v; v = b - a; f32 l = capVu0LengthSq(v); f32 r = r1 + r2; return l < r * r; }
inline f32 clampf(f32 v, f32 lo, f32 hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
inline f32 Sq(f32 x) { f32 r; asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
void func_0014E818(O *o, const cVec &t, f32 max) {
    cVec d = t - *o->pos;
    f32 a = Adjust_theta(capVu0Atan2(d.x, d.z) - o->roty);
    o->roty += clampf(a, -max, max);
    o->roty = Adjust_theta(o->roty);
}
bool func_002DAF68(const cVec &a, const cVec &b, f32 r, f32 r2, f32 *dist, cVec *out) {
    cVec d = a - b;
    f32 l = Sq(d.x * d.x + d.y * d.y + d.z * d.z);
    if (l < r + r2) { if (dist) *dist = l; if (out) *out = a; return true; }
    return false;
}
bool func_002DB008(const cVec &a, const cVec &b, f32 r, f32 h, f32 r2, f32 *dist, cVec *out) {
    cVec d = a - b;
    h += r2;
    if (d.y < -h || d.y > h) return false;
    f32 l = Sq(d.x * d.x + d.z * d.z);
    if (l < r + r2) { if (dist) *dist = l; if (out) *out = a; return true; }
    return false;
}
void func_002B6370(void *);
cVec *func_002B5E50(void *);
cVec func_002B60D0(cVec *);
void func_002B6230(void *, const cVec &);
void func_002B5F28(void *t, const cVec &p) {
    func_002B6370(t);
    cVec v;
    cVec *q = func_002B5E50(t);
    if (q) v = func_002B60D0(q);
    func_002B6230(t, p - v);
}
inline cVec cross(const cVec &a, const cVec &b) { return cVec(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
cVec GetDirPointToLine(const cVec &p, const cVec &a, const cVec &b) {
    cVec u; cVec w;
    u = a - p;
    w = b - p;
    return cross(u, cross(u, w));
}
f32 func_00101E28(const cVec *);
cVec getLineNormal(const cVec &, const cVec &, const cVec &);
}
f32 GetDistCalcPointSegment(const cVec &p, const cVec &a, const cVec &b, cVec *out) {
    cVec u = b - p;
    cVec w = a - p;
    f32 n = sceVu0InnerProduct(u, w);
    f32 m = sceVu0InnerProduct(w, w);
    f32 t = n / m;
    if (t < 0.0f) t = 0.0f; else if (t > 1.0f) t = 1.0f;
    cVec d = u - w * t;
    if (out) *out = p + w * t;
    return d.magnitude();
}

inline cVec normalize(const cVec &v) {
    cVec n;
    f32 l = func_00101E28(&v);
    if (l > 0.0f) {
        f32 k = 1.0f / l;
        n.x = v.x * k;
        n.y = v.y * k;
        n.z = v.z * k;
        n.w = v.w;
    }
    return n;
}
extern "C" f32 GetDistPointToLine(const cVec &p, const cVec &a, const cVec &b) {
    cVec n = getLineNormal(p, a, b);
    n = normalize(n);
    cVec d = p - b;
    return n.x * d.x + n.y * d.y + n.z * d.z;
}

struct CW { char p[0x210]; cVec pos; };
extern CW *pCamWork;
struct N { char p[0x2b0]; cVec c; f32 s; void setT(const cVec &) __asm__("setLocalTranslation__5cNodeRC4cVec"); };
extern "C" void func_002FBED0(N *);
extern "C" void func_002F6BB8(N *n) {
    cVec cam = pCamWork->pos;
    cVec d = cam - n->c;
    cVec v = n->c + d * n->s;
    v.y = n->c.y;
    n->setT(v);
    func_002FBED0(n);
}
