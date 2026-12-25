/* All enemies of the room. */
#ifndef CEMMANAGE_H
#define CEMMANAGE_H

#include "types.h"
#include "objId.h"
#include "vec.h"

struct SET_EM_DATA;
class cEm00;
class cEmBase;
class cObj;
class cOmbb;
class cOme9;

/* GUESS: the name; one enemy in the list of cEmManage */
struct EM_NODE {
    int field_0x00;   /* 0x00 */
    EM_NODE *m_pNext; /* 0x04 */
    cEmBase *m_pEm;   /* 0x08 */
    int field_0x0c;   /* 0x0C */
    int m_Active;     /* 0x10 cEmManage::ChkActiveEm */
};

class cEmManage {
public:
    void Main();
    int EntryEm(SET_EM_DATA *, int, cEmBase *);
    int ReleaseEm(cEmBase *em);
    cEm00 *GetEm(u8 no); /* 0: there is none */
    void ReleaseEmAll();
    int ChkActiveEm(cEmBase *em);
    cObj *GetTargetNear(cVec, f32, f32, f32, cObj *, u32);
    int SetEmAnger(cVec, f32, f32, f32);
    int DarkWorldCk();
    void SetSlotWait(int time);
    cOme9 *CreateItem(const cVec &pos, eObjId id, u32 a);
    void SetBigHitEffWait(int time);
    void SetSpeedRate(f32 rate);
    f32 GetSpeedRate();
    void SetPlBombHit();
    void SetPlCatched();
    int CkPlCatched();
    void SetPlSorry();

    int field_0x00;         /* 0x000 ? */
    int field_0x04;         /* 0x004 ? */
    int field_0x08;         /* 0x008 */
    int field_0x0c;         /* 0x00C */
    u8 field_0x10;          /* 0x010 */
    u8 field_0x11[0x13];    /* 0x011 */
    u8 field_0x24[1240];    /* 0x024 ?: 62 of 0x14 bytes, u8 first in each */
    u8 field_0x4fc[0x4];    /* 0x4FC */
    EM_NODE *m_pEmTop;      /* 0x500 */
    void *field_0x504;      /* 0x504 ? */
    int field_0x508;        /* 0x508 */
    int field_0x50c;        /* 0x50C */
    int field_0x510;        /* 0x510 */
    int m_SlotWait;         /* 0x514 */
    u8 m_DarkWorld;         /* 0x518 */
    u8 field_0x519[0x7];    /* 0x519 */
    f32 field_0x520[4];     /* 0x520 ? */
    int field_0x530;        /* 0x530 */
    int field_0x534;        /* 0x534 ? */
    s8 m_BigHitEffWait;     /* 0x538 ? */
    s8 field_0x539;         /* 0x539 ? */
    s8 field_0x53a;         /* 0x53A ? */
    s8 m_PlBombHit;         /* 0x53B ? */
    s8 m_PlCatched;         /* 0x53C ? */
    s8 m_PlSorry;           /* 0x53D ? */
    s8 field_0x53e;         /* 0x53E ? */
    s8 field_0x53f;         /* 0x53F ? */
    s8 field_0x540;         /* 0x540 ? */
    s8 field_0x541;         /* 0x541 ? */
    s16 field_0x542;        /* 0x542 ? */
    f32 field_0x544;        /* 0x544 */
    f32 m_SpeedRate;        /* 0x548 */
    u8 field_0x54c[0x4];    /* 0x54C */
    int field_0x550;        /* 0x550 ? */
    int field_0x554;        /* 0x554 ? */
    int field_0x558;        /* 0x558 ? */
    int field_0x55c;        /* 0x55C */
    cEm00 *field_0x560;     /* 0x560 ? */
    cEm00 *field_0x564;     /* 0x564 ? */
    cEm00 *field_0x568;     /* 0x568 ? */
    cEm00 *field_0x56c;     /* 0x56C ? */
    cEm00 *field_0x570;     /* 0x570 ? */
    cEm00 *field_0x574;     /* 0x574 ? */
    cEm00 *field_0x578;     /* 0x578 ? */
    cEm00 *field_0x57c;     /* 0x57C ? */
    cEm00 *field_0x580;     /* 0x580 ? */
    cEm00 *field_0x584;     /* 0x584 ? */
    cEm00 *field_0x588;     /* 0x588 ? */
    cEm00 *field_0x58c;     /* 0x58C ? */
    cEm00 *field_0x590;     /* 0x590 ? */
    cEm00 *field_0x594;     /* 0x594 ? */
    u8 field_0x598[0x8];    /* 0x598 */
    u8 field_0x5a0;         /* 0x5A0 ? */
    u8 field_0x5a1;         /* 0x5A1 ? */
    u8 field_0x5a2;         /* 0x5A2 */
    u8 field_0x5a3;         /* 0x5A3 */
    u8 field_0x5a4;         /* 0x5A4 */
    u8 field_0x5a5;         /* 0x5A5 */
    u8 field_0x5a6[0x2];    /* 0x5A6 */
    int field_0x5a8;        /* 0x5A8 ? */
    cOmbb *field_0x5ac;     /* 0x5AC ? */
    int field_0x5b0;        /* 0x5B0 */
    u8 field_0x5b4;         /* 0x5B4 */
    u8 field_0x5b5;         /* 0x5B5 */
    u8 field_0x5b6[0x647B]; /* 0x5B6 */
    u8 field_0x6a31;        /* 0x6A31 ? */
    u8 field_0x6a32[0x5A];  /* 0x6A32 */
    f32 field_0x6a8c;       /* 0x6A8C */
    u8 field_0x6a90;        /* 0x6A90 */
    u8 field_0x6a91;        /* 0x6A91 */
    u8 field_0x6a92[0xE];   /* 0x6A92 */
    /* size 0x6AA0 or more */
};

extern cEmManage g_EmManage;

#endif
