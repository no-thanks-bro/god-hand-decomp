/* The picture itself once more over itself, moved, larger or smaller around a place, and that may swing: heat, water, a blow. */
#ifndef ESP18_H
#define ESP18_H

#include "types.h"
#include "espWork.h"

class esp18 : public espBase {
public:
    enum eAlphaType
    {
        ALPHA_TYPE_EDGE,   /* m_Alpha counts for the edge */
        ALPHA_TYPE_CENTER, /* m_Alpha counts for the center */
        ALPHA_TYPE_NONE,   /* it does not count */
        ALPHA_TYPE_NUM
    };

    virtual ~esp18() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    /* The center of the texture, and how much is cut off at each side; 1 is the whole picture. With a speed they swing. */
    f32 m_ShiftMaxS; /* 0x2B0 */
    f32 m_ShiftMaxT; /* 0x2B4 */
    f32 m_ShiftS;    /* 0x2B8 */
    f32 m_ShiftT;    /* 0x2BC */
    f32 m_AngS;      /* 0x2C0 */
    f32 m_AngT;      /* 0x2C4 */
    f32 m_SpeedS;    /* 0x2C8 */
    f32 m_SpeedT;    /* 0x2CC */
    f32 m_ZoomMax;   /* 0x2D0 */
    f32 m_Zoom;      /* 0x2D4 */
    f32 m_ZoomAng;   /* 0x2D8 */
    f32 m_ZoomSpeed; /* 0x2DC */
    u8 m_AlphaType;  /* 0x2E0 eAlphaType */
    u8 m_Alpha;      /* 0x2E1 255: like the picture */
    u8 m_DrawType;   /* 0x2E2 eCopy, 0: none. COPY_BEFORE: the small copy of the picture is drawn. GUESS */
    /* size 0x2F0 */
};

#endif
