/* Blows: who can hit whom, and what was hit. */
#ifndef CDAMAGEUNIT_H
#define CDAMAGEUNIT_H

#include "types.h"
#include "cCollisionUnit.h"
#include "vec.h"

class cGameObj;
class cDamageUnit;

/* Whose side a blow or its taker is on: a blow hits the takers of the other kinds, never its own (cCollisionManager). */
enum DMG_KIND {
    DMG_KIND_PLAYER, /* also things that he throws and what falls on enemies */
    DMG_KIND_ENEMY, /* also objects that enemies cannot break */
    DMG_KIND_OBJECT,
    DMG_KIND_ALL, /* explosions: they hit everybody; nobody takes it */
    DMG_KIND_NONE
};

/* m_DamageNo: what a blow does to the one it hits. GUESS: the names; no blow has one of the numbers that are missing.
   An enemy is weak while it staggers or is hit at the right moment (cEm00::SEQ_WEAK) */
enum eDamageNo {
    DAMAGE_NO_BLOW_BACK = 1, /* the enemy flies back; cEm00::R1_damageBlowBack */
    DAMAGE_NO_HEAVY = 2, /* cEm00::R1_damageHeavy */
    DAMAGE_NO_HEAVY_BREAK1 = 3, /* these two: as HEAVY, and they break a guard; PL_SKILL_GRANNY_SMACKER */
    DAMAGE_NO_HEAVY_BREAK2 = 4, /* PL_SKILL_YES_MAN_KABLAAM */
    DAMAGE_NO_HEAVY_NO_DODGE = 5, /* these two: as HEAVY and BLOW_BACK, but cEm00::ckDodge does not know them */
    DAMAGE_NO_BLOW_BACK_NO_DODGE = 6,
    DAMAGE_NO_LIGHT = 7, /* a quick blow */
    DAMAGE_NO_LAUNCH = 8, /* the enemy flies up */
    DAMAGE_NO_LAUNCH_HIGH = 9, /* higher */
    DAMAGE_NO_LAUNCH_BIG = 10, /* these two: with the effect of a strong blow, cEm00::R3_LAUNCH_BIG */
    DAMAGE_NO_LAUNCH_BIG_AIR = 11, /* pl00::R1_airAttack */
    DAMAGE_NO_BLOW_BACK_STRONG1 = 12, /* as BLOW_BACK; an enemy that is weak flies far back. 15 too */
    DAMAGE_NO_BLOW_FAR = 13, /* the enemy flies far back */
    DAMAGE_NO_BLOW_BACK_LIGHT = 14, /* as BLOW_BACK, but it gives little heat */
    DAMAGE_NO_BLOW_BACK_STRONG2 = 15,
    DAMAGE_NO_SIDE_HEAVY2 = 17, /* these two: as SIDE2 and SIDE1, but an enemy that stays on its feet takes it as HEAVY */
    DAMAGE_NO_SIDE_HEAVY1 = 18,
    DAMAGE_NO_SLAM = 19, /* pl00::R1_downBlow: down to the ground */
    DAMAGE_NO_SLAM_NEXT = 20, /* the next one of it */
    DAMAGE_NO_SIDE1 = 21, /* from the side; an enemy that is weak now goes down */
    DAMAGE_NO_SIDE2 = 22, /* from the other side */
    DAMAGE_NO_SIDE_STRONG1 = 23, /* also a normal enemy goes down, until level 4 */
    DAMAGE_NO_SIDE_STRONG2 = 24,
    DAMAGE_NO_BLOW_BACK_WEAK = 25, /* as BLOW_BACK for an enemy that is weak, else as HEAVY */
    DAMAGE_NO_RUN = 26, /* pl00::R1_runAttack */
    DAMAGE_NO_RUN_SIDE = 27,
    DAMAGE_NO_LAUNCH_GOD = 28, /* these three as the numbers 9, 13 and 1; they give no heat */
    DAMAGE_NO_BLOW_FAR_GOD = 29,
    DAMAGE_NO_BLOW_AWAY = 30, /* these until 38: only the states pl00::R1_godHand.. use them. cEm00::R1_damageBlowAway */
    DAMAGE_NO_FLOAT = 31, /* cEm00::R1_damageFloat */
    DAMAGE_NO_FLOAT_SHORT = 32, /* cEm00::R3_FLOAT_SHORT; no blow has it */
    DAMAGE_NO_FLAT = 33, /* cEm00::R1_damageFlat */
    DAMAGE_NO_ESCAPED = 34, /* cEm00::R1_damageEscaped */
    DAMAGE_NO_KEEP_UP = 35, /* it is hit again and again in the air */
    DAMAGE_NO_KEEP_UP_NO_KILL = 36, /* one point of energy is left */
    DAMAGE_NO_HEAD = 37, /* cEm00::R1_damageHead: kills an enemy that is not strong */
    DAMAGE_NO_FLOAT_NEXT = 38, /* cEm00::R1_damageFloat, 1 */
    DAMAGE_NO_BLOW_BACK_GOD = 39,
    DAMAGE_NO_STUN = 40, /* the enemy staggers then */
    DAMAGE_NO_PUSH_OFF = 42, /* the player gets up or changes his state: nobody may be near */
    DAMAGE_NO_LYING = 43, /* pl00::R1_downAttack: only an enemy that lies */
    DAMAGE_NO_MASH = 44, /* pl00::R1_mashBlow; one point of energy is left */
    DAMAGE_NO_GUARD_BREAK = 45, /* as LIGHT, and it breaks a guard */
    DAMAGE_NO_OBJ_WEAK = 46, /* these two: blows of objects and cEm00::setAreaBlow; 46 does nothing to a dead enemy */
    DAMAGE_NO_OBJ = 47,
    DAMAGE_NO_OBJ_BOMB = 48, /* as BOMB2, only cOmThrow and cOm60 */
    DAMAGE_NO_WEAPON1 = 50, /* pl00::R1_weaponAttack */
    DAMAGE_NO_WEAPON2 = 51, /* the stronger one of it */
    DAMAGE_NO_WEAPON1_SHOCK = 52, /* the same two with OBJ_ID_OM79: another effect and sound, and the enemy staggers sooner */
    DAMAGE_NO_WEAPON2_SHOCK = 53,
    DAMAGE_NO_THROWN = 54, /* something that the player has thrown */
    DAMAGE_NO_PL_HEAVY = 55, /* from here on: blows that hit the player. pl00::R1_damageHeavy */
    DAMAGE_NO_PL_HEAVY_SHOCK = 56, /* these two with another effect and sound */
    DAMAGE_NO_PL_DOWN_SHOCK = 57,
    DAMAGE_NO_PL_HEAVY_BLADE = 58, /* these two: the sound of the weapons OBJ_ID_OM63 and OBJ_ID_OMB7 */
    DAMAGE_NO_PL_DOWN_BLADE = 59,
    DAMAGE_NO_PL_HEAVY_STUN = 60, /* brings him nearer to staggering */
    DAMAGE_NO_PL_LIGHT = 61, /* pl00::R1_damageLight */
    DAMAGE_NO_PL_DOWN = 62, /* pl00::R1_damageDown; the next ones with other motions */
    DAMAGE_NO_PL_DOWN_RANDOM = 63,
    DAMAGE_NO_PL_HEAVY_STUN2 = 64, /* as PL_HEAVY_STUN */
    DAMAGE_NO_PL_DOWN1 = 65,
    DAMAGE_NO_PL_DOWN2 = 66,
    DAMAGE_NO_PL_DOWN3 = 67,
    DAMAGE_NO_PL_DOWN4 = 68,
    DAMAGE_NO_PL_DOWN5 = 69,
    DAMAGE_NO_PL_DOWN6 = 70,
    DAMAGE_NO_BOMB1 = 72, /* these three: cEmManage::SetPlBombHit */
    DAMAGE_NO_PL_DROP = 73, /* pl00::R1_damageDrop */
    DAMAGE_NO_PL_SCREEN1 = 74, /* these four: an effect covers the picture */
    DAMAGE_NO_PL_SCREEN2 = 75,
    DAMAGE_NO_PL_SCREEN3 = 76,
    DAMAGE_NO_PL_SCREEN4 = 77,
    DAMAGE_NO_PL_TURN = 78, /* pl00::R1_damageTurn */
    DAMAGE_NO_PL03 = 80, /* the player becomes the other figure, pl03 */
    DAMAGE_NO_DIZZY = 81, /* he staggers at once */
    DAMAGE_NO_BOMB2 = 82,
    DAMAGE_NO_FALLING = 83, /* an object falls on him; an enemy: as SLAM */
    DAMAGE_NO_KILL = 84, /* takes 100 from the player, an enemy dies */
    DAMAGE_NO_BOMB3 = 85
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
    /* GUESS: the names of these six */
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
    int m_SeBlk;          /* 0x40 the sound of the blow, for cSnd::SeCall; -1: none. A blow hands it and the next two to the one it hits */
    s16 m_SeNo;           /* 0x44 */
    s16 m_DamageNo;       /* 0x46 eDamageNo */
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
    enum eTakeFlag {
        TAKE_HIT = 0 /* number of the bit: hit in this frame */
    };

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

    u32 m_TakeFlag; /* 0x60 eTakeFlag; number 1 is set with TAKE_HIT, nobody sets the others */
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
