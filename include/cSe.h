/* A sound that plays or waits. cSnd has 64 of them; those in use are in a list that begins at cSnd::m_pSeTop. */
#ifndef CSE_H
#define CSE_H

#include "libvu0.h"
#include "string.h"
#include "types.h"
#include "cObj.h"

class cParts;
struct SDE_ISS_TBL;

/* GUESS: the names of the class and of all in it */
class cSe {
public:
    /* m_Flag */
    enum {
        FLAG_PLAY = 0x1,   /* the sound driver plays it */
        FLAG_CHANGE = 0x2, /* the driver has to be told of a new volume or pan */
        FLAG_REQUEST = 0x4,
        FLAG_SCENE = 0x8,
        FLAG_WAIT_STOP = 0x10 /* m_Wait stands still while the game waits */
    };
    /* numbers of the bits of m_Flag */
    enum {
        BIT_REQUEST = 2,
        BIT_SCENE = 3   /* ends when a scene is skipped */
    };
    /* m_Kind: what the place of the sound changes */
    enum {
        KIND_NONE,
        KIND_DIST, /* only the volume */
        KIND_POS,  /* volume and direction */
        KIND_DIR   /* the direction; the distance is always m_Dist */
    };
    /* m_Attr: the low bits come from the table of the sounds, the others from the call */
    enum {
        ATTR_AREA = 0x1,          /* sounds different inside of an area of the room */
        ATTR_VOL_0 = 0x2,         /* its volume follows m_Vol[0] of cSnd */
        ATTR_VOL_1 = 0x4,
        ATTR_FADE_BGM = 0x10,     /* tells cSnd how much its volume has fallen */
        ATTR_VOL_4 = 0x20,
        ATTR_STOP_ALL = 0x40,     /* the other sounds stop */
        ATTR_REQUEST = 0x80,
        ATTR_HIDE_SILENT = 0x100, /* not begun when something stands in between */
        ATTR_HIDE_LOW = 0x200,    /* the same, but only lower */
        ATTR_SLOW = 0x10000,      /* its object moves slowly */
        ATTR_DIR = 0x20000,       /* KIND_DIR */
        ATTR_VOL_2 = 0x80000
    };
    /* m_SlowAttr: what changes with ATTR_SLOW */
    enum {
        SLOW_ON = 0x1,
        SLOW_LOUD = 0x2,
        SLOW_SILENT = 0x4
    };
    enum {
        VOL_MAX = 0x80,
        VOL_STEP = 6, /* what may change in one frame */
        PAN_STEP = 3,
        DIR_STEP = 12
    };

    cSe();
    int IsUse();
    void Init();
    void Move();
    int Call(s16 blk, s16 no, cObj &obj, cParts *parts, u32 a, int b);
    int Call(s16 blk, s16 no, f32 *pos, u32 a, int b);
    int Call(s16 blk, s16 no, s16 a, s16 b, u32 c, int d);
    int Start(s16 blk, s16 no, u32 attr, int wait); /* returns m_Id, 0: no sound */
    void Link();
    void Unlink();
    void Stop();
    void ReleaseObj(cObj *pObj);
    void StopBlk(s16 blk, int keep); /* keep 1: not what plays already */
    int Play(SDE_ISS_TBL *pTbl);     /* 0: it did not begin */
    int SetParam(SDE_ISS_TBL *pTbl); /* 0: it has ended */
    void GetDistDir(f32 *pos, s16 *pDist, s16 *pDir);
    int GetTbl(s16 blk, s16 no, SDE_ISS_TBL *pTbl); /* -1: there is none */
    int GetTblVol(SDE_ISS_TBL *pTbl);
    int GetVol();
    /* GUESS: the names of these two */
    void setPos(const f32 *pos) { memcpy(m_Pos, pos, sizeof(m_Pos)); }
    int IsPlay() { return m_Flag & FLAG_PLAY; }
    void setDist(f32 dist) { m_Dist = (s16)dist; }
    static int isNotPlay(u8 flag) { return !(flag & FLAG_PLAY); }

    cSe *m_pPrev;          /* 0x00 */
    cSe *m_pNext;          /* 0x04 */
    s16 m_Blk;             /* 0x08 */
    s16 m_No;              /* 0x0A */
    int m_Flag;            /* 0x0C */
    int m_Kind;            /* 0x10 */
    int m_Id;              /* 0x14: eSndId */
    union {
        struct {
            u32 m_Attr;     /* 0x18 */
            u32 m_SlowAttr; /* 0x1C */
        };
        struct {
            u64 field_0x18_0 : 2;
            u64 m_Vol1 : 1;     /* ATTR_VOL_1 */
            u64 field_0x18_3 : 16;
            u64 m_Vol2 : 1;     /* ATTR_VOL_2 */
            u64 field_0x18_20 : 12;
            u64 field_0x1c_0 : 1;
            u64 m_Loud : 1;     /* SLOW_LOUD */
            u64 m_Silent : 1;   /* SLOW_SILENT */
        } m_AttrBit;
    };
    int m_Wait;            /* 0x20: frames before it begins */
    int m_Time;            /* 0x24: frames since it began */
    s16 m_ReqVol;          /* 0x28: for KIND_NONE; below 0: that of the table */
    s16 m_ReqPan;          /* 0x2A */
    s16 m_SteVol;          /* 0x2C: what the driver has now */
    s16 m_SrdVol;          /* 0x2E */
    s16 m_StePan;          /* 0x30 */
    s16 m_SrdDir;          /* 0x32 */
    s16 m_Dist;            /* 0x34 */
    s16 field_0x36;        /* 0x36 */
    cObj *m_pObj;          /* 0x38 */
    cParts *m_pParts;      /* 0x3C */
    sceVu0FVECTOR m_Pos;   /* 0x40 */
};

#endif
