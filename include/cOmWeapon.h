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
        R1_ACT_A,      /* a weapon with motions of its own, one for each action of its owner (cEm00::m_pActAWeapon) */
        R1_ACT_B,      /* another one (cEm00::m_pActBWeapon) */
        R1_LOOP,       /* one motion again and again */
        R1_ONCE,       /* one motion once, then R1_PARENT */
        R1_WING,       /* cEm00::m_pEm23Weapon */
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
    /* m_Rno2, the steps of some of the states; the number after each one: the same step goes on */
    enum {
        FALL_AIR = 0,
        FALL_GROUND = 2,  /* it can be picked up */
        FALL_LAID = 3,    /* the same, for those that the room has laid down */
        FALL_DISCARD = 4  /* setDiscard */
    };
    enum {
        THROW_FLY = 0,
        THROW_BURST = 2
    };
    enum {
        BOOMERANG_FLY = 0,
        BOOMERANG_AIM = 2, /* OBJ_ID_OM67: stays between m_pTarget and the player */
        BOOMERANG_RETURN = 4
    };
    enum {
        THROW_PL_FLY = 0,
        THROW_PL_BURST = 2 /* only OBJ_ID_OM7C */
    };
    /* m_Rno3 in R1_THROW_PL */
    enum {
        THROW_PL_TUMBLE = 0,
        THROW_PL_STRAIGHT = 1 /* the long ones, with the point first */
    };
    enum {
        ORBIT_RISE = 0,
        ORBIT_TURN = 2
    };
    enum {
        SHOT_ABOVE_FOLLOW = 0,
        SHOT_ABOVE_FALL = 2
    };
    enum {
        HOMING_FLY = 0,
        HOMING_BURST = 2
    };
    enum {
        APPEAR_FADE_IN = 0,
        APPEAR_MOVE = 2,
        APPEAR_WAIT = 4,
        APPEAR_FADE_OUT = 6
    };
    enum {
        LEAVE_WAIT = 0,
        LEAVE_GO = 2
    };
    /* R1_ACT_A and R1_ACT_B: what the owner does, a state of cEm00. m_Rno3: with two motions */
    enum {
        ACT_A_IDLE = 0,
        ACT_A_ATTACK_0 = 2, /* R1_attackOm66, by its m_Rno3 */
        ACT_A_COMBO = 4,    /* R1_attackCombo */
        ACT_A_ATTACK_1 = 6,
        ACT_A_REACH = 8,    /* R1_reachForPlayer */
        ACT_A_CATCH = 10,   /* R1_catch15 */
        ACT_A_ATTACK_3 = 12,
        ACT_A_ATTACK_2 = 14 /* and R1_standWeapon */
    };
    enum {
        ACT_B_IDLE = 0,
        ACT_B_SHOOT_READY = 2, /* these six: R1_shootSpread and states like it */
        ACT_B_SHOOT_END = 4,
        ACT_B_SHOOT_0 = 6,
        ACT_B_SHOOT_VOICE = 8, /* the player is far away */
        ACT_B_SHOOT_1 = 10,
        ACT_B_ATTACK = 12,     /* R1_attack */
        ACT_B_DAMAGE = 14,     /* these four: R1_damageRecover */
        ACT_B_RECOVER_SHOOT = 16,
        ACT_B_RECOVER_END = 18,
        ACT_B_RECOVER = 20,
        ACT_B_CALL_PARTNER = 22, /* R1_callPartner */
        ACT_B_TAUNT = 24,      /* R1_shootSpread: R1_TAUNT_FAR follows */
        ACT_B_COMBO = 26,      /* R1_attackCombo */
        ACT_B_APPEAR = 28      /* R1_appearCamera */
    };
    /* the files of their motions; ..._SEQ goes with the one in front of it (m_Rno3) */
    enum {
        DATA_A_IDLE = 3,
        DATA_A_ATTACK_0 = 5,
        DATA_A_ATTACK_0_SEQ = 6,
        DATA_A_COMBO = 7,
        DATA_A_COMBO_SEQ = 8,
        DATA_A_ATTACK_1 = 9,
        DATA_A_ATTACK_1_SEQ = 10,
        DATA_A_ATTACK_3 = 11,
        DATA_A_ATTACK_3_SEQ = 12,
        DATA_A_REACH = 13,
        DATA_A_REACH_SEQ = 14,
        DATA_A_CATCH = 15,
        DATA_A_ATTACK_2 = 16,
        DATA_A_ATTACK_2_SEQ = 17
    };
    enum {
        DATA_B_IDLE = 3,
        DATA_B_SHOOT_READY = 4,
        DATA_B_SHOOT_END = 5,
        DATA_B_SHOOT_0 = 6,
        DATA_B_SHOOT_1 = 7,
        DATA_B_SHOOT_1_SEQ = 8,
        DATA_B_ATTACK = 9,
        DATA_B_ATTACK_SEQ = 10,
        DATA_B_CALL_PARTNER = 11,
        DATA_B_DAMAGE_1 = 12,
        DATA_B_DAMAGE_0 = 13,
        DATA_B_RECOVER_SHOOT = 14,
        DATA_B_RECOVER_END = 15,
        DATA_B_RECOVER = 16,
        DATA_B_SHOOT_VOICE = 17,
        DATA_B_COMBO = 18,
        DATA_B_COMBO_SEQ = 19,
        DATA_B_TAUNT = 20,
        DATA_B_APPEAR = 22
    };
    /* and of the others */
    enum {
        DATA_EFFECT = 3, /* the effects of OBJ_ID_OMAE */
        DATA_MOTION = 3, /* R1_LOOP, R1_ONCE, R1_WING */
        DATA_LEAVE_WAIT = 3,
        DATA_LEAVE_GO = 4
    };
    /* the sounds of SE_BLK_CORE, SE2_...: those of SE_BLK_ROOM. GUESS: all their names */
    enum {
        SE_BOOMERANG = 0x82,
        SE_HIT_OM80 = 0xEA, /* OM80 hits someone or the ground */
        SE_HAND_ON_STRONG = 0xF0, /* SE_HAND_ON...: it hits someone */
        SE_HAND_ON_THROW = 0xFF,
        SE_THROW_BURST = 0x101,
        SE_HAND_ON = 0x111,
        SE_HAND_ON_2 = 0x112,
        SE_GROUND = 0x115, /* SE_GROUND...: it falls to the ground or breaks; the kinds without a number have one of these two */
        SE_GROUND_2 = 0x116,
        SE_SHOT_GONE = 0x11C,
        SE_HAND_ON_BLADE = 0x11D,
        SE_GROUND_OM63 = 0x11E,
        SE_HAND_ON_BURST = 0x123,
        SE_HAND_ON_OM79 = 0x12B,
        SE_SPIN = 0x12F,       /* SE_SPIN...: in the air, thrown by the player */
        SE_SPIN_2 = 0x130,
        SE_SPIN_LONG = 0x132,
        SE_HAND_ON_EM = 0x140, /* SE_HAND_ON_EM...: an enemy hits the player with it */
        SE_HAND_ON_EM_OM62 = 0x141,
        SE_HAND_ON_EM_OM63 = 0x142 /* also OMB7 */
    };
    enum {
        SE2_SPIN_OMB7 = 0x23,
        SE2_GROUND_OMB7 = 0x27,
        SE2_WATER = 0x50,
        SE2_SHOT_HIT = 0xA0,
        SE2_SHOT = 0xA2,
        SE2_GROUND_OMAF = 0xD4,
        SE2_SPIN_OMAF = 0xD5
    };
    /* the layers of its model */
    enum {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40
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
    cGameObj *m_pParent;         /* 0x600 who holds it, 0 = nobody */
    int m_ParentParts;           /* 0x604 the number of the part of m_pParent that it hangs on */
    cVec m_ParentPos;            /* 0x610 its place on that part */
    cVec m_ParentRot;            /* 0x620 the angles on that part */
    f32 m_FallSpeed;             /* 0x630 in some states how much the speed changes in each frame */
    cVec m_Speed;                /* 0x640 */
    cDamageGive *m_pDamageGive;  /* 0x650 the blow against the player */
    int m_DamageCollNo;          /* 0x654 what AddDamageCollSphere returned for it */
    cDamageGive *m_pDamageGive2; /* 0x658 the blow against everything else */
    int m_DamageCollNo2;         /* 0x65C */
    f32 m_LifeTime;              /* 0x660 frames until the state ends */
    u8 m_IsGetEnable;            /* 0x664 it can be picked up */
    u8 m_IsOnGround;             /* 0x665 it lies on the ground */
    int m_Durability;            /* 0x668 what is left of it, SetDamage */
    f32 m_ReserveTime;           /* 0x66C counts down, see reserve */
    cGameObj *m_pTarget;         /* 0x670 whom it follows, or to whom it comes back */
    f32 m_Timer;                 /* 0x674 */
    f32 m_Timer2;                /* 0x678 R1_BOOMERANG: until its next sound; R1_ORBIT, R1_HOMING: a speed */
    f32 m_TurnSpeed;             /* 0x67C */
    f32 m_TargetDist;            /* 0x680 */
    f32 m_SwingTime;             /* 0x684 how long it spins in the hand */
    u8 m_IsSplash;               /* 0x688 it has fallen into water */
    cOmWeapon *m_pSubWeapon;     /* 0x68C the arrow (OBJ_ID_OM7C) of OBJ_ID_OM7B and OM90 */
    cGameObj *m_pCenter;         /* 0x690 R1_ORBIT */
    f32 m_CenterAng;             /* 0x694 */
    cVec m_CenterPos;            /* 0x6A0 its place against m_pCenter: the height in y, how far away it is in z */
    PIECE m_Piece[PIECE_NUM];    /* 0x6B0 */
    /* size 0x790 */
};

/* The first one in reach that nobody holds and nothing stands before. all: also those that an enemy goes to. GUESS: the names */
cOmWeapon *searchWeapon(const cVec &pos, f32 range, int all);

#endif
