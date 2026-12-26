/* The weapons that enemies and the player hold, throw and find on the ground, and what enemies shoot. */
#ifndef COMWEAPON_H
#define COMWEAPON_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageGive;
class cGameObj;

class cOmWeapon : public cOmBase {
public:
    /* the states in m_Rno0. GUESS: all names of states */
    enum {
        R0_MOVE,
        R0_DIE
    };
    /* the states in m_Rno1 */
    enum {
        R1_FALL,       /* falls and lies on the ground until its time is over */
        R1_PARENT,     /* somebody holds it */
        R1_MOTION,     /* only its motion goes on */
        R1_THROW,      /* setThrow: burns and blows up */
        R1_BOOMERANG,  /* flies away and back to m_pTarget */
        R1_THROW_PL,   /* thrown by the player */
        R1_ACT_A,      /* a weapon with motions of its own, one for each action of its owner (cEm00::field_0x6f0) */
        R1_ACT_B,      /* another one (cEm00::field_0x6ec) */
        R1_LOOP,       /* one motion again and again */
        R1_ONCE,       /* one motion once, then R1_PARENT */
        R1_WING,       /* cEm00::field_0x6f4 */
        R1_BREAK,      /* flies apart */
        R1_ORBIT,      /* rises, then goes around m_pCenter */
        R1_SHOT,       /* flies straight on */
        R1_SHOT_ABOVE, /* follows the player above him, then falls */
        R1_FOLLOW,     /* stays at the feet of m_pTarget */
        R1_DROP,       /* falls and breaks */
        R1_HOMING,     /* flies on and turns to the player */
        R1_HOMING_2,
        R1_FLY,        /* flies away and spins */
        R1_JUMP,       /* flies in a bow to the nearest cEma2 */
        R1_VANISH,     /* falls for a moment, then it is gone */
        R1_APPEAR,     /* OBJ_ID_OL2A: comes, waits and goes */
        R1_LEAVE       /* OBJ_ID_OM82: waits until the player is near, then goes away */
    };
    enum {
        PIECE_NUM = 7
    };

    /* a part of the model when the weapon breaks. GUESS: the name */
    struct PIECE {
        cVec m_RotSpeed; /* 0x00 */
        cVec m_Speed;    /* 0x10 */
    };

    cOmWeapon();
    virtual ~cOmWeapon();
    virtual int Initialize();
    virtual void Move();
    /* GUESS: the names of all functions but setParent, setFall, setThrow, setThrowPL, setWing, ckGetEnable, SetDamage and SetBreak */
    void R0_move();
    void R1_fall();
    void R1_parent();
    void R1_motion();
    void R1_throw();
    void R1_boomerang();
    void R1_actA();
    void R1_actB();
    void R1_loop();
    void R1_once();
    void R1_wing();
    void R1_throwPL();
    void R1_break();
    void R1_orbit();
    void R1_shot();
    void R1_shotAbove();
    void R1_follow();
    void R1_drop();
    void R1_homing();
    void R1_homing2();
    void R1_fly();
    void R1_jump();
    void R1_vanish();
    void R1_appear();
    void R1_leave();
    void R0_die();
    void setParent(cGameObj *pParent, u32 parts, const cVec &pos, const cVec &rot); /* on that part of it */
    void setMotion();     /* R1_MOTION */
    void calcParentPos(); /* it goes with the part that it hangs on */
    void setFall();
    void setFly();
    void setDiscard(); /* it falls through the ground and is gone */
    void setThrow(const cVec &speed, cGameObj *pTarget);
    void setBoomerang(const cVec &speed, cGameObj *pTarget);
    void setThrowPL(const cVec &speed);
    void setOrbit(cGameObj *pCenter);
    void setShot(int isAbove);
    void setFollow(cGameObj *pTarget);
    void setDrop();
    void setHoming(const cVec &speed, cGameObj *pTarget);
    void setHoming2(const cVec &speed, cGameObj *pTarget);
    void setJump();
    void setVanish();
    /* R1_ACT_A; the number is that of the step in m_Rno2. isBlend: with two motions */
    void setActA0();
    void setActA2(u8 isBlend);
    void setActA4(u8 isBlend);
    void setActA6(u8 isBlend);
    void setActA12(u8 isBlend);
    void setActA8(u8 isBlend);
    void setActA10();
    void setActA14(u8 isBlend);
    /* the same for R1_ACT_B */
    void setActB0();
    void setActB2();
    void setActB4();
    void setActB6();
    void setActB8();
    void setActB10(u8 isBlend);
    void setActB12(u8 isBlend);
    void setActB14(u8 isBlend);
    void setActB16();
    void setActB18();
    void setActB20();
    void setActB22();
    void setActB24();
    void setActB26(u8 isBlend);
    void setActB28();
    void setLoop();
    void setOnce();
    void setWing();
    u8 ckGetEnable();
    u8 isOnGround();
    int SetDamage(int damage); /* 1: it is used up */
    void SetBreak();
    void reserve();    /* an enemy is on its way to it, the others leave it alone for 450 frames */
    bool isReserved();
    bool isBoomerang(); /* it flies and has not come back */
    void setSwingTime(f32 time);
    void ckWaterSplash();
    cOmWeapon *getSubWeapon();
    void clearSubWeapon();
    /* GUESS: the name; the game only shows its code */
    void setRno(u8 no0, u8 no1, u8 no2, u8 no3) {
        m_Rno0 = no0;
        m_Rno1 = no1;
        m_Rno2 = no2;
        m_Rno3 = no3;
    }

