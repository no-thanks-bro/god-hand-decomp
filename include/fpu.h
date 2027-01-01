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

/* A whole number as f32; the memory is read again behind it */
inline f32 itof(int x) {
    f32 r;
    __asm__ __volatile__(
        "mtc1 %1, %0\n"
        "cvt.s.w %0, %0"
        : "=f"(r)
        : "r"(x)
        : "memory");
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

/* The fraction of x: x - fpuTruncate(x) in one step; the memory is read again behind it */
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

/* What is left of x when range is taken off as often as it goes into it. GUESS: the name */
inline f32 fpuRemainder(f32 x, f32 range) {
    f32 r;
    __asm__ __volatile__(
        "div.s $f1, %1, %2\n"
        "cvt.w.s $f0, $f1\n"
        "cvt.s.w $f0, $f0\n"
        "sub.s $f0, $f1, $f0\n"
        "mul.s %0, $f0, %2"
        : "=f"(r)
        : "f"(x), "f"(range)
        : "$f0", "$f1");
    return r;
}

/* The next whole number that is not below x, for an x that is not below zero */
inline int fpuCeil(f32 x) {
    int r;
    __asm__ __volatile__(
        "cvt.w.s $f0, %1\n"
        "cvt.s.w $f1, $f0\n"
        "mfc1 %0, $f0\n"
        "c.eq.s $f1, %1\n"
        "bc1tl 1f\n"
        "addiu %0, %0, 1\n"
        "1:"
        : "=r"(r)
        : "f"(x)
        : "$f0", "$f1");
    return r;
}

/* The size of x without its sign; unlike fabsf() it stays at its place between the other instructions */
inline f32 fpuAbs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#endif
