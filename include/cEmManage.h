/* All enemies of the room. */
#ifndef CEMMANAGE_H
#define CEMMANAGE_H

#include "types.h"
#include "objId.h"
#include "vec.h"

class cEm00;
class cEmBase;
class cObj;
class cOmBase;
class cOme9;

/* what EntryEm needs to make an enemy; GUESS: the names of the members */
struct SET_EM_DATA {
    SET_EM_DATA() { m_No = 0xFF; }

    eObjId m_Id;         /* 0x00 */
    u8 field_0x04[0xC];  /* 0x04 */
    cVec m_Pos;          /* 0x10 */
    f32 m_AngY;          /* 0x20 */
    u32 m_Flag;          /* 0x24 */
    int field_0x28;      /* 0x28 */
    int field_0x2c;      /* 0x2C */
    u8 field_0x30;       /* 0x30 */
    u8 m_No;             /* 0x31: cEmBase::m_DeadFlagNo, 0xFF = none */
    u8 field_0x32[0xE];  /* 0x32 */
    /* size 0x40 */
};

/* GUESS: the name; one enemy in the list of cEmManage */
struct EM_NODE {
    EM_NODE();
    void init();
    void set(cEmBase *pEm, int group);

    EM_NODE *m_pPrev; /* 0x00 */
    EM_NODE *m_pNext; /* 0x04 */
    cEmBase *m_pEm;   /* 0x08 */
    int m_Group;      /* 0x0C: -1 = none */
    u8 m_Used;        /* 0x10 */
};

/* GUESS: the name */
struct EM_LIST {
    EM_LIST() {
        m_pTop = 0;
        m_pLast = 0;
    }
    void add(EM_NODE *pNode) {
        if (pNode) {
            if (m_pLast == 0) {
                m_pTop = pNode;
                pNode->m_pPrev = 0;
                m_pTop->m_pNext = 0;
                m_pLast = pNode;
            } else {
                m_pLast->m_pNext = pNode;
                pNode->m_pPrev = m_pLast;
                m_pLast = pNode;
                pNode->m_pNext = 0;
            }
        }
    }
    void remove(EM_NODE *pNode) {
        if (pNode) {
            EM_NODE *pPrev = pNode->m_pPrev;
            EM_NODE *pNext = pNode->m_pNext;
            if (pPrev == 0) {
                m_pTop = pNext;
            } else {
                pPrev->m_pNext = pNext;
            }
            if (pNext == 0) {
                m_pLast = pPrev;
            } else {
                pNext->m_pPrev = pPrev;
            }
        }
    }

    EM_NODE *m_pTop;  /* 0x0 */
    EM_NODE *m_pLast; /* 0x4 */
};

class cEmManage {
public:
    enum { NODE_NUM = 64 };

    cEmManage();
    void init();
    void roomInit();
    void Main();
    int getFreeNode();         /* -1: all are used */
    int getGroupEmNum(int group);
    cEmBase *EntryEm(SET_EM_DATA *pData, int group, cEmBase *pParent); /* 0: it could not be made */
    int ReleaseEm(cEmBase *em);
    cEm00 *GetEm(u8 no); /* 0: there is none */
    void ReleaseEmAll();
    bool ChkActiveEm(cEmBase *em);
    cObj *GetTargetNear(cVec, f32, f32, f32, cObj *, u32);
    cEmBase *SetEmAnger(cVec pos, f32 ang, f32 range, f32 angRange); /* the nearest one that took notice */
    int getKindEmNum(int a, int kind); /* a is not used; kind: cGameObj::field_0x564 */
    bool ckNearEm(const cVec &pos, f32 range);
    bool ckNearActiveEm(const cVec &pos, cEmBase *pSelf, f32 range); /* another one than pSelf */
    bool DarkWorldCk();
    /* GUESS: the names; the enemies within 5 m go away from the place */
    bool CkDangerPos();
    void SetDangerPos(const cVec &pos, int time);
    void SetSlotWait(int time);
    cOme9 *CreateItem(const cVec &pos, eObjId id, u32 a);
    /* an enemy in place of an item: the first loaded kind that can come out of one */
    eObjId getItemObjId(eObjId id);
    int getItemEmId(SET_EM_DATA *pData); /* 0xFFFF: none is loaded */
    cEmBase *EntryItemEm(const cVec &pos); /* 0: it could not be made */
    void SetEma2Damage(const cVec &pos);
    cEmBase *SearchEma2(const cVec &pos, f32 range);
    void SetBigHitEff();
    void SetBigHitEffWait(int time);
    bool CkBigHitEffWait();
    void SetSpeedRate(f32 rate);
    f32 GetSpeedRate();
    void SetPlBombHit();
    bool CkPlBombHit();
    void SetPlCatched();
    bool CkPlCatched();
    void SetPlSorry();
    bool CkPlSorry();
    EM_NODE *getEmTop();
    void EntryOmbb(cOmBase *pOmbb);
    cOmBase *GetOmbb(u32 no); /* the first two objects of the class cOmbb; 0: there is none */
    void setSuspend(bool suspend);

    EM_NODE m_Node[NODE_NUM]; /* 0x000 */
    EM_LIST m_List;         /* 0x500 */
    int m_EmNum;            /* 0x508 */
    int m_GroupNum;         /* 0x50C */
    int field_0x510;        /* 0x510 */
    int m_SlotWait;         /* 0x514 */
    u8 m_DarkWorld;         /* 0x518 */
    u8 field_0x519[0x7];    /* 0x519 */
    cVec m_DangerPos;       /* 0x520 */
    int m_DangerTime;       /* 0x530 */
    int field_0x534;        /* 0x534 ? */
    s8 m_BigHitEffWait;     /* 0x538 */
    s8 field_0x539;         /* 0x539 */
    s8 field_0x53a;         /* 0x53A */
    s8 m_PlBombHit;         /* 0x53B */
    s8 m_PlCatched;         /* 0x53C */
    s8 m_PlSorry;           /* 0x53D */
    s8 field_0x53e;         /* 0x53E */
    s8 field_0x53f;         /* 0x53F */
    s8 field_0x540;         /* 0x540 */
    s8 field_0x541;         /* 0x541 */
    s16 field_0x542;        /* 0x542 */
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
    cEm00 *field_0x574[5];  /* 0x574: the kinds 0x270 to 0x274, 0x274 first */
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
    cOmBase *field_0x5ac[2];/* 0x5AC */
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
