/* The square root as the game's programmers wrote it, beside sqrtf() of the C library, which the compiler follows with a test for a negative number.
   The conversions of numbers are of the same kind. The names are a GUESS: the disc has none. */
#ifndef FPU_H
#define FPU_H

#include "types.h"

inline f32 fpuSqrt(f32 x) {
    f32 r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* a whole number as f32; the memory is read again behind it, as behind each of the following */
inline f32 itof(int x) {
    f32 r;
    __asm__ __volatile__(
        "mtc1 %1, %0\n"
        "nop\n"
        "cvt.s.w %0, %0"
        : "=f"(r)
        : "r"(x)
        : "memory");
    return r;
}

/* x without its fraction, as a whole number */
inline int ftoi(f32 x) {
    int r;
    __asm__ __volatile__(
        "cvt.w.s %0, %0\n"
        "mfc1 %1, %0"
        : "=f"(x), "=r"(r)
        : "0"(x)
        : "memory");
    return r;
}

/* x without its fraction */
inline f32 fpuTruncate(f32 x) {
    f32 r;
    __asm__ __volatile__(
        "cvt.w.s $f0, %1\n"
        "cvt.s.w %0, $f0"
        : "=f"(r)
        : "f"(x)
        : "$f0", "memory");
    return r;
}

/* the fraction of x */
inline f32 fpuFraction(f32 x) {
    f32 r;
    __asm__ __volatile__(
        "cvt.w.s $f0, %1\n"
        "cvt.s.w $f0, $f0\n"
        "sub.s %0, %1, $f0"
        : "=f"(r)
        : "f"(x)
        : "$f0", "memory");
    return r;
}

#endif
