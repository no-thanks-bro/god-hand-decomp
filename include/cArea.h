/* An area of the ground with a height: a shape with four corners or a circle. */
#ifndef CAREA_H
#define CAREA_H

#include "types.h"
#include "vec.h"

class cBoundingBox;

class cArea {
public:
    enum {
        CORNER_NUM = 4
    };
    enum {
        KIND_QUAD = 1,
        KIND_CIRCLE = 2
    };

    /* a corner, or the center of a circle */
    struct Point {
        f32 x;
        f32 z;
    };

    bool HitCheck(const cVec &pos) const;
    bool HitCheck(const cVec &pos, f32 scale) const; /* the area larger or smaller */
    bool hitCheckQuad(const cVec &pos) const;
    bool hitCheckQuad(const cVec &pos, f32 scale) const;
    bool hitCheckCircle(const cVec &pos) const;
    bool hitCheckCircle(const cVec &pos, f32 scale) const;
    void set(const cVec &pos, f32 width, f32 depth, f32 height, u8 kind); /* pos: the middle of the bottom */
    void AreaGetCenterPos(cVec &pos);

    u8 m_IsSet;         /* 0x00 1 in an area that is set. GUESS: the name */
    u8 m_Kind;          /* 0x01 */
    s16 field_0x02;     /* 0x02 */
    f32 m_Y;            /* 0x04 the bottom */
    f32 m_Height;       /* 0x08 */
    f32 m_Radius;       /* 0x0C of a circle; half the width of a shape with four corners */
    Point m_Corner[CORNER_NUM]; /* 0x10 the first is the center of a circle */
    /* size 0x30 */
};

/* whether pos is in the box or not further away from its middle than half its size and x, y, z. GUESS: the name */
int isNearBox(const cBoundingBox &box, const cMatrix &mtx, const cVec &pos, f32 x, f32 y, f32 z);

#endif
