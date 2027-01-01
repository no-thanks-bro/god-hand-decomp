/* The test whether a number lies in a range. */
#ifndef RANGE_H
#define RANGE_H

#include "types.h"

/* GUESS: the names of the next three. min is in the range, max is not */
inline bool isFrom(const int &no, const int &min) { return no >= min; }
inline bool isInRange(const int &no, const int &min, const int &max) { return no >= min && no < max; }
/* one side by reference: the game has it in a register and not in the instruction that compares */
inline bool isSame(int a, const int &b) { return a == b; }

/* GUESS: the names of the next four */
inline f32 minF(const f32 &a, const f32 &b) { return b < a ? b : a; }
inline f32 maxF(const f32 &a, const f32 &b) { return a < b ? b : a; }
inline f32 limit(const f32 &x, const f32 &min, const f32 &max) { return minF(max, maxF(min, x)); }
inline int limitInt(const int &x, const int &min, const int &max) {
    int no = x < min ? min : x;
    return no < max ? no : max;
}
/* the same with another order of the tests */
inline f32 limit2(const f32 &x, const f32 &min, const f32 &max) { return minF(max, maxF(x, min)); }
inline f32 clamp(const f32 &x, const f32 &min, const f32 &max) { return x < min ? min : (max < x ? max : x); }

/* GUESS: the name */
inline u32 min(const u32 &a, const u32 &b) { return b < a ? b : a; }

/* GUESS: the names */
inline f32 max(const f32 &a, const f32 &b) { return a > b ? a : b; }
inline f32 min(const f32 &a, const f32 &b) { return a < b ? a : b; }
inline int max(const int &a, const int &b) { return a > b ? a : b; }
inline int min(const int &a, const int &b) { return a < b ? a : b; }
inline f32 clampTo(const f32 &lowest, const f32 &x, const f32 &highest) { return min(max(lowest, x), highest); }

/* GUESS: the name. For a choice in a menu: before min comes max, behind max comes min */
#define LOOP_NO(no, min, max) ((no) < (min) ? (max) : (no) > (max) ? (min) : (no))

#endif
