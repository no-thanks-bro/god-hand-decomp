#ifndef ESP24_H
#define ESP24_H

#include "types.h"
#include "espWork.h"

/* No picture: it shakes the camera. */
class esp24 : public espBase {
public:
    enum
    {
        TIME_ENDLESS = -1 /* as long as the effect is there. GUESS: the name */
    };

    virtual ~esp24();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    bool isCameraNear();

    s16 m_TimeY;         /* 0x2B0 frames or TIME_ENDLESS */
    s16 m_TimeX;         /* 0x2B2 the same */
    u8 field_0x2b4[0x4]; /* 0x2B4 */
    f32 m_Range;         /* 0x2B8 so near the camera has to be, in thousandths; 0: everywhere */
    /* size 0x2C0 */
};

#endif
