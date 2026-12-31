/* The operations of cVec and cMatrix on the vector unit, one inline function for each; the compiler has no instructions of this unit for arithmetic.
   A vector is a quadword {x, y, z, w}, a matrix four of them. $vf0 is always {0, 0, 0, 1}. */
#ifndef VU0_H
#define VU0_H

#include "types.h"

/* d += s; w stays */
inline void vu0AddVectorXYZ(f32 (&d)[4], const f32 *s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "lqc2 $vf5, 0(%1)\n"
        "vadd.xyz $vf4, $vf4, $vf5\n"
        "sqc2 $vf4, %0"
        : "+m"(d)
        : "r"(s));
}

/* d -= s; w stays */
inline void vu0SubVectorXYZ(f32 (&d)[4], const f32 *s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "lqc2 $vf5, 0(%1)\n"
        "vsub.xyz $vf4, $vf4, $vf5\n"
        "sqc2 $vf4, %0"
        : "+m"(d)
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
        : "+m"(d)
        : "f"(s)
        : "$8");
}

/* d += {s, s, s}; w stays */
inline void vu0AddScalarXYZ(f32 (&d)[4], f32 s) {
    __asm__ __volatile__(
        "lqc2 $vf4, %0\n"
        "mfc1 $8, %1\n"
        "qmtc2.ni $8, $vf5\n"
        "vaddx.xyz $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, %0"
        : "+m"(d)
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
        : "+m"(d)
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
        : "+m"(d)
        : "r"(s));
}

/* d = s. The compiler is not told that d is written: do not read its numbers directly behind it */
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

/* d = a * b. All three may be the same. The memory is read again behind it */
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

/* The angle in the first quarter whose tangent is b / a: a series of (b - a) / (b + a) with the eight numbers of tbl, and tbl[8], an eighth turn */
inline f32 vu0Atan(f32 a, f32 b, const f32 *tbl) {
    f32 r;
    __asm__ __volatile__(
        "mfc1 $8, %1\n"
        "mfc1 $9, %2\n"
        "lqc2 $vf4, 0(%3)\n"
        "lqc2 $vf5, 16(%3)\n"
        "lqc2 $vf6, 32(%3)\n"
        "qmtc2 $8, $vf7\n"
        "qmtc2 $9, $vf8\n"
        "vadd.x $vf9, $vf7, $vf8\n"
        "vsub.x $vf8, $vf8, $vf7\n"
        "vdiv Q, $vf8x, $vf9x\n"
        "vwaitq\n"
        "vaddq.x $vf7, $vf0, Q\n"
        "vmul.x $vf8, $vf7, $vf7\n"
        "vmulax.x ACC, $vf7, $vf4x\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmadday.x ACC, $vf7, $vf4y\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaz.x ACC, $vf7, $vf4z\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaw.x ACC, $vf7, $vf4w\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddax.x ACC, $vf7, $vf5x\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmadday.x ACC, $vf7, $vf5y\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaz.x ACC, $vf7, $vf5z\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaw.x ACC, $vf7, $vf5w\n"
        "vmaddw.x $vf7, $vf6, $vf0w\n"
        "qmfc2 $8, $vf7\n"
        "mtc1 $8, %0"
        : "=f"(r)
        : "f"(a), "f"(b), "r"(tbl)
        : "$8", "$9");
    return r;
}

/* d = the inverse of m, whose last column is {0, 0, 0, 1}. det is the determinant of its three rows and three columns */
inline void vu0Inverse(f32 (*d)[4], const f32 (*m)[4], f32 det) {
    __asm__ __volatile__(
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf10\n"
        "vdiv Q, $vf0w, $vf10x\n"
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 16(%1)\n"
        "lqc2 $vf6, 32(%1)\n"
        "vopmula.xyz ACC, $vf5, $vf6\n"
        "vopmsub.xyz $vf7, $vf6, $vf5\n"
        "vopmula.xyz ACC, $vf6, $vf4\n"
        "vopmsub.xyz $vf8, $vf4, $vf6\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf9, $vf5, $vf4\n"
        "vwaitq\n"
        "lqc2 $vf10, 48(%1)\n"
        "vmulq.xyz $vf4, $vf7, Q\n"
        "vmulq.xyz $vf5, $vf8, Q\n"
        "vmulq.xyz $vf6, $vf9, Q\n"
        "vmul.xyz $vf7, $vf4, $vf10\n"
        "vmul.xyz $vf8, $vf5, $vf10\n"
        "vmul.xyz $vf9, $vf6, $vf10\n"
        "vaddz.x $vf7, $vf7, $vf7z\n"
        "vaddz.x $vf8, $vf8, $vf8z\n"
        "vaddz.x $vf9, $vf9, $vf9z\n"
        "vsubw.w $vf10, $vf0, $vf0w\n"
        "vaddy.x $vf7, $vf7, $vf7y\n"
        "vaddy.x $vf8, $vf8, $vf8y\n"
        "vaddy.x $vf9, $vf9, $vf9y\n"
        "vsubx.w $vf4, $vf10, $vf7x\n"
        "vsubx.w $vf5, $vf10, $vf8x\n"
        "vsubx.w $vf6, $vf10, $vf9x\n"
        "qmfc2 $8, $vf4\n"
        "qmfc2 $9, $vf5\n"
        "qmfc2 $10, $vf6\n"
        "qmfc2 $11, $vf0\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "pcpyud $11, $13, $15\n"
        "sq $8, 0(%0)\n"
        "sq $9, 16(%0)\n"
        "sq $10, 32(%0)\n"
        "sq $11, 48(%0)"
        :
        : "r"(d), "r"(m), "f"(det)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

/* Holds each number of d between 0 and 1; the last row is multiplied by s first, but for its w */
inline void vu0ClampMatrix(f32 (*d)[4], f32 s) {
    __asm__ __volatile__(
        "mfc1 $8, %1\n"
        "qmtc2 $8, $vf1\n"
        "lqc2 $vf5, 48(%0)\n"
        "lqc2 $vf2, 0(%0)\n"
        "lqc2 $vf3, 16(%0)\n"
        "lqc2 $vf4, 32(%0)\n"
        "vmulx.xyz $vf5, $vf5, $vf1x\n"
        "vmaxx.xyzw $vf2, $vf2, $vf0x\n"
        "vmaxx.xyzw $vf3, $vf3, $vf0x\n"
        "vmaxx.xyzw $vf4, $vf4, $vf0x\n"
        "vmaxx.xyzw $vf5, $vf5, $vf0x\n"
        "vminiw.xyzw $vf2, $vf2, $vf0w\n"
        "vminiw.xyzw $vf3, $vf3, $vf0w\n"
        "vminiw.xyzw $vf4, $vf4, $vf0w\n"
        "vminiw.xyzw $vf5, $vf5, $vf0w\n"
        "sqc2 $vf2, 0(%0)\n"
        "sqc2 $vf3, 16(%0)\n"
        "sqc2 $vf4, 32(%0)\n"
        "sqc2 $vf5, 48(%0)"
        :
        : "r"(d), "f"(s)
        : "$8");
}

#endif
