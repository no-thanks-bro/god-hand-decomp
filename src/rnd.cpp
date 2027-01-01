#include "rnd.h"
#include "mt19937.h"

void RndInit() {
    RndSeed = 0x3124;
    RndSeed2 = 0x66B;
    init_genrand(0xD8A9523D);
}

/* Sets the seed of Rnd(). GUESS: nothing calls this function, all that is left of it in the game is its last instruction */
void SetRndSeed(u32 seed) {
    RndSeed = seed;
}

u32 Rnd() {
    u32 n = (RndSeed & 0xFFFF) * 5;
    RndSeed = ((n & 0xFF) << 8) + ((n & 0xFF00) >> 8);
    return (u8)RndSeed;
}

/* Sets the seed of fRnd(). GUESS: nothing calls this function, all that is left of it in the game is its last instruction */
void SetRndSeed2(u32 seed) {
    RndSeed2 = seed;
}

f32 fRndNot0() {
    f32 value = fRnd();
    if (value <= 0.0f) {
        value += 1.0f;
    }
    return value;
}

f32 fRnd() {
    RndSeed2 *= 69069;
    return RndSeed2 * (1.0f / 4294967296.0f) * 2.0f;
}

u32 irand() {
    return genrand_int32();
}

f32 fRand0_1() {
    return genrand_real();
}

f32 fRand1_1() {
    return (genrand_real() - 0.5f) * 2.0f;
}

f32 frand(f32 min, f32 max) {
    f32 half = (max - min) * 0.5f;
    return half * fRand1_1() + (min + half);
}

u32 irand(u32 *seed) {
    *seed = *seed * 1664525 + 1013904223;
    return *seed;
}

f32 fRand0_1(u32 *seed) {
    *seed = *seed * 1664525 + 1013904223;
    u32 bits = (*seed & 0x7FFFFF) | 0x3F800000;
    return *(f32 *)&bits - 1.0f;
}

f32 fRand1_1(u32 *seed) {
    *seed = *seed * 1664525 + 1013904223;
    u32 bits = (*seed & 0x7FFFFF) | 0x3F800000;
    return *(f32 *)&bits * 2.0f - 2.0f - 1.0f;
}

f32 frand(f32 min, f32 max, u32 *seed) {
    f32 half = (max - min) * 0.5f;
    return half * fRand1_1(seed) + (min + half);
}
