#ifndef COMBE_H
#define COMBE_H

#include "cOmBase.h"

class cDamageGive;

/* What the shot is: its effect, its way, its blow. Not named after who shoots it, because that is not known of most. */
enum OMBE_TYPE {
    OMBE_TYPE_0,
    OMBE_TYPE_1,  /* turns to the player and becomes faster */
    OMBE_TYPE_2,
    OMBE_TYPE_3,
    OMBE_TYPE_4,  /* runs along the ground */
    OMBE_TYPE_5,
    OMBE_TYPE_6,
    OMBE_TYPE_7,
    OMBE_TYPE_8,
    OMBE_TYPE_9,
    OMBE_TYPE_10,
    OMBE_TYPE_11, /* turns to the player and swings up and down */
    OMBE_TYPE_12, /* swings up and down */
    OMBE_TYPE_13,
    OMBE_TYPE_14, /* swings up and down */
    OMBE_TYPE_15,
    OMBE_TYPE_16, /* runs along the ground */
    OMBE_TYPE_17, /* falls down */
    OMBE_TYPE_18,
    OMBE_TYPE_19,
    OMBE_TYPE_20,
    OMBE_TYPE_21,
    OMBE_TYPE_22,
    OMBE_TYPE_23, /* stays above the ground */
    OMBE_TYPE_24, /* runs along the ground */
    OMBE_TYPE_25,
    OMBE_TYPE_26, /* turns to the player and becomes faster */
    OMBE_TYPE_27, /* turns to the player and becomes faster */
    OMBE_TYPE_28, /* turns to the player and becomes faster */
    OMBE_TYPE_29,
    OMBE_TYPE_30, /* goes through walls */
    OMBE_TYPE_31, /* goes through walls */
    OMBE_TYPE_32, /* goes through walls */
    OMBE_TYPE_33, /* 33 to 40: a blow at one place that does not move */
    OMBE_TYPE_34,
    OMBE_TYPE_35,
    OMBE_TYPE_36,
    OMBE_TYPE_37,
    OMBE_TYPE_38,
    OMBE_TYPE_39,
    OMBE_TYPE_40,
    OMBE_TYPE_41,
    OMBE_TYPE_42,
    OMBE_TYPE_43,
    OMBE_TYPE_44,
    OMBE_TYPE_45,
    OMBE_TYPE_46,
    OMBE_TYPE_47
};

/* a shot of an enemy */
class cOmbe : public cOmBase
{
public:
    /* values of m_Rno0 */
    enum {
        R0_MOVE = 0,
        R0_DIE = 1
    };

    cOmbe();
    virtual ~cOmbe();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_die();
    void SetSpeed(cGameObj *pShooter, const cVec &speed, OMBE_TYPE type);

    cDamageGive *m_pDamageGive;       /* 0x600: the blow against the player */
    int m_DamageCollNo;               /* 0x604 */
    cDamageGive *m_pDamageGiveOthers; /* 0x608: GUESS: against everybody else but the shooter */
    int m_DamageCollNoOthers;         /* 0x60C */
    OMBE_TYPE m_Type;                 /* 0x610 */
    f32 m_HomingTime;                 /* 0x614: frames, how long it turns to the player */
    f32 m_EffTimer;                   /* 0x618: frames until the next effect on the ground */
    int m_EffNum;                     /* 0x61C: how many of them are left */
    f32 m_SwingAng;                   /* 0x620 */
    f32 m_LifeTime;                   /* 0x624: frames */
    f32 m_Gravity;                    /* 0x628 */
    cGameObj *m_pShooter;             /* 0x62C */
    /* size 0x630 */
};

#endif
