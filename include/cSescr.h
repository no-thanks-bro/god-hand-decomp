/* The sounds that belong to places of a room: rivers, fires, machines. */
#ifndef CSESCR_H
#define CSESCR_H

#include "types.h"
#include "vec.h"

/* the file with them (TS). GUESS: the name */
struct SESCR_HEAD {
    char m_Name[4]; /* 0x0 */
    f32 m_Version;  /* 0x4 */
    int m_Ofs;      /* 0x8: of the first one */
    int m_Num;      /* 0xC: since version 1.1 */
};

/* where a sound is and which one. GUESS: the names of all members but the kinds of its place */
struct SESCR_PARAM {
    int field_0x0;      /* 0x0 */
    u16 m_Radius;       /* 0x4: of its place; for a box half of its width */
    u16 m_Height;       /* 0x6 */
    u8 field_0x8[0x2];  /* 0x8 */
    u16 m_IsNoSound;    /* 0xA: it makes no sound, only the state changes */
    u16 m_Blk;          /* 0xC: eSeBlk */
    s16 m_No;           /* 0xE */
};

/* one of them as it lies in the file; its points stand behind it */
class cSescr {
public:
    /* GUESS: the name */
    struct POINT {
        cVec m_Pos; /* 0x0 */
    };
    enum eFlag {
        FLAG_ON = 0x1,
        FLAG_NEAR = 0x2 /* the player is in its place */
    };
    /* m_Shape, the form of its place */
    enum eShape {
        SHAPE_CYLINDER, /* from the first point to the second */
        SHAPE_BOX,
        SHAPE_SPHERE,
        SHAPE_CYLINDER_Y
    };
    /* m_State */
    enum eState {
        STATE_WAIT,
        STATE_START,
        STATE_PLAY,
        STATE_STOP,
        STATE_END
    };

    void Move();
    void moveSound(); /* GUESS: the name */
    int At_ck(cVec *pPos, f32 radius, cVec *pHit); /* is pPos in its place; sets m_Dist and FLAG_NEAR */

    /* what comes behind it in the file */
    cSescr *GetNext() { return (cSescr *)((POINT *)this + m_PointNum) + 1; }

    cSescr *m_pNext;      /* 0x00: in the file: 1: there is one more behind it */
    u8 field_0x04[0x8];   /* 0x04 */
    u8 m_Flag;            /* 0x0C: eFlag */
    u8 m_Shape;           /* 0x0D: eShape */
    u8 m_PointNum;        /* 0x0E */
    u8 field_0x0f;        /* 0x0F */
    u16 m_Dist;           /* 0x10: from the player */
    u8 m_IsPause;         /* 0x12: GUESS: not 0: moveSound is not called */
    u8 m_State;           /* 0x13: eState */
    int m_SeId;           /* 0x14: eSndId; 0: it does not play */
    u8 field_0x18[0x8];   /* 0x18 */
    SESCR_PARAM m_Param;  /* 0x20 */
    /* 0x30: its points, m_PointNum of them */
};

#endif
