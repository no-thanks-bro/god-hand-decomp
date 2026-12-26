/* The player. */
#ifndef PL00_H
#define PL00_H

#include "types.h"
#include "cPlBase.h"

class cDamageGive;
class cDamageTake;
class MESH;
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

    struct DMG_GIVE {
        cDamageGive *m_pGive;
        int m_Coll; /* the number of its shape */
    };
    enum { /* the numbers of m_DmgGive */
        DMG_GIVE_SPHERE = 0,
        DMG_GIVE_HIGH = 1,
        DMG_GIVE_MIDDLE = 2,
        DMG_GIVE_LONG = 3,
        DMG_GIVE_BOX = 4,
        DMG_GIVE_NUM = 5
    };

    DMG_GIVE m_DmgGive[DMG_GIVE_NUM]; /* 0x05B0 */
    int field_0x5d8;         /* 0x05D8 4 = he moves slower */
    f32 field_0x5dc;         /* 0x05DC GUESS: m_MotionSpeed as it was */
    s16 field_0x5e0;         /* 0x05E0 */
    s16 field_0x5e2;         /* 0x05E2 */
    s16 field_0x5e4;         /* 0x05E4 */
    s16 field_0x5e6;         /* 0x05E6 */
    int field_0x5e8;         /* 0x05E8 */
    int field_0x5ec;         /* 0x05EC */
    s16 field_0x5f0;         /* 0x05F0 */
    s16 field_0x5f2;         /* 0x05F2 */
    int field_0x5f4;         /* 0x05F4 0 when field_0x5f8 has run down */
    int field_0x5f8;         /* 0x05F8 */
    int field_0x5fc;         /* 0x05FC frames */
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
    cVec field_0x630;        /* 0x0630 the place before the last one */
    cObj *field_0x640;       /* 0x0640 */
    cObj *field_0x644;       /* 0x0644 */
    s8 field_0x648;          /* 0x0648 */
    u8 field_0x649;          /* 0x0649 */
    cVec field_0x650;        /* 0x0650 */
    cVec field_0x660;        /* 0x0660 */
    f32 field_0x670;         /* 0x0670 */
    f32 field_0x674;         /* 0x0674 */
    cDamageTake *m_pDmgTake; /* 0x0678 */
    int m_DmgColl[4];        /* 0x067C the numbers of its shapes; off while field_0x1603 is not 0 */
    pl01 *m_pHair;           /* 0x068C */
    cEmBase *m_pNearEm;      /* 0x0690 the nearest enemy, first of those in front of him */
    cEm00 *field_0x694;      /* 0x0694 */
    cOmWeapon *m_pWeapon;    /* 0x0698 what he holds, 0 = nothing */
    int field_0x69c;         /* 0x069C */
    cOmThrow *m_pThrowObj;   /* 0x06A0 */
    int field_0x6a4;         /* 0x06A4 */
    cObjBase *m_pPaper;      /* 0x06A8 GUESS: the name; the model that setPaper gives him, 0 = none */
    GP_KAGE_WORK m_Kage[2];  /* 0x06B0 */
    MESH *m_pMeshGodHand;    /* 0x1550 "GH_00"; 0 in the costumes that hide it */
    MESH *m_pMeshHandR[4];   /* 0x1554 "RH_00" to "RH_03" */
    MESH *m_pMeshHandL[4];   /* 0x1564 "LH_00" to "LH_03" */
    MESH *m_pMeshGodArm;     /* 0x1574 "GHA_00" */
    cVec field_0x1580[2];    /* 0x1580 */
    u8 field_0x15a0[0x10];   /* 0x15A0 */
    int field_0x15b0;        /* 0x15B0 */
    int field_0x15b4;        /* 0x15B4 */
    int field_0x15b8;        /* 0x15B8 */
    int field_0x15bc;        /* 0x15BC */
    f32 field_0x15c0;        /* 0x15C0 */
    f32 field_0x15c4;        /* 0x15C4 */
    u8 field_0x15c8[0x8];    /* 0x15C8 */
    f32 field_0x15d0;        /* 0x15D0 */
    cVec field_0x15e0;       /* 0x15E0 */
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
    int field_0x160c;        /* 0x160C */
    f32 field_0x1610;        /* 0x1610 */
    s16 field_0x1614;        /* 0x1614 */
    s16 field_0x1616;        /* 0x1616 counts down in each frame */
    s16 field_0x1618;        /* 0x1618 the same */
    int field_0x161c;        /* 0x161C */
    int field_0x1620;        /* 0x1620 */
    u8 field_0x1624[0x6C];   /* 0x1624 */
    /* size 0x1690 */
};

cObjBase *GetJacket(); /* 0 when there is none */

#endif
