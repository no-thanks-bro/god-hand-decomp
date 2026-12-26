/* A sound that plays or waits. cSnd has 64 of them; those in use are in a list that begins at cSnd::m_pSeTop. */
#ifndef CSE_H
#define CSE_H

#include "types.h"
#include "cObj.h"

class cParts;

/* GUESS: the names of the class and of all in it */
class cSe {
public:
    /* m_Flag */
    enum {
        FLAG_PLAY = 0x1 /* the sound driver plays it */
    };
    /* numbers of the bits of m_Flag */
    enum {
        BIT_REQUEST = 2,
        BIT_SCENE = 3   /* ends when a scene is skipped */
    };

    cSe();
    int IsUse();
    void Init();
    void Move();
    int Call(s16 blk, s16 no, cObj &obj, cParts *parts, u32 a, int b);
    int Call(s16 blk, s16 no, f32 *pos, u32 a, int b);
    int Call(s16 blk, s16 no, s16 a, s16 b, u32 c, int d);
    void Stop();
    void ReleaseObj(cObj *pObj);
    void StopBlk(s16 blk, int keep); /* keep 1: not what plays already */

    cSe *m_pPrev;          /* 0x00 */
    cSe *m_pNext;          /* 0x04 */
    s16 m_Blk;             /* 0x08 */
    s16 m_No;              /* 0x0A */
    int m_Flag;            /* 0x0C */
    int field_0x10;        /* 0x10 */
    int m_Id;              /* 0x14: eSndId */
    u8 field_0x18[0xC];    /* 0x18 */
    int m_Time;            /* 0x24: frames since it began */
    u8 field_0x28[0x10];   /* 0x28 */
    cObj *m_pObj;          /* 0x38 */
    cParts *m_pParts;      /* 0x3C */
    f32 m_Pos[4];          /* 0x40 */
};

#endif
