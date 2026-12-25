/* Points, lines and shapes. */
#ifndef MOTION_MATH_H
#define MOTION_MATH_H

#include "vec.h"

/* GUESS: the names of the values */
enum LenPosLineReslt {
    LEN_POS_LINE_START, /* the start of the line is the nearest place */
    LEN_POS_LINE_END,
    LEN_POS_LINE_BETWEEN
};

f32 LengthPositionToGivenLine(const cVec &pos, const cVec &start, const cVec &end, LenPosLineReslt *pResult);
/* GUESS: the names of these two */
cVec getLineNormal(const cVec &start, const cVec &end, const cVec &pos); /* points from the line to pos or away from it, any length */
/* from pos in the direction of target, as far as pos is away from the line */
cVec getFootOnLine(const cVec &start, const cVec &end, const cVec &pos, const cVec &target);

extern "C" {
int func_001573C8(const cVec &pos, const cVec &a, const cVec &b, const cVec &c, const cVec &d); /* a to d: the corners of a shape */
}

#endif
