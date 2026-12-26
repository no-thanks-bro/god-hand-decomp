#ifndef ESP31_H
#define ESP31_H

#include "types.h"
#include "espStrip.h"

/* A band that swings and is pulled along like a piece of cloth. */
class esp31 : public espStrip
{
public:
    esp31();
    virtual ~esp31();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();

    cVec *m_pSpeed;       /* 0x2F0 of each point */
    u8 field_0x2f4[0xC];  /* 0x2F4 */
    cVec m_Force;         /* 0x300 pulls at all points, turned by the two angles */
    f32 m_MaxLength;      /* 0x310 between two points, 0: no limit */
    f32 m_Spring;         /* 0x314 how strong the points pull at each other */
    f32 m_SpeedKeep;      /* 0x318 the part of the speed that is left after a frame */
    f32 m_SwingSize;      /* 0x31C */
    f32 m_SwingSpeed;     /* 0x320 */
    f32 m_AngY;           /* 0x324 */
    f32 m_AngZ;           /* 0x328 */
    u8 m_SwingEnd;        /* 0x32C the points in front of this one swing */
    u8 field_0x32d[0x3];  /* 0x32D */
    f32 m_SwingAng;       /* 0x330 */
    /* size 0x340 */
};

#endif
