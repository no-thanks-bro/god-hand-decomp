/* The woman of the room r408 who has to be saved, and other people who are in trouble (OBJ_ID_EMA2, OBJ_ID_EMA3).
   m_Set.m_Kind chooses the model, m_Set.m_AppPattern what she does at the start. */
#ifndef CEMA2_H
#define CEMA2_H

#include "types.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cObjBase.h"
#include "vec.h"

class cDamageTake;
class cOmItem;
class cOmWeapon;
struct MESH;

class cEma2 : public cEmBase {
public:
    /* m_EmaFlag */
    enum {
        EMA_FAR_FADE = 1,         /* she fades out when she is far away */
        EMA_SIT = 2,              /* she sits on the ground in this frame: other motions when she is hit */
        EMA_ITEM_GIVEN = 4,
        EMA_ESCAPE = 8,           /* StartEscape */
        EMA_NO_FADE = 0x10,       /* she is always seen, and does not touch the walls */
        EMA_NO_WALL = 0x20,       /* no check of the walls in this frame */
        EMA_NO_THANK = 0x40,            /* the player has hit her while no enemy was near: she gives nothing */
        EMA_SWITCH = 0x80,        /* gotoSwitch */
        EMA_KISS = 0x100,         /* ckKiss */
        EMA_STUMBLED = 0x200,     /* she stumbles only once on her way */
        EMA_NO_GROUND = 0x10000   /* no check of the ground in this frame */
    };
    /* m_Set.m_Flag */
    enum {
        SET_FLAG_NO_THANK = 0x10000000 /* EMA_NO_THANK from the beginning */
    };
    /* m_Set.m_AppPattern: what she does at the start. GUESS: the names */
    enum {
        APP_FEAR = 0,
        APP_WAIT = 1,          /* this and the next three: MOVE_WAIT with m_Rno3 0 to 3 */
        APP_FEAR_STAY = 5,     /* she stays afraid when the player comes */
        APP_POISON = 6,
        APP_FIRE = 7,
        APP_SWITCH = 8,
        APP_SINK = 9,
        APP_WAIT_4 = 10,
        APP_09 = 11,
        APP_ESCAPE_DIE = 12,
        APP_STAND = 13,
        APP_WAIT_ENEMY = 14,
        APP_12 = 15
    };
    /* m_Rno0 */
    enum {
        R0_MOVE = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2
    };
    /* m_Rno1 in R0_move */
    enum {
        MOVE_THANK = 0,
        MOVE_STAND = 1,
        MOVE_FEAR = 2,
        MOVE_WAIT = 3,
        MOVE_ESCAPE = 4,
        MOVE_POISON = 5,
        MOVE_FIRE = 6,
        MOVE_SWITCH = 7,
        MOVE_SINK = 8,        /* a weapon that jumps at her takes energy from her, without it she sinks */
        MOVE_09 = 9,
        MOVE_ESCAPE_DIE = 10, /* StartEscape kills her */
        MOVE_WAIT_ENEMY = 11, /* then MOVE_FEAR */
        MOVE_12 = 12
    };
    /* m_Rno2 in R1_move_thank */
    enum {
        THANK_SIT = 0,
        THANK_FEAR = 2,      /* until no enemy is near */
        THANK_STAND_UP = 4,
        THANK_LOOK = 6,      /* she has given it */
        THANK_GIVE = 8,
        THANK_HOLD = 10,     /* until the player takes it */
        THANK_END = 12
    };
    /* m_Rno2 in R1_move_switch */
    enum {
        SWITCH_WAIT = 0,     /* for gotoSwitch */
        SWITCH_GO = 2,
        SWITCH_PUSH = 4,
        SWITCH_LOOK = 6,
        SWITCH_RETURN = 8,   /* to the player */
        SWITCH_KISS = 10,
        SWITCH_KISS_END = 12,
        SWITCH_END = 14,
        SWITCH_SIT = 16,     /* an enemy is near */
        SWITCH_FEAR = 18,
        SWITCH_STAND_UP = 20
    };
    /* m_Rno2 in the other ones, the number after each: the same step goes on */
    enum {
        FEAR_SIT = 0,
        FEAR_STAND_UP = 2,
        ESCAPE_RUN = 0,
        ESCAPE_STUMBLE = 2,
        POISON_LIE = 0,
        POISON_DIE = 2,       /* SetPoisonDie */
        SINK_WAIT = 0,
        SINK_HIT = 2,         /* hitByWeapon */
        ESCAPE_DIE_WAIT = 0,  /* for StartEscape */
        ESCAPE_DIE_DIE = 2,
        WAIT_ENEMY_STAND = 0,
        WAIT_ENEMY_SIT = 2
    };
    /* what a motion marks in m_SeqFlag. GUESS: the names */
    enum {
        SEQ_GIVE = 1, /* the thing is in her hand from here on */
        SEQ_SIT = 2   /* she sits */
    };
    /* places in m_pData: her motions, and behind each one what it marks. GUESS: the names */
    enum {
        DATA_FEAR = 10, /* she sits and is afraid */
        DATA_STAND_UP = 12,
        DATA_RUN = 14,
        DATA_RUN_2 = 16,
        DATA_SIT_DOWN = 18,
        DATA_DAMAGE = 20,
        DATA_DAMAGE_2 = 22,
        DATA_DIE = 36,
        DATA_DAMAGE_SIT = 42,
        DATA_DAMAGE_SIT_2 = 44,
        DATA_RUN_HURT = 46, /* her energy is not full */
        DATA_WAIT = 48, /* these four: m_Rno3 of MOVE_WAIT */
        DATA_WAIT_1 = 50,
        DATA_WAIT_2 = 52,
        DATA_WAIT_3 = 54,
        DATA_THANK = 56, /* one of these three */
        DATA_THANK_2 = 58,
        DATA_THANK_3 = 60,
        DATA_GIVE = 62,
        DATA_HOLD = 64,
        DATA_GIVE_END = 66,
        DATA_POISON = 68,
        DATA_POISON_DIE = 70,
        DATA_FIRE = 72,
        DATA_DIE_SIT = 76,
        DATA_PUSH = 78, /* the switch */
        DATA_STAND = 80,
        DATA_WAIT_4 = 82,
        DATA_KISS = 84,
        DATA_KISS_END = 86,
        DATA_KISS_PL = 88, /* the motion of the player that goes with DATA_KISS */
        DATA_SINK = 90,
        DATA_SINK_HIT = 92,
        DATA_STUMBLE = 94,
        DATA_ESCAPE_DIE = 96,
        DATA_ESCAPE_DIE_END = 98 /* replaced by DATA_DIE at once */
    };
    /* GUESS: the names of the sounds. VOICE_...: of SE_BLK_EM, SE2_...: of SE_BLK_ROOM, the others of SE_BLK_CORE */
    enum {
        SE_HIT = 10,
        SE_BLOW = 0x96,     /* setDamage */
        VOICE_HELP = 0x5A,
        VOICE_PAIN = 0x5C,
        VOICE_THANK = 0x5D,
        VOICE_DIE = 0x5F,
        SE2_KISS = 0x33,
        SE2_SINK = 0x51,
        SE2_SUFFER = 0x60   /* poison, fire, MOVE_SINK */
    };
    /* m_Rno1 in R0_damage */
    enum {
        DAMAGE_MOTION = 0,
        DAMAGE_SIT = 1
    };
    /* m_Rno1 in R0_die */
    enum {
        DIE_MOTION = 0,
        DIE_SIT = 1,
        DIE_FADE = 2
    };

