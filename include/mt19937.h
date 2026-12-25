/* The random numbers of the Mersenne Twister (public algorithm of Matsumoto and Nishimura). */
#ifndef MT19937_H
#define MT19937_H

#include "types.h"

void init_genrand(u32 seed);
u32 genrand_int32();
f32 genrand_real(); /* 0 to 1 */

#endif
