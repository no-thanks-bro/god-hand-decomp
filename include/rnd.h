/* Random numbers. */
#ifndef RND_H
#define RND_H

#include "types.h"

/* They lie among the variables that all files share. */
extern u32 RndSeed;  /* of Rnd() */
extern u32 RndSeed2; /* of fRnd() */

void RndInit();
void SetRndSeed(u32 seed); /* GUESS: only its last instruction is left */
u32 Rnd();                 /* 0 to 255 */
void SetRndSeed2(u32 seed); /* GUESS: only its last instruction is left */
f32 fRndNot0();            /* like fRnd(), but never 0 */
f32 fRnd();                /* 0 to 2 */

u32 irand();
f32 fRand0_1();
f32 fRand1_1(); /* -1 to 1 */
f32 frand(f32 min, f32 max);

/* The same with a sequence of their own, whose last number the caller keeps. */
u32 irand(u32 *seed);
f32 fRand0_1(u32 *seed);
f32 fRand1_1(u32 *seed);
f32 frand(u32 *seed, f32 min, f32 max);

#endif
