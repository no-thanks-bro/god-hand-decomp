/* Flags that are kept as the bits of one word and asked for by their number. */
#ifndef BIT_H
#define BIT_H

#include "types.h"

/* GUESS: the names; the game only shows the code of the three */
inline s64 bitTest(u32 flag, int no) { return ((s64)flag >> no) & 1; }
inline void bitOn(u32 &flag, int no) { flag |= 1 << no; }
inline void bitOff(u32 &flag, int no) { flag &= ~(1 << no); }

#endif
