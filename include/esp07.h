/* The picture itself, a few times over itself and each time a little larger, around a place: a glare. */
#ifndef ESP07_H
#define ESP07_H

#include "types.h"
#include "espWork.h"

class esp07 : public espBase
{
public:
    esp07();
    virtual ~esp07() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    f32 getNearRate(); /* 1 at the camera, 0 at m_Distance. GUESS: the name */

    f32 m_ZoomMax;       /* 0x2B0 */
    f32 m_Zoom;          /* 0x2B4 so much is cut off at each side, 1 is the whole picture */
    f32 field_0x2b8;     /* 0x2B8 ? */
    f32 m_ZoomSpeed;     /* 0x2BC GUESS: it is only set */
    f32 m_CenterX;       /* 0x2C0 the place on the screen, in pixels */
    f32 m_CenterY;       /* 0x2C4 */
    f32 m_Distance;      /* 0x2C8 farther away it is not to be seen; 0: everywhere the same */
    u8 field_0x2cc;      /* 0x2CC ? m_ParamI[0] */
    u8 field_0x2cd;      /* 0x2CD ? */
    s8 m_Num;            /* 0x2CE how many times */
    u8 field_0x2cf;      /* 0x2CF ? */
    f32 field_0x2d0;     /* 0x2D0 ? m_ParamF[1] */
    /* size 0x2E0 */
};

#endif
