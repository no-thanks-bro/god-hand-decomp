/* A machine with two arms (cOm59): it turns to the player and strikes with the nearer arm, or sweeps around with one of them. */
#ifndef COM5C_H
#define COM5C_H

#include "types.h"
#include "cOmBase.h"
#include "cSnd.h"
#include "vec.h"

class cOm59;

class cOm5c : public cOmBase {
public:
    enum {
        ARM_NUM = 2,
        LEVEL_NUM = 6
    };

    /* m_Flag. GUESS: the names */
    enum {
        FLAG_CAN_SWEEP = 0x20000000,
        FLAG_SWEEP = 0x40000000 /* it turns around with one arm */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_DIE = 1
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        R1_ATTACK = 0
    };

    /* values of m_Rno2 in R1_attack */
    enum {
        ATTACK_WAIT = 0,       /* the player is too far away */
        ATTACK_AIM = 1,
        ATTACK_TURN = 2,       /* it turns to the player and strikes */
        ATTACK_SWEEP_INIT = 3,
        ATTACK_SWEEP = 4
    };

    cOm5c();
    virtual ~cOm5c();
    virtual int Initialize();
    virtual void Move();
    /* GUESS: the names of the functions that are not virtual, without setArm */
    void R0_wait();
    void R0_die();
    void R1_attack();
    void setArm(u32 no, cOm59 *pArm, cVec pos, cVec rot);
    int isStop();       /* an arm is about to strike, or both are broken */
    f32 getTurnSpeed(); /* how far it turns in one frame */
    int getReach();     /* which of the three distances of the arm fits */

    u32 m_Flag;               /* 0x600 FLAG_... */
    cOm59 *m_pArm[ARM_NUM];   /* 0x604 */
    u8 field_0x60c;           /* 0x60C only set to 0 */
    int m_ArmNo;              /* 0x610 the arm that strikes */
    f32 m_PlDistSq;           /* 0x614 from the machine to the player, without the height */
    f32 m_ArmDistSq[ARM_NUM]; /* 0x618 from the arm to the player */
    eSndId m_TurnSe;          /* 0x620 */
    /* size 0x630 */
};

#endif
