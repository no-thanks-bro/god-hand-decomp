/* The map in the corner of the screen, with a mark for each enemy and thing near the player. */
#ifndef CCOCKRADER_H
#define CCOCKRADER_H

#include "types.h"
#include "cCockBase.h"
#include "cIDBase.h"

class cPlBase;

class cCockRader : public cCockBase {
public:
    /* a mark and an arrow at the edge; cGameObj::field_0x531 is the type that an object gets, -1: none */
    enum {
        MARK_EM = 1,       /* GUESS: its size and colour go up and down */
        MARK_EM_NEXT = 3,  /* GUESS: drawn on a MARK_FLASH */
        MARK_FLASH = 4,    /* becomes brighter again and again, above a MARK_EM_NEXT */
        MARK_5 = 5,
        MARK_6 = 6,
        MARK_NUM = 7,
        MARK_ARROW = 8,    /* too far away, MARK::x is the angle */
        MARK_ARROW_EM = 9  /* the same for MARK_EM and MARK_FLASH */
    };
    enum {
        MARK_MAX = 64,
        WORK_NUM = 2,
        ANIM_FRAMES = 16
    };

    struct MARK {
        f32 x;     /* 0x0 */
        f32 y;     /* 0x4 */
        u32 color; /* 0x8 */
        u8 type;   /* 0xC */
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();

    int field_0x090;            /* 0x090 */
    u32 *m_pTex;                /* 0x094 the picture with the marks */
    cPlBase *m_pPlayer;         /* 0x098 */
    MARK m_Mark[MARK_MAX];      /* 0x09C */
    int m_MarkNum;              /* 0x49C */
    cIDWork *m_pWork[WORK_NUM]; /* 0x4A0 */
    cIDBase m_BackID;           /* 0x4B0 GUESS: what lies below the marks */
    cIDBase m_ArrowID;          /* 0x500 */
    cIDBase m_ArrowEmID;        /* 0x550 */
    cIDWork *m_pBackWork;       /* 0x5A0 */
    cIDWork *m_pArrowWork;      /* 0x5A4 */
    cIDWork *m_pArrowEmWork;    /* 0x5A8 */
    u8 field_0x5ac[0x24];       /* 0x5AC */
    f32 m_Range;                /* 0x5D0 how far it shows */
    f32 m_MarkScale;            /* 0x5D4 of MARK_EM */
    cIDColor m_MarkColor;       /* 0x5D8 of MARK_EM */
    s8 m_AnimCount;             /* 0x5DC 0 to ANIM_FRAMES */
    u8 field_0x5dd;             /* 0x5DD */
    /* size 0x5E0 */
};

#endif