    cGameObj *m_pParent;         /* 0x600: who holds it, 0 = nobody */
    int m_ParentParts;           /* 0x604: the number of the part of m_pParent that it hangs on */
    cVec m_ParentPos;            /* 0x610: its place on that part */
    cVec m_ParentRot;            /* 0x620: the angles on that part */
    f32 m_FallSpeed;             /* 0x630: in some states how much the speed changes in each frame */
    cVec m_Speed;                /* 0x640 */
    cDamageGive *m_pDamageGive;  /* 0x650: the blow against the player */
    int m_DamageCollNo;          /* 0x654: what AddDamageCollSphere returned for it */
    cDamageGive *m_pDamageGive2; /* 0x658: the blow against everything else */
    int m_DamageCollNo2;         /* 0x65C */
    f32 m_LifeTime;              /* 0x660: frames until the state ends */
    u8 m_IsGetEnable;            /* 0x664: it can be picked up */
    u8 m_IsOnGround;             /* 0x665: it lies on the ground */
    int m_Durability;            /* 0x668: what is left of it, SetDamage */
    f32 m_ReserveTime;           /* 0x66C: counts down, see reserve */
    cGameObj *m_pTarget;         /* 0x670: whom it follows, or to whom it comes back */
    f32 m_Timer;                 /* 0x674 */
    f32 m_Timer2;                /* 0x678: R1_BOOMERANG: until its next sound; R1_ORBIT, R1_HOMING: a speed */
    f32 m_TurnSpeed;             /* 0x67C */
    f32 m_TargetDist;            /* 0x680 */
    f32 m_SwingTime;             /* 0x684: how long it spins in the hand */
    u8 m_IsSplash;               /* 0x688: it has fallen into water */
    cOmWeapon *m_pSubWeapon;     /* 0x68C: the arrow (OBJ_ID_OM7C) of OBJ_ID_OM7B and OM90 */
    cGameObj *m_pCenter;         /* 0x690: R1_ORBIT */
    f32 m_CenterAng;             /* 0x694 */
    u8 field_0x698[0x8];         /* 0x698 */
    cVec m_CenterPos;            /* 0x6A0: its place against m_pCenter: the height in y, how far away it is in z */
    PIECE m_Piece[PIECE_NUM];    /* 0x6B0 */
    /* size 0x790 */
};

/* The first one in reach that nobody holds and nothing stands before. all: also those that an enemy goes to. GUESS: the names */
cOmWeapon *searchWeapon(const cVec &pos, f32 range, int all);

#endif
