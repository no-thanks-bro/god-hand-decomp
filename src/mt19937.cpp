#include <new>
#include <string.h>
#include "mt19937.h"
#include "cHeap.h"
#include "memory.h"

/* The Mersenne Twister, as its authors published it. */
#define N 624
#define M 397
#define MATRIX_A 0x9908B0DF
#define UPPER_MASK 0x80000000
#define LOWER_MASK 0x7FFFFFFF

static u32 mt[N];
static int mti = N + 1;

void init_genrand(u32 s) {
    mt[0] = s;
    for (mti = 1; mti < N; mti++) {
        mt[mti] = 1812433253UL * (mt[mti - 1] ^ (mt[mti - 1] >> 30)) + mti;
    }
}

/* The same from a row of numbers. GUESS: nothing calls this function, all that is left of it in the game is its last instruction */
void init_by_array(u32 init_key[], u32 key_length) {
    int i, j, k;
    init_genrand(19650218);
    i = 1;
    j = 0;
    k = (N > key_length ? N : key_length);
    for (; k; k--) {
        mt[i] = (mt[i] ^ ((mt[i - 1] ^ (mt[i - 1] >> 30)) * 1664525)) + init_key[j] + j;
        i++;
        j++;
        if (i >= N) {
            mt[0] = mt[N - 1];
            i = 1;
        }
        if (j >= key_length) {
            j = 0;
        }
    }
    for (k = N - 1; k; k--) {
        mt[i] = (mt[i] ^ ((mt[i - 1] ^ (mt[i - 1] >> 30)) * 1566083941)) - i;
        i++;
        if (i >= N) {
            mt[0] = mt[N - 1];
            i = 1;
        }
    }
    mt[0] = 0x80000000;
}

u32 genrand_int32() {
    u32 y;
    static u32 mag01[2] = {0x0, MATRIX_A};

    if (mti >= N) {
        int kk;

        if (mti == N + 1) {
            init_genrand(5489);
        }
        for (kk = 0; kk < N - M; kk++) {
            y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
            mt[kk] = mt[kk + M] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        for (; kk < N - 1; kk++) {
            y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
            mt[kk] = mt[kk + (M - N)] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        y = (mt[N - 1] & UPPER_MASK) | (mt[0] & LOWER_MASK);
        mt[N - 1] = mt[M - 1] ^ (y >> 1) ^ mag01[y & 0x1];
        mti = 0;
    }

    y = mt[mti++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

/* GUESS: the name, and the text around the two instructions; no other place converts a number in this way */
inline f32 randToFloat(int x) {
    f32 r;
    __asm__ __volatile__(
        ".set noreorder\n"
        "mtc1 %1, $f4\n"
        "cvt.s.w %0, $f4\n"
        ".set reorder"
        : "=f"(r)
        : "r"(x)
        : "$f4");
    return r;
}

/* a number from 0 to 1 */
f32 genrand_real() {
    return randToFloat(genrand_int32() >> 1) * (1.0f / 2147483648.0f);
}

void *operator new(size_t size) {
    return _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
}

void *operator new[](size_t size) {
    return _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
}

void operator delete(void *p) {
    if (p) {
        cHeap::owner(p)->free(p);
    }
}

void operator delete[](void *p) {
    if (p) {
        cHeap::owner(p)->free(p);
    }
}
