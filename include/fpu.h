/* The square root as the game's programmers wrote it, beside sqrtf() of the C library, which the compiler follows with a test for a negative number.
   The conversions of numbers are of the same kind. The names are a GUESS: the disc has none. */
#ifndef FPU_H
#define FPU_H

#include "types.h"
#include "math.h"

inline f32 fpuSqrt(f32 x) {
    f32 r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* x without its fraction, as a whole number; the memory is read again behind it */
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

/* x without its fraction; the memory is read again behind it */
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

/* The size of x without its sign.
   FAKE: a loop that runs once; without it the instruction moves behind the ones that follow */
inline f32 fpuAbs(f32 x) {
    do {
        return fabsf(x);
    } while (0);
}

#endif
