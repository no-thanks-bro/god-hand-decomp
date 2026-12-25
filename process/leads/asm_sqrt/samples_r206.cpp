/* The one place in the modules, for asm_sqrt_review.md. try.py process/leads/asm_sqrt/samples_r206.cpp --all --image r206 */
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

struct Obj { u8 pad[0xB0]; f32 x, y, z; u8 pad2[0x568]; u8 off; };
struct Work { u8 pad[8]; Obj *obj[2]; };
extern "C" Work *D_00001C20;
extern "C" bool func_00001570(u32 no, const cVec &p, f32 r) {
    if (no < 2) {
        Obj *o = D_00001C20->obj[no];
        if (o->off == 0) {
            cVec c(o->x, o->y, o->z);
            f32 dx = p.x - c.x;
            f32 dz = p.z - c.z;
            f32 q = r + 1.0f;
            if (Sq(dx * dx + dz * dz) <= q) {
                return true;
            }
        }
    }
    return false;
}
