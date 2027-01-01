/* All enemies of the room. */
#ifndef CEMMANAGE_H
#define CEMMANAGE_H

#include "types.h"
#include "objId.h"
#include "vec.h"

class cEm00;
class cEmBase;
class cGameObj;
class cObj;
class cOmBase;
class pl03;

/* what EntryEm needs to make an enemy; GUESS: the names of the members */
struct SET_EM_DATA {
    /* m_Flag: the other bits belong to the class of the enemy, cEm00::SET_FLAG_... */
    enum {
        FLAG_LATER = 0x80000000 /* GUESS: the name; not made when the room begins, only by cEmSetParam::ReqCreate */
    };
    /* m_KindFlag: other textures, which make another kind of it: OBJ_ID_EM27 for OBJ_ID_EM00 and so on */
    enum {
        KIND_FLAG_OTHER = 1,
        KIND_FLAG_OTHER_2 = 2, /* these two: OBJ_ID_EM72, OBJ_ID_EM73 */
        KIND_FLAG_OTHER_3 = 4
    };
    SET_EM_DATA() { m_No = 0xFF; }

    eObjId m_Id;         /* 0x00 */
    cVec m_Pos;          /* 0x10 */
    f32 m_AngY;          /* 0x20 */
    u32 m_Flag;          /* 0x24 */
    int m_Kind;          /* 0x28 cGameObj::m_EmKind, which of the kinds that share m_Id */
    int m_KindFlag;      /* 0x2C KIND_FLAG_... */
    u8 m_AppPattern;     /* 0x30 what it does at the start */
    u8 m_No;             /* 0x31 cEmBase::m_DeadFlagNo, 0xFF = none */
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
    int m_Group;      /* 0x0C -1 = none */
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
    enum {
        NODE_NUM = 64,
        EM270_NUM = 5,
        OMBB_NUM = 2
    };

    cEmManage();
    void init();
    void roomInit();
    void Main();
    int getFreeNode();         /* -1: all are used */
    int getGroupEmNum(int group);
    cEmBase *EntryEm(SET_EM_DATA *pData, int group, cEmBase *pParent); /* 0: it could not be made */
    int ReleaseEm(cEmBase *pEm);
    cEm00 *GetEm(u8 no); /* 0: there is none */
    void ReleaseEmAll();
    bool ChkActiveEm(cEmBase *pEm);
    /* the enemy or object nearest to the direction ang. type 0 and 2: only one that can be seen; 2: also at another height */
    cObj *GetTargetNear(cVec pos, f32 ang, f32 range, f32 angRange, cObj *pSelf, u32 type);
    cEmBase *SetEmAnger(cVec pos, f32 ang, f32 range, f32 angRange); /* the nearest one that took notice */
    int getKindEmNum(int unused, int kind); /* kind: cGameObj::m_EmKind */
    bool ckNearEm(const cVec &pos, f32 range);
    bool ckNearActiveEm(const cVec &pos, cEmBase *pSelf, f32 range); /* another one than pSelf */
    bool DarkWorldCk();
    /* GUESS: the names; the enemies within 5 m go away from the place */
    bool CkDangerPos();
    void SetDangerPos(const cVec &pos, int time);
    void SetSlotWait(int time);
    /* dropType 0: out of a thing, 1: of an enemy, 2: the same, and something comes for certain. GUESS: the name */
    cGameObj *CreateItem(const cVec &pos, eObjId itemId, u32 dropType);
    eObjId getSkillItemObjId(); /* GUESS: the name; the scroll of a skill that can be found in this stage */
    void setOutOfViewMark(const cVec &pos); /* something 1.8 to 5 m from the player that he does not look at: sets m_BackTime, m_SideTime or m_SideTime2 */
    /* GUESS: the name; like GetTargetNear, but only what is about as high as pos. type 2: also higher or lower ones, by the angle;
       3 and 4: any one in range, 4 only with x below 0; else the one that is most in front. isAlive 1: no dead ones */
    cObj *searchNearTarget(cVec pos, f32 ang, f32 range, f32 angRange, cObj *pSelf, int type, int isAlive);
    int getNearRank(cEmBase *pSelf); /* GUESS: the name; how many of the others are nearer to the player */
    /* an enemy in place of an item: the first loaded kind that can come out of one */
    eObjId getItemObjId(eObjId id);
    int getItemEmId(SET_EM_DATA *pData); /* 0xFFFF none is loaded */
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
    /* GUESS: the names of these */
    void moveDarkWorld(); /* GUESS: the name; it changes m_DarkWorld */
    void SetEmWait(int time);
    bool startInterval(); /* false: the last one was less than 15 frames ago */
    void moveEnd(); /* the end of Main; empty */
    int getSerialNo();
    void setTimer53a();
    /* GUESS: the names of both. Two enemies get places in front of the player (cGameObj::m_StateVec) and the states to go there; 0: not now */
    int startPair();                /* m_pPairEm and m_pPairEm2 */
    int startPair270(cEm00 *pEm);   /* pEm and another one of the kinds 0x270 to 0x274 */
    /* all of the kinds 0x270 to 0x274 at once. type 0: the place by the kind, 1: by the order in m_pEm270 */
    int startGroup270(int type);
    int startRow270(); /* the same in a row, one behind the other */
    void setPairReady(u8 flag); /* 1 and 2: both of the pair */
    void clearPairReady();
    void setPairReady2(u8 flag);
    void setPairFlag();
    void entryEm270(cEm00 *pEm); /* the kinds 0x270 to 0x274 */
    void SetWaitTime(f32 time);
    bool CkWaitTime();
    bool useCount(); /* false: nothing is left */
    void decCount();
    bool drawLot(u32 num); /* one time in about num true, at the latest the num-th time */
    bool CkEma2AttackWait();
    bool CkFarAttackWait();
    void callSe(); /* a sound, not more often than every 150 frames */
    void moveBegin(); /* the beginning of Main; empty */

