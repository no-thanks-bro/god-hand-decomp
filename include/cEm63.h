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
    /* its joints, the numbers for getParts: the upper half of a man. GUESS: the names */
    enum {
        PARTS_ROOT = 0,
        PARTS_BELLY = 1,
        PARTS_NECK = 4,
        PARTS_FACE = 6, /* it shoots from here */
        PARTS_SWING = 19 /* hangs from the chest, moveSwing */
    };

    enum eFlag { /* in m_Flag, set anew in each frame */
        FLAG_SHOOT = 1, /* one of the states in which it shoots */
        FLAG_TURN = 2   /* it turns to the player, else back to the front */
    };

    /* what a motion marks in m_SeqFlag. GUESS: the names */
    enum {
        SEQ_BLOW1 = 0x1, /* it shoots; in MOVE_CATCH21: a blow hits */
        SEQ_BLOW2 = 0x2, /* the stronger blow of MOVE_CATCH21 */
        SEQ_BLOW = SEQ_BLOW1 | SEQ_BLOW2
    };

    /* m_Rno0 */
    enum {
        R0_MOVE,
        R0_DAMAGE,
        R0_DIE
    };
    /* m_Rno1 in R0_move. GUESS: the names, after the states of m_pParent (cEm00::R1_...) that begin them */
    enum {
        MOVE_STAND,
        MOVE_SHOOT,
        MOVE_TAUNT,
        MOVE_CATCH21,
        MOVE_DAMAGE,
        MOVE_DAMAGE_BLOW_BACK,
        MOVE_DAMAGE_BLOW_FAR,
        MOVE_DIZZY,
        MOVE_CATCHED37,
        MOVE_DAMAGE_FLOAT,
        MOVE_DAMAGE_DOWN
    };
    /* setMoveDamageBlowBack, setMoveDamageBlowFar and setMoveDamageDown. GUESS: the names */
    enum {
        BLOW_BACK,
        BLOW_BACK_FORWARD /* on its face: the blow came from behind */
    };
    enum {
        BLOW_FAR_START,
        BLOW_FAR_AIR,
        BLOW_FAR_FALL,
        BLOW_FAR_FORWARD_START, /* these three: on its face */
        BLOW_FAR_FORWARD_AIR,
        BLOW_FAR_FORWARD_FALL
    };
    enum {
        DOWN,
        DOWN_DIZZY /* while cEm00::FLAG2_DIZZY is set */
    };
    /* m_Rno1 in R0_die. GUESS: the names, as in cEm32 */
    enum {
        DIE_MOTION,
        DIE_FADE
    };

    cEm63();
    virtual ~cEm63();
    virtual int Initialize();
    virtual void Release();
    virtual void Move();
    void checkDamage();
    void R0_move();
    void R1_move_stand();
    void R1_move_shoot();
    void R1_move_taunt();
    void R1_move_catch21();
    void R1_move_damage();
    void R1_move_damageBlowBack();
    void R1_move_damageBlowFar();
    void R1_move_dizzy();
    void R1_move_catched37();
    void R1_move_damageFloat();
    void R1_move_damageDown();
    void R0_damage();
    void R0_die();
    void R1_die_motion();
    void R1_die_fade();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    /* hangs it on the joint parts of pParent; pos and rot are measured from there */
    void setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot);
    void calcParentPos(); /* place, angle and transparency from m_pParent */
    void moveSwing(); /* GUESS: the name; PARTS_SWING swings behind the movement */
    void shoot(int type, int no); /* a cOmbe to the player. type 1: weaker and not exact; no is not used */
    /* each begins the state R1_move_... of its name. step: with which of its motions it begins */
    void setMoveTaunt();
    void setMoveDamage();
    void setMoveDamageBlowBack(u32 type);
    void setMoveDamageBlowFar(u32 step);
    void setMoveDizzy(u32 step);
    void setMoveCatched37(u32 step);
    void setMoveDamageFloat(u8 type);
    void setMoveDamageDown(u8 type);
    void setMoveCatch21();
    u32 isShoot();
    void setShootWait(f32 time);

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl[4];    /* 0x674 only the first is used. GUESS: four, as in cEma2 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x690 GUESS: nothing uses it */
    cVec field_0x1530;          /* 0x1530 */
    cVec field_0x1540;          /* 0x1540 */
    cVec field_0x1550;          /* 0x1550 */
    u32 m_Flag;                 /* 0x1560 eFlag */
    f32 m_Gravity;              /* 0x1564 as in cEm30; nothing reads it */
    int m_FallSpeed;            /* 0x1568 */
    u8 field_0x156c[0x14];      /* 0x156C */
    cEm00 *m_pParent;           /* 0x1580 it hangs on this one */
    int m_ParentParts;          /* 0x1584 the number of the joint */
    cVec m_ParentPos;           /* 0x1590 its place on that joint */
    cVec m_ParentRot;           /* 0x15A0 */
    cOmWeapon *m_pWeapon;       /* 0x15B0 */
    f32 m_ShootWait;            /* 0x15B4 frames until it may shoot again by itself */
    cVec m_SwingPos;            /* 0x15C0 the end of PARTS_SWING, in the room */
    f32 m_SwingSpeed;           /* 0x15D0 of its angle */
    f32 m_TurnAng;              /* 0x15D4 the angle to the front of m_pParent */
    /* size 0x15E0 */
};

#endif
