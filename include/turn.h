/* The way one place has to turn to look at another. */
#ifndef TURN_H
#define TURN_H

#include "types.h"

/* the angle from ang to the direction in which dest lies, at most max to each side */
f32 Turn_dest(const f32 *pos, f32 ang, const f32 *dest, f32 max);
f32 getTurnAng(const f32 *pos, f32 ang, const f32 *dest); /* the same without a limit */
f32 Turn_dest_dir(f32 ang, f32 dest, f32 max);
f32 Ang_mult_late(f32 ang, f32 dest, f32 rate); /* between the two angles; rate 1: ang */
f32 Diff_theta(f32 ang1, f32 ang2); /* ang1 - ang2, from -PI to PI */
/* 1: dest lies in front of pos, at most range to the side */
int Dest_ck(const f32 *pos, f32 ang, const f32 *dest, f32 range);

/* GUESS: the name; an angle without its sign */
inline f32 absF(const f32 &x) { return x < 0.0f ? -x : x; }

#endif