    cEma2();
    virtual ~cEma2();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    /* GUESS: the names of the functions that are not virtual, up to initModel */
    void checkDamage();
    void R0_move();
    void R1_move_thank();  /* she stands up and gives the player a thing when no enemy is near */
    void R1_move_stand();
    void R1_move_fear();   /* she sits until no enemy is near, or the player comes */
    void R1_move_wait();   /* the same with other motions, chosen by m_Rno3 */
    void R1_move_escape(); /* to m_EscPos */
    void R1_move_poison();
    void R1_move_fire();   /* near the two cOmbb */
    void R1_move_switch(); /* r408: to m_SwitchPos, then back to the player */
    void R1_move_sink();   /* she sinks when she is dead; hitByWeapon takes energy from her */
    void R1_move_09();
    void R1_move_escapeDie();     /* StartEscape kills her */
    void R1_move_waitEnemy();
    void R1_move_12();
    void R0_damage();
    void R1_damage_motion();
    void R1_damage_sit();
    void R0_die();
    void R1_die_motion();
    void R1_die_sit();
    void R1_die_fade();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    void setDamage();
    void StartEscape();
    void SetEscPos(const cVec &pos);
    void SetPoison();
    void SetPoisonDie();
    /* GUESS: the names of these three */
    void moveHang();    /* a part that hangs loosely */
    int isSeePlayer();  /* nothing stands between her and the player */
    int isFire();       /* one of the two cOmbb gives fire */
    void gotoSwitch(const cVec &pos);
    int ckCatchPlayer(); /* 1: she can hold the player. GUESS: the name */
    void GetPlMotion(int type, f32 blend, f32 frame); /* GUESS: the name, after cEm00; type is not used. The motion of the player that goes with hers */
    int ckKiss(); /* 1: she has kissed the player */
    void hitByWeapon(); /* a thrown weapon arrives; only R1_move_sink looks at it. GUESS: the name */

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl[4];    /* 0x674 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x690 */
    SET_EM_DATA m_Set;          /* 0x1530 */
    cVec m_NextPos;             /* 0x1570 the next point of her way */
    cVec field_0x1580;          /* 0x1580 */
    cVec m_EscPos;              /* 0x1590 where she runs to */
    cVec m_SwitchPos;           /* 0x15A0 */
    u32 m_EmaFlag;              /* 0x15B0 */
    f32 m_Gravity;              /* 0x15B4 */
    f32 m_FallSpeed;            /* 0x15B8 */
    f32 m_VoiceTime;            /* 0x15BC until she cries for help again */
    f32 m_EnemyTime;            /* 0x15C0 150 frames from the last one with an enemy near */
    cOmItem *m_pItem;           /* 0x15C4 what she holds in her hand */
    int field_0x15c8;           /* 0x15C8 */
    MESH *m_pHandR[4];          /* 0x15CC */
    MESH *m_pHandL[4];          /* 0x15DC */
    cOmWeapon *m_pWeapon;       /* 0x15EC */
    cVec m_HangPos;             /* 0x15F0 where the end of the loose part is */
    f32 m_HangSpeed;            /* 0x1600 */
    u8 m_IsFadeOut;             /* 0x1604 with EMA_FAR_FADE */
    /* size 0x1610 */
};

#endif
