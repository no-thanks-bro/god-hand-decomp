/* The coloured sheet over the whole picture that scenes and rooms fade in and out with. */
#ifndef CLASSFADE_H
#define CLASSFADE_H

#include "types.h"
#include "gp.h"

/* GUESS: the names of the values */
enum eFadeStatus {
    FADE_ON = 0x01,
    FADE_KEEP = 0x02,      /* the last colour stays when the time is over, until kill() */
    FADE_END = 0x04,       /* the time is over and the last colour stays */
    FADE_NO_ZTEST = 0x08,
    FADE_NO_ZTEST2 = 0x10  /* the same effect as FADE_NO_ZTEST */
};

enum eFadeBlend {
    FADE_BLEND_NORMAL = 0,
    FADE_BLEND_ADD = 1,
    FADE_BLEND_SUB = 2
};

class classFADE {
public:
    union COLOR {
        u32 rgba;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } c;
    };

    /* status: eFadeStatus, blend: eFadeBlend; the colours are 0xAABBGGRR */
    void start(u32 priority, u32 status, u32 blend, u32 from, u32 to, u32 time);
    void move();
    void kill();
    u8 status();
    void setOt(eOtType type, u32 no);
    void init();
    bool isEnd() { return (m_Status & FADE_END) != 0; } /* GUESS: the name */

    u64 m_Alpha;      /* 0x00 ALPHA register of the GS */
    u16 m_X;          /* 0x08 1/16 of a pixel, like the next three */
    u16 m_Y;          /* 0x0A */
    u16 m_W;          /* 0x0C */
    u16 m_H;          /* 0x0E */
    COLOR m_From;     /* 0x10 */
    COLOR m_To;       /* 0x14 */
    u16 m_Time;       /* 0x18 */
    u16 m_Count;      /* 0x1A frames since the start */
    u8 m_Status;      /* 0x1C eFadeStatus */
    u8 m_Priority;    /* 0x1D the larger, the farther behind */
    eOtType m_OtType; /* 0x20 */
    u32 m_OtNo;       /* 0x24 */
};

extern classFADE Fade;

#endif
