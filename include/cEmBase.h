/* What all enemies have in common: energy, the bar above the head, the stun value. */
#ifndef CEMBASE_H
#define CEMBASE_H

#include "types.h"
#include "cGameObj.h"
#include "vec.h"

class cDamageTake;
class cIDBase;
struct SET_EM_DATA;

/* an enemy */
class cEmBase : public cGameObj {
public:
    enum {
        STUN_MAX = 100000,
        DEAD_FLAG_NONE = 0xFF /* in m_DeadFlagNo */
    };
    enum eHpBarFlag {
        HPBAR_POS_SET = 1, /* m_HpBarPos is valid */
        HPBAR_FOLLOW = 2,  /* the bar comes after the enemy slowly */
        HPBAR_FADE = 4     /* it fades out */
    };

    cEmBase();
    virtual ~cEmBase();
    /* GUESS: the names of the virtual functions of this class, except StartAction */
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent); /* 0: failed, the enemy is taken away again */
    virtual void Trans_Extra();
    void addStun(int value);
    void decStun();
    void drawHpBar(cVec pos);
    void drawHpBar2(cVec pos); /* with a second part that shows what the last blows took */
    void setDeadFlag();
    bool checkDeadFlag();
    virtual void vfunc_20() = 0; /* empty in every enemy, and nothing calls it */
    virtual int decHp(int damage, cObjBase *pFrom, int stageRate, int noHeat); /* the energy that is left. stageRate: more damage in the later stages */
    virtual cDamageTake *getDamageTake() { return 0; }
    virtual int vfunc_23() { return 0; }
    virtual int setAnger() { return 0; }    /* 1: it is angry now (cEmManage::SetEmAnger) */
    virtual int isDamage() { return 0; }    /* it is being hurt, or dies */
    virtual int vfunc_26() { return 0; }
    virtual void StartAction() {}
    virtual int isDeadHit() { return 0; }   /* it can still be hit without energy */
    cParts *getBodyParts(int no) { return getParts(no); } /* GUESS: the name; the game only shows its code */
    /* GUESS: the name; the game only shows its code */
    u32 field_0x5b0;       /* 0x5B0 */
    int m_Stun;            /* 0x5B4: 0 to STUN_MAX; cEm00 is stunned from 200 on */
    f32 m_StunTime;        /* 0x5B8: until m_Stun gets smaller */
    u8 field_0x5bc[0x4];   /* 0x5BC */
    cVec m_WorkVec[2];     /* 0x5C0: these four are free for the states, each uses them in its own way */
    f32 m_WorkF[4];        /* 0x5E0 */
    int m_WorkI[4];        /* 0x5F0 */
    f32 m_WorkTime[4];     /* 0x600 */
    int field_0x610;       /* 0x610 */
    u8 m_HpBarType;        /* 0x614: 1: drawHpBar2 */
    u8 m_IsBoss;           /* 0x615: GUESS: its energy stands at the edge of the screen; no bar above the head */
    u8 m_HpBarOff;         /* 0x616 */
    u8 m_LockOff;          /* 0x617: GUESS: the player cannot aim at it */
    f32 m_TgtDistSq;       /* 0x618: the square of the distance to its target, without the height */
    u8 field_0x61c[0x4];   /* 0x61C */
    u8 m_IsActBtn;         /* 0x620: its button was shown in the last frame: then it counts from farther away */
    u8 m_StunAct;          /* 0x621: which of two buttons is shown when it is stunned */
    u8 m_HeatDamageType;   /* 0x622: how much more a blow takes while the gauge of the player is used up; 0: 2.0, 1: 1.5 */
    u8 m_IsNoClipOut;      /* 0x623: it moves and is drawn when it is out of the picture, too */
    int field_0x624;       /* 0x624: a number by the kind, up to 4000 */
    cEmBase *m_pParent;    /* 0x628: the third argument of cEmManage::EntryEm */
    u16 m_HpBarFlag;       /* 0x62C: eHpBarFlag */
    u16 field_0x62e;       /* 0x62E ? */
    f32 m_HpBarRate;       /* 0x630: what the bar shows, 0 to 1; it comes after the energy slowly */
    f32 m_HpBarHp;         /* 0x634: the energy at the last blow */
    f32 m_HpBarOldRate;    /* 0x638: the end of the second part of the bar */
    f32 m_HpBarOldAlpha;   /* 0x63C */
    u16 m_DeadFlagNo;      /* 0x640: the number of its flag in g_RoomSave */
    u8 field_0x642[0x2];   /* 0x642 */
    f32 m_HpBarAlpha;      /* 0x644 */
    u8 field_0x648[0x8];   /* 0x648 */
    cVec m_HpBarPos;       /* 0x650 */
    cIDBase *m_pHpBar;     /* 0x660: one of cCockEmBar */
    /* size 0x670 */
};

/* a state of an enemy, in the table that is chosen by m_Rno1. GUESS: the name */
typedef void (cEmBase::*EM_FUNC)();

#endif