    EM_NODE m_Node[NODE_NUM];/* 0x000 */
    EM_LIST m_List;         /* 0x500 */
    int m_EmNum;            /* 0x508 */
    int m_GroupNum;         /* 0x50C */
    int m_EmWait;           /* 0x510 */
    int m_SlotWait;         /* 0x514 */
    u8 m_DarkWorld;         /* 0x518 */
    cVec m_DangerPos;       /* 0x520 */
    int m_DangerTime;       /* 0x530 */
    int m_NoItemNum;        /* 0x534 how often no item came out, one after the other */
    s8 m_BigHitEffWait;     /* 0x538 */
    s8 m_IntervalWait;      /* 0x539 */
    s8 field_0x53a;         /* 0x53A */
    s8 m_PlBombHit;         /* 0x53B */
    s8 m_PlCatched;         /* 0x53C */
    s8 m_PlSorry;           /* 0x53D */
    s8 m_Count;             /* 0x53E */
    s8 m_LotCount;          /* 0x53F */
    s8 m_Ema2AttackWait;    /* 0x540 GUESS: the name; an enemy goes to the woman (cEma2) or hits her: the others leave her alone */
    s8 m_FarAttackWait;     /* 0x541 GUESS: the name; until the next enemy attacks from far away */
    s16 m_SeWait;           /* 0x542 */
    f32 m_WaitTime;         /* 0x544 */
    f32 m_SpeedRate;        /* 0x548 */
    u8 field_0x54c[0x4];    /* 0x54C */
    int m_BackTime;         /* 0x550 2 frames: something is behind the player */
    int m_SideTime;         /* 0x554 the same, at one side */
    int m_SideTime2;        /* 0x558 at the other side */
    int m_SerialNo;         /* 0x55C */
    cEm00 *m_pPairEm;       /* 0x560 this and the others up to 0x594 are set to 0 when the enemy is taken away */
    cEm00 *m_pPairEm2;      /* 0x564 ? */
    cEm00 *m_pEm08;         /* 0x568 the enemy of the kind OBJ_ID_EM08, and so on */
    cEm00 *m_pEm0b;         /* 0x56C */
    cEm00 *m_pEm1c;         /* 0x570 */
    cEm00 *m_pEm270[EM270_NUM]; /* 0x574 the kinds 0x270 to 0x274, 0x274 first */
    cEm00 *m_pEm78;         /* 0x588 */
    cEm00 *m_pEm75;         /* 0x58C */
    cEm00 *m_pEm1f;         /* 0x590 */
    cEm00 *m_pEm64;         /* 0x594 */
    pl03 *m_pPl03;          /* 0x598 the other figure of the player */
    f32 m_PairAng;          /* 0x59C the direction in which the pair turns next */
    u8 m_PairStart;         /* 0x5A0 ? */
    u8 m_PairStart2;        /* 0x5A1 ? */
    u8 m_PairFlagOn;        /* 0x5A2 */
    u8 m_PairReady;         /* 0x5A3 */
    u8 m_PairReady2;        /* 0x5A4 */
    u8 m_PairFlag;          /* 0x5A5 */
    int m_LastItem;         /* 0x5A8 eObjId of the last item that came by chance */
    cOmBase *m_pOmbb[OMBB_NUM]; /* 0x5AC */
    u8 m_LevelStage;        /* 0x5B4 in the arena: the stage whose strength the enemies and their hits have */
    u8 m_IsNoAttack;        /* 0x5B5 no enemy attacks, before and after a battle */
    /* size 0x5C0 */
};

extern cEmManage g_EmManage;
inline cEmManage &EmManage() { return g_EmManage; } /* GUESS: the name */

#endif
