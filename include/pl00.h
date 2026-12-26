/* The player. His file is not written yet: what other files use, and what is known of the members. */
#ifndef PL00_H
#define PL00_H

#include "types.h"
#include "cPlBase.h"

class cDamageTake;
class cEm00;
class cEmBase;
class cOmThrow;
class cOmWeapon;
class pl01;

class pl00 : public cPlBase {
public:
    pl00();
    virtual ~pl00();
    virtual int Initialize();
    virtual bool isClip() const;
    virtual void Move();
    virtual void Trans_Extra();
    virtual void setSuspend(bool suspend);
    virtual void setPos(const cVec &pos);
    void SubscreenMode(u32 mode);
    void SubscreenMotSet(u32 no);
    void CannonGameMode(u32 mode);
    void SetCannonReflect(u8 on);
    void SetCannonDamage();
    int ckMotionCam();
    int CkSubScreen();
    void setPaper();
    void setIgnition(const cVec &pos, f32 angY);
    void setPyramidIn();
    void lookCliff(const cVec &pos, f32 angY);
    void clearMotionCam(u32 a, u32 b);
    void DiscardWeapon();
    void DiscardThrowObj();
    void setEventWait();
    void reset();
    int ckAtkActBtnEnable(); /* he can jump or strike with the action button now */
    void setJump(f32 angY);
    void changePl03(int on);     /* 1: he becomes the other figure (pl03), 0: he is himself again. GUESS: the names of these three */
    void setVib(u32 no);         /* the vibration of the controller for a blow at him, 0 to 4 */
    void addDamage(int damage);  /* by the level of the game */

    u8 field_0x5b0[0x50];    /* 0x05B0 */
    f32 m_AttackRate;        /* 0x0600 GUESS: the name; the damage of a blow is multiplied by it */
    f32 m_StickAngL;         /* 0x0604 the direction of the left stick against the camera, 0 = away from it */
    f32 m_StickAngAbsL;      /* 0x0608 the same without its sign */
    f32 m_StickPowL;         /* 0x060C how far it is pushed, the square of it */
    f32 m_StickAngR;         /* 0x0610 the same three of the right stick */
    f32 m_StickAngAbsR;      /* 0x0614 */
    f32 m_StickPowR;         /* 0x0618 */
    u8 m_StickPushL;         /* 0x061C 1: it is pushed since this frame */
    u8 m_StickPushFullL;     /* 0x061D the same, pushed as far as it goes */
    u8 m_StickPushR;         /* 0x061E */
    u8 m_StickOnL;           /* 0x061F 1: it is pushed */
    u8 m_StickOnR;           /* 0x0620 */
    s8 m_PushSquare;         /* 0x0621 frames in which a press of the button still counts, also in the next five */
    s8 m_PushTriangle;       /* 0x0622 */
    s8 m_PushCross;          /* 0x0623 */
    s8 m_PushR1;             /* 0x0624 */
    s8 m_PushCircle;         /* 0x0625 */
    s8 m_PushAction;         /* 0x0626 triangle, in the Japanese version cross */
    s8 m_DoublePush;         /* 0x0627 GUESS: the left stick was pushed forward twice */
    s8 m_DoublePushWait;     /* 0x0628 frames in which the second push counts */
    u8 field_0x629[0x27];    /* 0x0629 */
    int field_0x650;         /* 0x0650 */
    int field_0x654;         /* 0x0654 */
    int field_0x658;         /* 0x0658 */
    u8 field_0x65c[0x1C];    /* 0x065C */
    cDamageTake *m_pDmgTake; /* 0x0678 */
    int m_DmgColl[3];        /* 0x067C the numbers of its shapes; off while field_0x1603 is not 0 */
    int field_0x688;         /* 0x0688 */
    pl01 *m_pHair;           /* 0x068C */
    cEmBase *m_pNearEm;      /* 0x0690 the nearest enemy, first of those in front of him */
    cEm00 *field_0x694;      /* 0x0694 */
    cOmWeapon *m_pWeapon;    /* 0x0698 what he holds, 0 = nothing */
    int field_0x69c;         /* 0x069C */
    cOmThrow *m_pThrowObj;   /* 0x06A0 */
    u8 field_0x6a4[0x4];     /* 0x06A4 */
    cObjBase *m_pPaper;      /* 0x06A8 GUESS: the name; the model that setPaper gives him, 0 = none */
    u8 field_0x6ac[0x4];     /* 0x06AC */
    GP_KAGE_WORK m_Kage[2];  /* 0x06B0 */
    u8 field_0x1550[0xA0];   /* 0x1550 */
    f32 field_0x15f0;        /* 0x15F0 0.88f, 0.7f or 0.5f, new in each frame */
    int m_PlFlag;            /* 0x15F4 */
    f32 m_CamDir;            /* 0x15F8 the direction of the camera */
    f32 m_JoyDir;            /* 0x15FC that of the left stick, seen from the camera */
    s8 field_0x1600;         /* 0x1600 these four count down in each frame */
    s8 field_0x1601;         /* 0x1601 */
    s8 field_0x1602;         /* 0x1602 */
    s8 field_0x1603;         /* 0x1603 */
    f32 m_Gravity;           /* 0x1604 */
    f32 m_SpeedY;            /* 0x1608 of a fall */
    u8 field_0x160c[0x84];   /* 0x160C */
    /* size 0x1690 */
};

cObjBase *GetJacket(); /* 0 when there is none */

#endif
