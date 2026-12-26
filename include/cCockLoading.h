/* The sign that runs while the game loads. */
#ifndef CCOCKLOADING_H
#define CCOCKLOADING_H

#include "types.h"
#include "cCockBase.h"

class cCockLoading : public cCockBase {
public:
    /* the parts of the picture */
    enum {
        WORK_LIGHT0 = 0, /* GUESS: two pictures that run through the frame */
        WORK_LIGHT1 = 1,
        WORK_LINE = 2,
        WORK_TEXT = 3,
        LIGHT_NUM = 2,
        MESS_NONE = -1
    };
    enum {
        LINE_W = 256
    };

    /* the part of the texture that a light shows */
    struct UV {
        f32 u0; /* 0x0 */
        f32 u1; /* 0x4 */
        f32 v0; /* 0x8 */
        f32 v1; /* 0xC */
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();

    UV m_Uv[LIGHT_NUM]; /* 0x90 */
    f32 m_LineOffsetX;  /* 0xB0 */
    f32 m_LineX;        /* 0xB4 */
    f32 m_LineW;        /* 0xB8 */
    u8 field_0xbc;      /* 0xBC */
    s16 m_MessNo;       /* 0xBE MESS_NONE: no text */
    /* size 0xC0 */
};

#endif
