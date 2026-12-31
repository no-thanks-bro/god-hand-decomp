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

/* a number of 16 bits: 1 bit sign, 5 bits exponent, 10 bits mantissa */
u16 F32toF16(f32 x);
f32 F16toF32(u16 half);
f32 unpackF16(u32 half); /* the same without a branch. GUESS: the names of the next three */
union F32X4 {
    u32 bits[4]; /* numbers of 16 bits */
    f32 f[4];
};
void unpackF16x4(F32X4 &dst, const F32X4 &src);

/* seen from the front: 1 or -1 for the two sides of the line, 0 on it */
int chack_point_line(const cVec &a, const cVec &b, const cVec &pos);
/* the point of the line that is nearest to pos; the line goes on behind a and b */
void GetPointCalcPointLine(const cVec &a, const cVec &b, const cVec &pos, cVec *point);
/* the distance between a and b only; point may be NULL */
f32 GetDistCalcPointSegment(const cVec &a, const cVec &b, const cVec &pos, cVec *point);
f32 RoundFloat(f32 x, f32 unit); /* to a multiple of unit */

/* GUESS: the names from here on */
/* from c to the line through a and b, at a right angle to it; not of length 1 */
cVec GetDirPointToLine(const cVec &a, const cVec &b, const cVec &c);
f32 GetDistPointToLine(const cVec &a, const cVec &b, const cVec &c); /* the line goes on behind a and b */
int isInsideQuad(const cVec &pos, const cVec &a, const cVec &b, const cVec &c, const cVec &d); /* seen from above; a to d: the corners */
void MtxInterpolate(cMatrix &dst, const cMatrix &a, const cMatrix &b, f32 rate); /* rate 0 gives a, 1 gives b */

#endif
