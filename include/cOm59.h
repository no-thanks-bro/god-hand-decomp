#ifndef COM59_H
#define COM59_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cCollisionScrollBox;
class cDamageGive;
class cDamageTake;

/* An arm of cOm5c: it strikes to one of three distances and stays in the ground for a while. */
class cOm59 : public cOmBase {
public:
    enum {
        PIECE_BEGIN = 6, /* the joints of the pieces: three fingers with three each */
        PIECE_NUM = 9,
        REACH_NUM = 3,   /* the distances to which it strikes */
        LEVEL_NUM = 6
    };

    /* the joints. GUESS: the names */
    enum {
        PARTS_ARM = 4, /* the last of the four long ones */
        PARTS_HAND = 5,
        PARTS_FINGER_TIP = 10 /* of the middle finger */
    };

    /* the files of its motions. REACH_NUM times in a row: strike, stay in the ground, pull back; and what goes with them */
    enum {
        DATA_STAY = 3,
        DATA_STRIKE = 4,
        DATA_KEEP = 5,
        DATA_PULL = 6,
        DATA_MOTION_STEP = 3, /* from one distance to the next */
        DATA_SWEEP_READY = 13,
        DATA_SWEEP = 14,
        DATA_APPEAR = 16,
        DATA_STRIKE_SEQ = 17,
        DATA_PULL_SEQ = 20,
        DATA_KEEP_SEQ = 23,
        DATA_APPEAR_SEQ = 26,
        DATA_STAY_SEQ = 27
    };

    /* the numbers of its effects, for KillEffect */
    enum {
        EFFECT_ARM = 3, /* m_EffId */
        EFFECT_BREAK = 10,
        EFFECT_ARM_2 = 11 /* m_EffId2 */
    };

    /* m_ArmFlag */
    enum {
        ARM_AGAIN = 0x20000000,  /* it strikes for the second time */
        ARM_READY = 0x40000000,  /* GUESS */
        ARM_BROKEN = 0x80000000
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_BREAK = 1,
        R0_DIE = 2
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        R1_STAY = 0,
        R1_STRIKE = 1,
        R1_PULL_BACK = 2,
        R1_SWEEP = 3,
        R1_APPEAR = 4
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    cOm59();
    virtual ~cOm59();
    virtual int Initialize();
    virtual cVec *getLockOnPos();
    virtual void Move();
    /* GUESS: the names of the functions that are not virtual */
    void moveBlink();
    void startBlink();
    void R0_wait();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    virtual void setBreak();
    void setParent(cGameObj *pParent, int partsNo, const cVec &pos, const cVec &rot);
    void moveParent();
    void R1_stay();
    void R1_strike();
    void R1_sweep();
    void R1_pullBack();
    void R1_appear();
    int isKeepDown(int level);    /* by chance: it stays in the ground */
    int isStrikeAgain(int level); /* by chance: it strikes once more */

    /* GUESS: the names of these; cOm5c tells its arms what to do */
    bool isReady() { return m_Rno0 == R0_WAIT && m_Rno1 == R1_STAY && m_Wait == 0; }
    void setStrike(u8 reach) { setRno(this, R0_WAIT, R1_STRIKE, 0, reach); }
    void setSweep() { setRno(this, R0_WAIT, R1_SWEEP, 0, 0); }
    void setPullBack() {
        if (m_Rno0 == R0_WAIT && m_Rno1 != R1_STAY) {
            setRno(this, R0_WAIT, R1_PULL_BACK, 0, m_Rno3);
        }
    }
    void setSweepEnd() {
        if (m_Rno0 == R0_WAIT && m_Rno1 == R1_SWEEP) {
            setRno(this, R0_WAIT, R1_SWEEP, 3, 0);
        }
    }

    s16 m_Timer;                                /* 0x600 */
    cDamageTake *m_pDamageTake;                 /* 0x604 */
    cDamageGive *m_pDamageGive;                 /* 0x608 */
    cCollisionScrollBox *m_pObjColl[REACH_NUM]; /* 0x60C one for each distance */
    int m_TakeCollNo;                           /* 0x618 */
    int m_GiveCollNo;                           /* 0x61C the end of the arm */
    int m_GiveCollBoxNo;                        /* 0x620 the whole arm */
    cVec m_LockOnPos;                           /* 0x630 */
    cScrPiece m_Piece[PIECE_NUM];               /* 0x640 from PIECE_BEGIN on */
    cGameObj *m_pParent;                        /* 0x9A0 */
    int m_ParentPartsNo;                        /* 0x9A4 -1: the object itself */
    cVec m_ParentPos;                           /* 0x9B0 */
    cVec m_ParentRot;                           /* 0x9C0 */
    u32 m_ArmFlag;                              /* 0x9D0 */
    int m_Wait;                                 /* 0x9D4 frames until the next blow */
    int m_KeepTime;                             /* 0x9D8 */
    int m_ReadyTime;                            /* 0x9DC */
    int m_BlinkTime;                            /* 0x9E0 */
    int m_BrokenTime;                           /* 0x9E4 */
    int m_PullTime;                             /* 0x9E8 */
    eEffDataType m_EffType;                     /* 0x9EC eEffDataType_None: none */
    eEffId m_EffId;                             /* 0x9F0 */
    eEffDataType m_EffType2;                    /* 0x9F4 */
    eEffId m_EffId2;                            /* 0x9F8 */
    /* size 0xA00 */
};

#endif
