/* Samples for asm_sqrt.md. FORM 1: the helper; FORM 2: the same without volatile; FORM 3: sqrtf, with -ffast-math to leave the test out.
   try.py process/leads/asm_sqrt/samples.cpp --all --image main */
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

f32 capVu0Atan2(f32 y, f32 x);
extern "C" void func_00150710(cVec &d, f32 x, f32 y, f32 z);
struct Area { int k; f32 y, h, r, x, z; };

f32 capVu0Acos(f32 x) {
    f32 y = Sq(1.0f - x * x);
    return capVu0Atan2(y, x);
}
void MtxGetScaleVec(cVec &d, const cMatrix &m) {
    f32 x = Sq(m.m[0][0] * m.m[0][0] + m.m[0][1] * m.m[0][1] + m.m[0][2] * m.m[0][2]);
    f32 y = Sq(m.m[1][0] * m.m[1][0] + m.m[1][1] * m.m[1][1] + m.m[1][2] * m.m[1][2]);
    f32 z = Sq(m.m[2][0] * m.m[2][0] + m.m[2][1] * m.m[2][1] + m.m[2][2] * m.m[2][2]);
    func_00150710(d, x, y, z);
}
extern "C" bool func_002C0CB0(f32 *a, const f32 *p) {
    f32 dx = p[0] - a[0];
    f32 dy = p[1] - a[8];
    f32 dz = p[2] - a[1];
    f32 r = a[2];
    if (r < Sq(dx * dx + dy * dy + dz * dz)) {
        return false;
    }
    return true;
}
extern "C" bool func_002C0C28(f32 *a, const f32 *p) {
    if (p[1] < a[8]) {
        return false;
    }
    if (p[1] > a[9]) {
        return false;
    }
    f32 dx = p[0] - a[0];
    f32 dz = p[2] - a[1];
    f32 r = a[2];
    if (r < Sq(dx * dx + dz * dz)) {
        return false;
    }
    return true;
}
extern "C" bool func_001F8550(Area *a, const f32 *p) {
    f32 y = p[1];
    f32 lo = a->y;
    f32 hi = lo + a->h;
    if (y < lo) {
        return false;
    }
    if (hi < y) {
        return false;
    }
    f32 dx = p[0] - a->x;
    f32 dz = p[2] - a->z;
    if (Sq(dx * dx + dz * dz) < a->r) {
        return true;
    }
    return false;
}
extern "C" bool func_001F8810(Area *a, const f32 *p, f32 s) {
    f32 y = p[1] * s;
    f32 lo = a->y;
    f32 hi = lo + a->h;
    if (y < lo) {
        return false;
    }
    if (hi < y) {
        return false;
    }
    f32 dx = p[0] - a->x * s;
    f32 dz = p[2] - a->z * s;
    if (Sq(dx * dx + dz * dz) < a->r) {
        return true;
    }
    return false;
}
extern "C" bool func_002DAF68(const cVec &a, const cVec &b, f32 *out, cVec *pos, f32 ra, f32 rb) {
    cVec d = a - b;
    f32 l = Sq(d.x * d.x + d.y * d.y + d.z * d.z);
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
