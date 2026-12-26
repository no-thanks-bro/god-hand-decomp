/* Hangs on a joint of the enemy cEm00 (kind OBJ_ID_EM6B), has motions of its own and shoots. */
#ifndef CEM6B_H
#define CEM6B_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

class cDamageTake;
class cEm00;

class cEm6b : public cEmBase {
public:
    enum eFlag { /* in m_Flag, set anew in each frame */
        FLAG_SHOOT = 1, /* the state in which it shoots */
        FLAG_AIM = 2    /* GUESS: the name; the shots of this state are not fired yet */
    };

    cEm6b();
    virtual ~cEm6b();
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
    void R1_move_11();
    void R1_move_12();
    void R1_move_13();
    void R1_move_14();
    void R1_move_15();
    void R1_move_16();
    void R1_move_17();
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
    void shoot(int type, int no); /* a cOmbe to the player. type is not used; no: from which of its two joints */
    /* each begins the state R1_move_.. of its number. step: with which of its motions it begins */
    void setMove_00();
    void setMove_01(u8 type);
    void setMove_02(u8 type);
    void setMove_03(u32 step, u8 type);
    void setMove_04();
    void setMove_05();
    void setMove_06();
    void setMove_07(u32 step);
    void setMove_08(u8 type);
    void setMove_09(u8 type);
    void setMove_10(u32 step);
    void setMove_14(u8 type);
    void setMove_15(u8 step);
    void setMove_11();
    void setMove_12();
    void setMove_13(u8 type);
    void setMove_16(u8 step);
    void setMove_17(u8 step);
    u32 isShoot();
    bool isAim();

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
    f32 m_ScrollAng;            /* 0x15B0: the texture moves faster and slower with its sine */
    /* size 0x15C0 */
};

#endif
