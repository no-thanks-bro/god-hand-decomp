/* The way one place has to turn to look at another. */
#ifndef TURN_H
#define TURN_H

#include "types.h"

/* the angle from ang to the direction in which dest lies, at most max to each side */
f32 Turn_dest(const f32 *pos, f32 ang, const f32 *dest, f32 max);
f32 getTurnAng(const f32 *pos, f32 ang, const f32 *dest); /* the same without a limit */
f32 Turn_dest_dir(f32 ang, f32 dest, f32 max);
/* 1: dest lies in front of pos, at most range to the side */
int Dest_ck(const f32 *pos, f32 ang, const f32 *dest, f32 range);

/* GUESS: the name; an angle without its sign */
inline f32 absF(const f32 &x) { return x < 0.0f ? -x : x; }

#endif
