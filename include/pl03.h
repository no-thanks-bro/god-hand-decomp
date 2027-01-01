/* Another figure of the player, into which he changes for a time (pl00::changePl03). While it is hidden it follows him, else he
   follows it. */
#ifndef PL03_H
#define PL03_H

#include "types.h"
#include "cPlBase.h"
#include "cDamageUnit.h"

class pl03 : public cPlBase {
public:
    enum { /* m_Rno0 */
        R0_MOVE = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2,
        R0_DAMAGE2 = 3 /* the same as R0_DAMAGE */
    };
    enum { /* m_Rno1 of R0_MOVE */
        R1_WAIT = 0,
        R1_WALK = 1,
        R1_BACK = 2,
        R1_TURN = 3,
        R1_ESCAPE = 4, /* m_Rno3: eEscape */
        R1_ATTACK = 5, /* m_Rno3: 0 square, 1 triangle, 2 cross */
        R1_HIDDEN = 6,
        R1_APPEAR = 7
    };
    enum { /* m_Rno3 of R1_ATTACK, by the button. GUESS: the names */
        ATTACK_SQUARE = 0,
        ATTACK_TRIANGLE = 1,
        ATTACK_CROSS = 2
    };
    enum eEscape {
        ESCAPE_FRONT = 0,
        ESCAPE_BACK = 1,
        ESCAPE_LEFT = 2,
        ESCAPE_RIGHT = 3
    };
    enum { /* the numbers of the bits in m_Pl03Flag */
        PL03_ACTIVE = 0 /* he is this figure now */
    };
    enum { ACTIVE_TIME = 300 }; /* frames */

    virtual ~pl03();
    virtual int Initialize();
    virtual bool isClip() const;
    virtual void Move();
    void checkDamage(); /* also changes back when the time is over */
    void R0_move();
    void R1_wait();
    void R1_walk();
    void R1_back();
    void R1_turn();
    void R1_escape();
    void R1_attack();
    void R1_hidden();
    void R1_appear();
    void R0_damage();
    void R1_damage();
    void R0_die();
    void R1_die();
    int checkCommand();
    void change(int on); /* 1: he becomes this figure, 0: he is the usual one again */

    cDamageTake *m_pDmgTake; /* 0x05B0 */
    int m_DmgColl;           /* 0x05B4 AddDamageCollSphere */
    f32 m_Gravity;           /* 0x05B8 */
    f32 m_SpeedY;            /* 0x05BC */
    GP_KAGE_WORK m_Kage[GP_KAGE_WORK::FRAME_NUM]; /* 0x05C0 */
    cVec field_0x1460[2];    /* 0x1460 */
    u8 field_0x1480[0x10];   /* 0x1480 */
    int m_DieTimer;          /* 0x1490 frames until the end of the game */
    u8 field_0x1494[0x1C];   /* 0x1494 */
    int m_Pl03Flag;          /* 0x14B0 */
    int m_ActiveTimer;       /* 0x14B4 */
    /* size 0x14C0 */
};

#endif
