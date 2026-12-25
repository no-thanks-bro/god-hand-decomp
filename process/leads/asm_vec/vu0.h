/* The operations of cVec and cMatrix on the vector unit, one inline function for each. A vector is a quadword {x, y, z, w}, a matrix four of them. */
#ifndef VU0_H
#define VU0_H

#include "types.h"

/* d = {0, 0, 0, 1} */
inline void vu0InitVector(f32 (&d)[4]) {
    __asm__ __volatile__("sqc2 $vf0, %0" : "=m"(d));
}

inline void vu0CopyVector(f32 (&d)[4], const f32 *s) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "r"(s));
}

/* d += s; w stays */
inline void vu0AddVectorXYZ(f32 (&d)[4], const f32 *s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "lqc2 $vf5, 0(%1)\n"
        "vadd.xyz $vf4, $vf4, $vf5\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "r"(s));
}

/* d = a - b; w is that of a */
inline void vu0SubVectorXYZ(f32 (&d)[4], const f32 *a, const f32 *b) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 0(%2)\n"
        "vsub.xyz $vf4, $vf4, $vf5\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "r"(a), "r"(b));
}

/* d *= s; w stays */
inline void vu0ScaleVectorXYZ(f32 (&d)[4], f32 s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "mfc1 $8, %1\n"
        "qmtc2.ni $8, $vf5\n"
        "vmulx.xyz $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "f"(s)
        : "$8");
}

inline void vu0UnitMatrix(f32 (*d)[4]) {
    __asm__ __volatile__(
        "vmove.xyzw $vf4, $vf0\n"
        "vmr32.xyzw $vf5, $vf4\n"
        "vmr32.xyzw $vf6, $vf5\n"
        "vmr32.xyzw $vf7, $vf6\n"
        "sqc2 $vf4, 48(%0)\n"
        "sqc2 $vf5, 32(%0)\n"
        "sqc2 $vf6, 16(%0)\n"
        "sqc2 $vf7, 0(%0)"
        :
        : "r"(d));
}

inline void vu0CopyMatrix(f32 (*d)[4], const f32 (*s)[4]) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 16(%1)\n"
        "lqc2 $vf6, 32(%1)\n"
        "lqc2 $vf7, 48(%1)\n"
        "sqc2 $vf4, 0(%0)\n"
        "sqc2 $vf5, 16(%0)\n"
        "sqc2 $vf6, 32(%0)\n"
        "sqc2 $vf7, 48(%0)"
        :
        : "r"(d), "r"(s));
}

#endif
