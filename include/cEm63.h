/* Hangs on a joint of the enemy cEm00 (kind OBJ_ID_EM63), turns to the player and shoots with a weapon of its own. */
#ifndef CEM63_H
#define CEM63_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

class cDamageTake;
class cEm00;
class cOmWeapon;

class cEm63 : public cEmBase {
public:
    enum eFlag { /* in m_Flag, set anew in each frame */
        FLAG_SHOOT = 1, /* one of the states in which it shoots */
        FLAG_TURN = 2   /* it turns to the player, else back to the front */
    };

    cEm63();
    virtual ~cEm63();
    virtual int Initialize();
    virtual void Release();
    virtual void Move();
    void checkDamage();
    void R0_move();
    void R1_move_00();
    void R1_move_01();
    void R1_move_02();
    void R1_move_03();
    void R1_move_04();
    void R1_move_05();
    void R1_move_06();
    void R1_move_07();
    void R1_move_08();
    void R1_move_09();
    void R1_move_10();
    void R0_damage();
    void R0_die();
    void R1_die_00();
    void R1_die_01();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    /* hangs it on the joint parts of pParent; pos and rot are measured from there */
    void setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot);
    void calcParentPos(); /* place, angle and transparency from m_pParent */
    void moveSwing(); /* GUESS: the name; the joint 19 swings behind the movement */
    void shoot(int type, int no); /* a cOmbe to the player. type 1: weaker and not exact; no is not used */
    /* each begins the state R1_move_.. of its number. step: with which of its motions it begins */
    void setMove_02();
    void setMove_04();
    void setMove_05(u32 type);
    void setMove_06(u32 step);
    void setMove_07(u32 step);
    void setMove_08(u32 step);
    void setMove_09(u8 type);
    void setMove_10(u8 type);
    void setMove_03();
    u32 isShoot();
    void setShootWait(f32 time);

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl;       /* 0x674 */
    u8 field_0x678[0x18];       /* 0x678 */
    GP_KAGE_WORK m_KageWork[2]; /* 0x690: GUESS: nothing uses it */
    cVec field_0x1530;          /* 0x1530 */
    cVec field_0x1540;          /* 0x1540 */
    cVec field_0x1550;          /* 0x1550 */
    u32 m_Flag;                 /* 0x1560: eFlag */
    f32 field_0x1564;           /* 0x1564: 0.02f, stored only */
    int field_0x1568;           /* 0x1568: 0, stored only */
    u8 field_0x156c[0x14];      /* 0x156C */
    cEm00 *m_pParent;           /* 0x1580: it hangs on this one */
    int m_ParentParts;          /* 0x1584: the number of the joint */
    cVec m_ParentPos;           /* 0x1590: its place on that joint */
    cVec m_ParentRot;           /* 0x15A0 */
    cOmWeapon *m_pWeapon;       /* 0x15B0 */
    f32 m_ShootWait;            /* 0x15B4: frames until it may shoot again by itself */
    cVec m_SwingPos;            /* 0x15C0: the end of the joint 19, in the room */
    f32 m_SwingSpeed;           /* 0x15D0: of its angle */
    f32 m_TurnAng;              /* 0x15D4: the angle to the front of m_pParent */
    /* size 0x15E0 */
};

#endif
