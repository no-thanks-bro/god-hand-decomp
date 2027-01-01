/* A bird that sits on a joint of another object, flies up and comes back to it (kind OBJ_ID_EM32). */
#ifndef CEM32_H
#define CEM32_H

#include "types.h"
#include "cEmBase.h"
#include "cObjBase.h"
#include "vec.h"

class cDamageTake;

class cEm32 : public cEmBase {
public:
    enum { /* m_Rno0 */
        R0_MOVE = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2
    };
    enum { /* m_Rno1 in R0_move */
        MOVE_WAIT = 0,
        MOVE_TAKE_OFF = 1,
        MOVE_FLY_AWAY = 2,
        MOVE_SIT = 3,
        MOVE_LAND = 4,
        MOVE_FLY_ROUND = 5
    };
    enum { /* m_Rno1 in R0_die */
        DIE_MOTION = 0,
        DIE_FADE = 1
    };
    enum eFlag { /* in m_Flag */
        FLAG_START = 4 /* StartAction was called: it takes off */
    };
    enum { /* what a motion marks in m_SeqFlag. GUESS: the name */
        SEQ_HAND = 0x8000 /* m_pHand0 is drawn, else m_pHand1 */
    };
    enum {
        SEAT_PARTS = 6 /* the joint of the other object it sits on */
    };

    cEm32();
    virtual ~cEm32();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    void checkDamage();
    void R0_move();
    void R1_move_wait();
    void R1_move_takeOff();
    void R1_move_flyAway();
    void R1_move_sit();
    void R1_move_flyRound(); /* and comes back */
    void R1_move_land();
    void R0_damage();
    void R0_die();
    void R1_die_motion();
    void R1_die_fade();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    void sitDown();
    void calcParentPos(); /* place, angle and transparency from m_pParent */
    void flyUp();
    virtual void StartAction();

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl[4];    /* 0x674 only the first is used. GUESS: four, as in cEma2 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x690 GUESS: nothing uses it */
    cVec field_0x1530;          /* 0x1530 ? */
    cVec field_0x1540;          /* 0x1540 ? */
    cVec field_0x1550;          /* 0x1550 ? */
    u32 m_Flag;                 /* 0x1560 eFlag */
    f32 m_Gravity;              /* 0x1564 as in cEm30; nothing reads it */
    f32 m_FallSpeed;            /* 0x1568 */
    MESH *m_pHand0;             /* 0x156C the mesh RH_00; one of the two is shown */
    MESH *m_pHand1;             /* 0x1570 the mesh RH_01 */
    u8 field_0x1574[0xC];       /* 0x1574 */
    cGameObj *m_pParent;        /* 0x1580 it sits on this one */
    int m_ParentParts;          /* 0x1584 the number of the joint */
    cVec m_ParentPos;           /* 0x1590 its place on that joint */
    cVec m_ParentRot;           /* 0x15A0 */
    /* size 0x15B0 */
};

#endif
