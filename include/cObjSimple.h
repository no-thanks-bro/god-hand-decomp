/* An object without a class of its own: only a model with its motions, as the figures of a scene need it. */
#ifndef COBJSIMPLE_H
#define COBJSIMPLE_H

#include "types.h"
#include "cObjBase.h"
#include "emCloth.h"
#include "objId.h"

class cObjSimple : public cObjBase {
public:
    enum { PEN_NUM = 44 };
    enum { /* m_ShadowType */
        SHADOW_NONE,
        SHADOW_HUMAN,
        SHADOW_PL,
        SHADOW_HUMAN2, /* the same parts with another bit in m_BaseFlag */
        SHADOW_EM64
    };

    /* m_ParentType: what this is, by the joints of the man on which it hangs. GUESS: the names */
    enum {
        PARENT_NONE = 0,
        PARENT_HANDS = 1,     /* both hands with their forearms */
        PARENT_HEAD = 2,      /* chest, neck and head */
        PARENT_HAND_R = 3,    /* the right hand with its forearm; the one of the man is not shown */
        PARENT_SHOULDERS = 4, /* chest, collars and shoulders */
        PARENT_WHOLE = 5      /* the whole model, no single part */
    };

    /* the joints of those models */
    enum {
        HANDS_FOREARM_L = 0,
        HANDS_HAND_L = 1,
        HANDS_FOREARM_R = 17,
        HANDS_HAND_R = 18
    };
    enum {
        HEAD_CHEST = 0,
        HEAD_NECK = 1,
        HEAD_HEAD = 2
    };
    enum {
        HAND_R_FOREARM = 0,
        HAND_R_HAND = 1
    };
    enum {
        SHOULDERS_CHEST = 0,
        SHOULDERS_COLLAR_R = 1,
        SHOULDERS_COLLAR_R_2 = 2, /* between the collar and the shoulder */
        SHOULDERS_SHOULDER_R = 3,
        SHOULDERS_COLLAR_L = 4,
        SHOULDERS_COLLAR_L_2 = 5,
        SHOULDERS_SHOULDER_L = 6
    };

    cObjSimple() {
        m_IsPack = 0;
        m_IsPendulum = 0;
        m_IsBust = 0;
        m_IsParent = 0;
        m_IsRing = 0;
        m_ParentType = PARENT_NONE;
    }
    virtual int Initialize();
    void R0_Init();
    virtual void Move();
    /* GUESS: the names of the next five */
    void moveBust();
    void moveHands();
    void moveParent();
    void moveRing();
    void swingRing(int no, f32 swing, f32 pull);
    void SetOneBodyFlag(bool on); /* the meshes of the head are not shown */
    void SetRingFlag(bool on);
    void SetBustFlag(bool on);
    void SetPendulum(eObjId id, cObj *pParent); /* cloth and hair that swing as those of that enemy */
    void SetPackIndex(int no);                  /* the number of the model in a file with several */
    void SetParentInfo(cObjBase *pParent, int partsNo, cVec pos, cVec rot); /* partsNo -1: no part of it */
    void SetTexChange(int no);

    u8 m_IsPack;             /* 0x04D0 m_PackNo counts */
    int m_PackNo;            /* 0x04D4 */
    u8 m_IsOneBody;          /* 0x04D8 */
    int m_ShadowType;        /* 0x04DC SHADOW_... */
    u8 m_IsParent;           /* 0x04E0 m_pParent counts */
    GP_KAGE_WORK m_Kage[GP_KAGE_WORK::FRAME_NUM]; /* 0x04F0 */
    u8 m_IsPendulum;         /* 0x1390 */
    int m_PendulumId;        /* 0x1394 eObjId */
    PEN_INFO m_Pen[PEN_NUM]; /* 0x13A0 */
    CLOTH_INFO m_Cloth;      /* 0x2F20 */
    u8 m_IsBust;             /* 0x2FA0 */
    cVec m_BustPos;          /* 0x2FB0 where the end of the part would be */
    f32 m_BustSpeed;         /* 0x2FC0 */
    cVec m_RootPos;          /* 0x2FD0 of the first part */
    cVec m_RootPosOld;       /* 0x2FE0 in the last frame */
    u8 m_IsRing;             /* 0x2FF0 */
    cVec m_RingPosOld[4][2]; /* 0x3000 of the parts beside the rings; two pairs are used */
    f32 m_RingSpeed[8];      /* 0x3080 */
    f32 m_RingAdd;           /* 0x30A0 */
    int m_ParentType;        /* 0x30A4 PARENT_... GUESS: the name; which parts hang on the parent */
    u8 field_0x30a8[0x8];    /* 0x30A8 */
    cObjBase *m_pParent;     /* 0x30B0 */
    int m_ParentPartsNo;     /* 0x30B4 */
    cVec m_ParentPos;        /* 0x30C0 against the parent */
    cVec m_ParentRot;        /* 0x30D0 */
    /* size 0x30E0 */
};

#endif
