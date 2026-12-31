/* Blows: who can hit whom, and what was hit. */
#ifndef CDAMAGEUNIT_H
#define CDAMAGEUNIT_H

#include "types.h"
#include "cCollisionUnit.h"
#include "vec.h"

class cGameObj;
class cDamageUnit;

/* A blow of one kind hits what takes another kind; who has which kind is not known. */
enum DMG_KIND {
    DMG_KIND_0,
    DMG_KIND_1,
    DMG_KIND_2,
    DMG_KIND_3,
    DMG_KIND_NONE
};

/* m_DamageNo: what a blow does to the one it hits. The others have only their number. GUESS: the names */
enum eDamageNo {
    DAMAGE_NO_BOMB1 = 0x48, /* these three: cEmManage::SetPlBombHit */
    DAMAGE_NO_PL03 = 0x50,  /* the player becomes the other figure, pl03 */
    DAMAGE_NO_DIZZY = 0x51, /* he staggers at once */
    DAMAGE_NO_BOMB2 = 0x52,
    DAMAGE_NO_BOMB3 = 0x55
};

/* GUESS: the name; one collision of a cDamageUnit */
class cDamageColl {
public:
    cDamageColl();

    void init();
    void getHit(cCollisionUnit **pHit, u16 max); /* the nearest first */
    int setBox(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &size, cDamageUnit *pOwner);
    int setSphere(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, f32 radius, cDamageUnit *pOwner);
    int setCylinder(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius, cDamageUnit *pOwner);
    int release();
    void stepFlash();

    cVec m_Pos;              /* 0x00 */
    cVec field_0x10;         /* 0x10 always set together with m_Pos, to the same */
    cDamageColl *m_pPrev;    /* 0x20 */
    cDamageColl *m_pNext;    /* 0x24 */
    cCollisionUnit *m_pUnit; /* 0x28 */
    s16 m_No;                /* 0x2C */
    u8 m_IsUsed;             /* 0x2E */
    s16 m_FlashTime;         /* 0x30 frames until it is switched off, 0: stays */
    /* size 0x40 */
};

enum {
    GIVE_COLL_NUM = 160,
    TAKE_COLL_NUM = 512
};

extern cDamageColl g_DamageGiveColl[GIVE_COLL_NUM];
extern cDamageColl g_DamageTakeColl[TAKE_COLL_NUM];

class cDamageUnit {
public:
    enum eType {
        TYPE_NONE, /* the ones that are handed out when no other is free */
        TYPE_GIVE,
        TYPE_TAKE
    };
    enum eFlag {
        FLAG_THROUGH_WALL = 0 /* number of the bit: walls do not stop the blow */
    };

    cDamageUnit() : m_Flag(0) {
        m_pColl = 0;
    }
    virtual ~cDamageUnit() {}
    virtual cDamageColl *getFreeColl() = 0; /* 0: there is none */

    void init();
    int releaseColl();
    void SetDamageCollActive(int no, bool on);
    void SetDamageCollActive(bool on);
    void SetDamageCollFlashActive(int no, bool on, s16 time);
    void SetDamageCollFlashActive(bool on, s16 time);
    void stepFlash();
    void SetDamageCollRadius(int no, f32 radius);
    void SetDamageCollSize(const cVec &size);
    void SetDamageCollOffset(const cVec &pos);
    cCollisionUnit *getCollUnit(int no);
    eCollisionLayer getLayer();
    void setKind(DMG_KIND kind);
    int AddDamageCollBox(const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &size); /* m_No of it, -1: failed */
    int AddDamageCollSphere(const cMatrix &mtx, const cVec &pos, f32 radius);
    int AddDamageCollCylinder(const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius);
    int isHit(const cGameObj *pObj);
    /* GUESS: the names of these six; the game only shows the code */
    cVec getHitPos() const { return m_HitPos; }
    void setHitVec(const cVec &vec) { m_HitVec = vec; }
    void setType(eType type) { m_Type = type; }
    void setDamageNo(int no) { m_DamageNo = no; }
    eDamageNo getDamageNo() const { return (eDamageNo)m_DamageNo; }
    void setHandOn(int blk, s16 no) {
        m_SeBlk = blk;
        m_SeNo = no;
    }
    void clearHandOn() { /* GUESS: the name */
        m_SeBlk = -1;
        m_SeNo = 0;
    }
    void addColl(cDamageColl *pColl);

