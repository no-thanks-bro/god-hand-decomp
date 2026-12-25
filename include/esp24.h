#ifndef ESP24_H
#define ESP24_H

#include "types.h"
#include "espWork.h"

/* No picture: it shakes the camera. */
class esp24 : public espBase
{
public:
    esp24();
    virtual ~esp24();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    bool isCameraNear();

    s16 m_TimeY;   /* 0x2B0 frames, -1: as long as the effect is there */
    s16 m_TimeX;   /* 0x2B2 */
    u8 field_0x2b4[0x4]; /* 0x2B4 */
    f32 m_Range;   /* 0x2B8 0: everywhere */
    u8 field_0x2bc[0x4]; /* 0x2BC */
    /* size 0x2C0 */
};

#endif
