/* The operations of cVec and cMatrix on the vector unit, one inline function for each; the compiler has no instructions of this unit for arithmetic.
   A vector is a quadword {x, y, z, w}, a matrix four of them. $vf0 is always {0, 0, 0, 1}. */
#ifndef VU0_H
#define VU0_H

#include "types.h"

/* d = {0, 0, 0, 1} */
inline void vu0InitVector(f32 (&d)[4]) {
    __asm__ __volatile__("sqc2 $vf0, %0" : "=m"(d));
}

/* d = s, with w */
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

/* d -= s; w stays */
inline void vu0SubVectorXYZ(f32 (&d)[4], const f32 *s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "lqc2 $vf5, 0(%1)\n"
        "vsub.xyz $vf4, $vf4, $vf5\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "r"(s));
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

/* the rows {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1} */
inline void vu0UnitMatrix(f32 (*d)[4]) {
    __asm__ __volatile__(
        "vmove.xyzw $vf4, $vf0\n"
        "vmr32.xyzw $vf5, $vf4\n"
        "vmr32.xyzw $vf6, $vf5\n"
        "vmr32.xyzw $vf7, $vf6\n"
        "sqc2 $vf4, 48(%1)\n"
        "sqc2 $vf5, 32(%1)\n"
        "sqc2 $vf6, 16(%1)\n"
        "sqc2 $vf7, 0(%1)"
        : "=m"(*(f32(*)[4][4])d)
        : "r"(d));
}

/* d += {s, s, s}; w stays */
inline void vu0AddScalarXYZ(f32 (&d)[4], f32 s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "mfc1 $8, %1\n"
        "qmtc2.ni $8, $vf5\n"
        "vaddx.xyz $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "f"(s)
        : "$8");
}

/* d -= {s, s, s}; w stays */
inline void vu0SubScalarXYZ(f32 (&d)[4], f32 s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "mfc1 $8, %1\n"
        "qmtc2.ni $8, $vf5\n"
        "vsubx.xyz $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "f"(s)
        : "$8");
}

/* d = {d.x * s.x, d.y * s.y, d.z * s.z}; w stays */
inline void vu0MulVectorXYZ(f32 (&d)[4], const f32 *s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "lqc2 $vf5, 0(%1)\n"
        "vmul.xyz $vf4, $vf4, $vf5\n"
        "sqc2 $vf4, %0"
        : "=m"(d)
        : "r"(s));
}

/* d = s */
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

/* d = a * b: each row of b as a vector, multiplied by a. d may be a or b */
inline void vu0MulMatrix(f32 (*d)[4], const f32 (*a)[4], const f32 (*b)[4]) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 16(%1)\n"
        "lqc2 $vf6, 32(%1)\n"
        "lqc2 $vf7, 48(%1)\n"
        "lqc2 $vf8, 0(%2)\n"
        "lqc2 $vf9, 16(%2)\n"
        "lqc2 $vf10, 32(%2)\n"
        "lqc2 $vf11, 48(%2)\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
        "vmulax.xyzw ACC, $vf4, $vf9x\n"
        "vmadday.xyzw ACC, $vf5, $vf9y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
        "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
        "vmulax.xyzw ACC, $vf4, $vf10x\n"
        "vmadday.xyzw ACC, $vf5, $vf10y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
        "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
        "vmulax.xyzw ACC, $vf4, $vf11x\n"
        "vmadday.xyzw ACC, $vf5, $vf11y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
        "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
        "sqc2 $vf12, 0(%0)\n"
        "sqc2 $vf13, 16(%0)\n"
        "sqc2 $vf14, 32(%0)\n"
        "sqc2 $vf15, 48(%0)"
        :
        : "r"(d), "r"(a), "r"(b)
        : "memory");
}

#endif
