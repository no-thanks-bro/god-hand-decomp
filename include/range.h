/* The test whether a number lies in a range. */
#ifndef RANGE_H
#define RANGE_H

/* GUESS: the name; the game only shows the code */
/* min is in the range, max is not */
inline bool isInRange(const int &no, const int &min, const int &max) { return no >= min && no < max; }

/* GUESS: the name; the game only shows the code */
inline f32 clamp(const f32 &x, const f32 &min, const f32 &max) { return x < min ? min : (max < x ? max : x); }

/* GUESS: the name. For a choice in a menu: before min comes max, behind max comes min */
#define LOOP_NO(no, min, max) ((no) < (min) ? (max) : (no) > (max) ? (min) : (no))

#endif
