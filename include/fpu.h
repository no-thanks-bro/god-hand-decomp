/* The square root as the game's programmers wrote it, beside sqrtf() of the C library, which the compiler follows with a test for a negative number.
   The name is a GUESS: the disc has none. */
#ifndef FPU_H
#define FPU_H

#include "types.h"

inline f32 fpuSqrt(f32 x) {
    f32 r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#endif
