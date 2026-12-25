/* The test whether a number lies in a range. */
#ifndef RANGE_H
#define RANGE_H

#include "types.h"

/* GUESS: the names; the game only shows the code */
/* FAKE: gives back what it gets; only a condition that goes through a parameter of type u8 gives the code of the game */
inline u8 toFlag(u8 on) { return on; }
/* min is in the range, max is not */
inline int isInRange(const int &no, const int &min, const int &max) { return toFlag(no >= min && no < max); }

#endif
