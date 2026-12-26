/* A bird that sits on a joint of another object, flies up and comes back to it (kind OBJ_ID_EM32). */
#ifndef CEM32_H
#define CEM32_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

class cDamageTake;

class cEm32 : public cEmBase {
public:
    cEm32();
    virtual ~cEm32();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    void checkDamage();
    void R0_move();
    void R0_damage();
    void R0_die();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    void calcParentPos(); /* place, angle and transparency from m_pParent */
    virtual void StartAction();

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl;     /* 0x674 */
    u8 field_0x678[0xEB8];    /* 0x678 */
    cVec field_0x1530;         /* 0x1530 ? */
    cVec field_0x1540;         /* 0x1540 ? */
    cVec field_0x1550;         /* 0x1550 ? */
    u32 m_Flag;               /* 0x1560 */
    f32 field_0x1564;         /* 0x1564 ? */
    int field_0x1568;         /* 0x1568 ? */
    MESH *m_pHand0;           /* 0x156C: the mesh RH_00; one of the two is shown */
    MESH *m_pHand1;           /* 0x1570: the mesh RH_01 */
    u8 field_0x1574[0xC];     /* 0x1574 */
    cGameObj *m_pParent;      /* 0x1580: it sits on this one */
    int m_ParentParts;        /* 0x1584: the number of the joint */
    u8 field_0x1588[0x8];     /* 0x1588 */
    cVec m_ParentPos;         /* 0x1590: its place on that joint */
    cVec m_ParentRot;         /* 0x15A0 */
    /* size 0x15B0 */
};

#endif
