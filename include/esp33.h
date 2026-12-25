#ifndef ESP33_H
#define ESP33_H

#include "types.h"
#include "espWork.h"

/* An effect of the far distance: it follows the camera, but only by a part of the way. */
class esp33 : public espBase
{
public:
    esp33();
    virtual ~esp33() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();

    cVec m_StartPos;    /* 0x2B0 */
    f32 m_Rate;         /* 0x2C0 1: it stays at the same distance from the camera */
    u8 field_0x2c4[0xC]; /* 0x2C4 */
    /* size 0x2D0 */
};

#endif
