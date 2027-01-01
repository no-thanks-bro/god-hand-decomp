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
    /* its joints, the numbers for getParts: a head. GUESS: the names */
    enum {
        PARTS_ROOT = 0,
        PARTS_NECK = 1,
        PARTS_EYE_L = 4, /* it shoots from the eyes */
        PARTS_EYE_R = 5,
        PARTS_THROAT = 10 /* the enemies of createEm20 come from here */
    };

    enum eFlag { /* in m_Flag, set anew in each frame */
        FLAG_SHOOT = 1, /* the state in which it shoots */
        FLAG_AIM = 2    /* GUESS: the name; the shots of this state are not fired yet */
    };

    /* what a motion marks in m_SeqFlag. GUESS: the name */
    enum {
        SEQ_BLOW = 0x1 /* it shoots now */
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
        MOVE_TAUNT,
        MOVE_BLOW,
        MOVE_MOVE_TO_PLAYER,
        MOVE_PARENT_SHOOT,
        MOVE_SHOOT,
        MOVE_CATCH,
        MOVE_CHANGE_SIDE,
        MOVE_BLOW2,
        MOVE_TURN_BLOW,
        MOVE_CALL_EM20,
        MOVE_DAMAGE_LIGHT,
        MOVE_DAMAGE_HEAVY,
        MOVE_DAMAGE_PARENT,
        MOVE_DAMAGE_DIR,
        MOVE_CATCHED28,
        MOVE_DIZZY,
        MOVE_CATCHED39
    };
    /* type of setMoveBlow, setMoveToPlayer, setMoveBlow2 and setMoveTurnBlow: the sequence */
    enum {
        BLOW_NORMAL,
        BLOW_LEVEL_MAX /* on the highest level of the game */
    };
    /* m_Rno1 in R0_die. GUESS: the names, as in cEm32 */
    enum {
        DIE_MOTION,
        DIE_FADE
    };

    cEm6b();
    virtual ~cEm6b();
    virtual int Initialize();
    virtual void Release();
    virtual void Move();
    void checkDamage();
    void R0_move();
    void R1_move_stand();
    void R1_move_taunt();
    void R1_move_blow();
    void R1_move_moveToPlayer();
    void R1_move_parentShoot();
    void R1_move_shoot();
    void R1_move_catch();
    void R1_move_changeSide();
    void R1_move_blow2();
    void R1_move_turnBlow();
    void R1_move_callEm20();
    void R1_move_damageLight();
    void R1_move_damageHeavy();
    void R1_move_damageParent();
    void R1_move_damageDir();
    void R1_move_catched28();
    void R1_move_dizzy();
    void R1_move_catched39();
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
    void shoot(int type, int no); /* a cOmbe to the player. type is not used; no: from which of its eyes */
    /* each begins the state R1_move_... of its name. step: with which of its motions it begins */
    void setMoveStand();
    void setMoveTaunt(u8 type);
    void setMoveBlow(u8 type);
    void setMoveToPlayer(u32 step, u8 type);
    void setMoveParentShoot();
    void setMoveShoot();
    void setMoveCatch();
    void setMoveChangeSide(u32 step);
    void setMoveBlow2(u8 type);
    void setMoveTurnBlow(u8 type);
    void setMoveCallEm20(u32 step);
    void setMoveDamageDir(u8 type);
    void setMoveCatched28(u8 step);
    void setMoveDamageLight();
    void setMoveDamageHeavy();
    void setMoveDamageParent(u8 type);
    void setMoveDizzy(u8 step);
    void setMoveCatched39(u8 step);
    u32 isShoot();
    bool isAim();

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
    f32 m_ScrollAng;            /* 0x15B0 the texture moves faster and slower with its sine */
    /* size 0x15C0 */
};

#endif
