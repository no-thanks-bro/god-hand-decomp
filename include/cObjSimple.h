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

    virtual ~cObjSimple();
    virtual int Initialize();
    void R0_Init();
    virtual void Move();
    void SetOneBodyFlag(bool on); /* the meshes of the head are not shown */
    void SetRingFlag(bool on);
    void SetBustFlag(bool on);
    void SetPendulum(eObjId id, cObj *pParent); /* cloth and hair that swing as those of that enemy */
    void SetPackIndex(int no);                  /* the number of the model in a file with several */
    void SetParentInfo(cObjBase *pParent, int partsNo, cVec pos, cVec rot); /* partsNo -1: no part of it */
    void SetTexChange(int no);

    u8 m_IsPack;             /* 0x04D0: m_PackNo counts */
    int m_PackNo;            /* 0x04D4 */
    u8 m_IsOneBody;          /* 0x04D8 */
    int field_0x4dc;         /* 0x04DC */
    u8 m_IsParent;           /* 0x04E0: m_pParent counts */
    GP_KAGE_WORK m_Kage[2];  /* 0x04F0 */
    u8 m_IsPendulum;         /* 0x1390 */
    int m_PendulumId;        /* 0x1394 eObjId */
    PEN_INFO m_Pen[PEN_NUM]; /* 0x13A0 */
    CLOTH_INFO m_Cloth;      /* 0x2F20 */
    u8 m_IsBust;             /* 0x2FA0 */
    u8 field_0x2fa1[0x4F];   /* 0x2FA1 */
    u8 m_IsRing;             /* 0x2FF0 */
    u8 field_0x2ff1[0xB3];   /* 0x2FF1 */
    int m_ParentType;        /* 0x30A4 GUESS: the name; which parts hang on the parent */
    u8 field_0x30a8[0x8];    /* 0x30A8 */
    cObjBase *m_pParent;     /* 0x30B0 */
    int m_ParentPartsNo;     /* 0x30B4 */
    cVec m_ParentPos;        /* 0x30C0 against the parent */
    cVec m_ParentRot;        /* 0x30D0 */
    /* size 0x30E0 */
};

#endif
