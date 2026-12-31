/* One part of what stands on the screen during the game: a group of pictures that can slide to its place. */
#ifndef CCOCKBASE_H
#define CCOCKBASE_H

#include "types.h"
#include "cIDBase.h"

class cCockBase {
public:
    virtual ~cCockBase() {}
    virtual void systemInit(); /* once; the derived class loads its pictures */
    virtual void roomInit();   /* for each room */
    virtual void move();       /* slides m_Offset */
    virtual void trans();      /* draws; the derived class does it with m_ID */

    cIDBase m_ID;           /* 0x00 */
    f32 m_SlideStartX;      /* 0x50 */
    f32 m_SlideStartY;      /* 0x54 */
    f32 m_SlideEndX;        /* 0x58 */
    f32 m_SlideEndY;        /* 0x5C */
    f32 m_OffsetX;          /* 0x60 */
    f32 m_OffsetY;          /* 0x64 */
    f32 field_0x68;         /* 0x68 */
    f32 field_0x6c;         /* 0x6C */
    s16 m_SlideFrames;      /* 0x70 length of the slide */
    s16 m_SlideCount;       /* 0x72 0 to m_SlideFrames */
    u8 m_IsStop;            /* 0x74 move() does nothing */
    u8 m_IsSlide;           /* 0x75 a slide is running */
    u8 m_IsSlideOut;        /* 0x76 the slide goes to its end, else back to its start */
    u8 m_IsNoMove;          /* 0x77: cCockpit does not call move() */
    u8 m_IsNoTrans;         /* 0x78: it is not drawn */
    s8 m_State;             /* 0x79 each derived class has its own */
    u8 field_0x7a;          /* 0x7A */
    u8 field_0x7b;          /* 0x7B */
    u8 field_0x7c;          /* 0x7C */
    /* 0x80: virtual table */
    /* size 0x90 */
};

#endif
