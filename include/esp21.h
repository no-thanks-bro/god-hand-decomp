#ifndef ESP21_H
#define ESP21_H

#include "types.h"
#include "espWork.h"

/* An effect that is drawn several times, along a circle or a line. */
class esp21 : public espBase
{
public:
    enum eType
    {
        TYPE_CIRCLE = 0,
        TYPE_LINE = 1,
        TYPE_NUM = 3
    };
    enum eAxis
    {
        AXIS_Y = 0,
        AXIS_Z = 1
    };

    esp21();
    virtual ~esp21() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    int m_Type;          /* 0x2B0 eType */
    int m_Axis;          /* 0x2B4 eAxis, the one of the circle */
    u32 m_Num;           /* 0x2B8 how often it is drawn */
    u8 field_0x2bc[0x4]; /* 0x2BC */
    cVec m_StartPos;     /* 0x2C0 the center of the circle */
    bool m_IsRandom;     /* 0x2D0 random angles, not the same steps */
    u8 field_0x2d1[0x3]; /* 0x2D1 */
    u32 m_Seed;          /* 0x2D4 the same places in each frame */
    f32 m_Range;         /* 0x2D8 how far the single ones are above and below the circle */
    u8 field_0x2dc[0x4]; /* 0x2DC */
    cVec m_HalfLine;     /* 0x2E0 from the middle of the line to its end */
    /* size 0x2F0 */
};

#endif