    u32 m_Flag;           /* 0x00 eFlag */
    cVec m_HitVec;        /* 0x10 direction of the blow */
    cVec m_HitPos;        /* 0x20 */
    cGameObj *m_pObj;     /* 0x30 it belongs to this one */
    cGameObj *m_pHitObj;  /* 0x34 whom it has hit, or who has hit it */
    cGameObj *m_pSkipObj; /* 0x38 is not hit */
    cDamageColl *m_pColl; /* 0x3C the first one */
    int m_SeBlk;          /* 0x40: the sound of the blow, for cSnd::SeCall; -1: none. A blow hands it and the next two to the one it hits */
    s16 m_SeNo;           /* 0x44 */
    s16 m_DamageNo;       /* 0x46: eDamageNo */
    s8 m_Kind;            /* 0x48 DMG_KIND */
    s8 m_Type;            /* 0x49 eType */
    u8 m_IsUsed;          /* 0x4A */
    int m_Damage;         /* 0x4C taken from the energy */
    /* 0x50: virtual table */
    /* size 0x60 */
};

class cDamageGive : public cDamageUnit {
public:
    cDamageGive();
    virtual ~cDamageGive();
    virtual cDamageColl *getFreeColl() {
        for (u32 i = 0; i < GIVE_COLL_NUM; i++) {
            if (!g_DamageGiveColl[i].m_IsUsed) {
                return &g_DamageGiveColl[i];
            }
        }
        return 0;
    }

    void init();
    void updatePos();
    void checkHit();
    int setup(DMG_KIND kind, cGameObj *pObj);
    void SetDmgGiveHitVec(const cVec &vec);
    void SetDmgGiveHitVecDir(const cVec &rot);
    /* size 0x60 */
};

class cDamageTake : public cDamageUnit {
public:
    cDamageTake();
    virtual ~cDamageTake();
    virtual cDamageColl *getFreeColl() {
        for (u32 i = 0; i < TAKE_COLL_NUM; i++) {
            if (!g_DamageTakeColl[i].m_IsUsed) {
                return &g_DamageTakeColl[i];
            }
        }
        return 0;
    }

    void init();
    void reset(); /* begins a new frame */
    void move();
    int setup(cGameObj *pObj, DMG_KIND kind);

    u32 m_TakeFlag; /* 0x60 read as single bits; 1: hit in this frame, 2 is set with it */
    /* size 0x70 */
};

class cDamageManage {
public:
    enum {
        GIVE_NUM = 160,
        TAKE_NUM = 256
    };

    cDamageManage();

    void reset();
    void init();
    void releaseAll();
    void move();
    cDamageGive *CreateDamageGive(DMG_KIND kind, cGameObj *pObj);
    int ReleaseDamageGive(cDamageGive *pGive);
    void releaseAllGive();
    cDamageGive *getFreeGive();
    cDamageTake *CreateDamageTake(cGameObj *pObj, DMG_KIND kind);
    int ReleaseDamageTake(cDamageTake *pTake);
    void releaseAllTake();
    cDamageTake *getFreeTake();
    void setHitStop(int frame);
    int CkHitStop();
    void releaseOf(const cGameObj *pObj);

    cDamageGive m_Give[GIVE_NUM]; /* 0x0000 */
    cDamageTake m_Take[TAKE_NUM]; /* 0x3C00 */
    cDamageGive m_NoGive;         /* 0xAC00 handed out when no other is free */
    cDamageTake m_NoTake;         /* 0xAC60 */
    int m_HitStop;                /* 0xACD0 frames */
    /* size 0xACE0 */
};

extern cDamageManage g_DmgManage;

#endif
