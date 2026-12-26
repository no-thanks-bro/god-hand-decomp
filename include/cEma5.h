/* An enemy (kind OBJ_ID_EMA5); the members are read from the code, not named yet. */
#ifndef CEMA5_H
#define CEMA5_H

#include "types.h"
#include "cEmBase.h"
#include "cObjBase.h"
#include "vec.h"

class cDamageTake;

class cEma5 : public cEmBase {
public:
    cEma5();
    virtual ~cEma5();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    virtual bool isClip() const;
    virtual void vfunc_20();

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl;     /* 0x674 */
    int field_0x678;          /* 0x678 ? */
    int field_0x67c;          /* 0x67C ? */
    int field_0x680;          /* 0x680 ? */
    u8 field_0x684[0xC];      /* 0x684 */
    GP_KAGE_WORK field_0x690; /* 0x690 */
    u8 field_0xde0[0x750];    /* 0xDE0 */
    int field_0x1530;         /* 0x1530 ? */
    u8 field_0x1534[0xC];     /* 0x1534 */
    cVec field_0x1540;         /* 0x1540 ? */
    f32 field_0x1550;         /* 0x1550 ? */
    int field_0x1554;         /* 0x1554 ? */
    int field_0x1558;         /* 0x1558 ? */
    int field_0x155c;         /* 0x155C */
    u8 field_0x1560;          /* 0x1560 ? */
    u8 field_0x1561;          /* 0x1561 ? */
    u8 field_0x1562[0xE];     /* 0x1562 */
    cVec field_0x1570;         /* 0x1570 ? */
    cVec field_0x1580;         /* 0x1580 ? */
    cVec field_0x1590;         /* 0x1590 ? */
    int field_0x15a0;         /* 0x15A0 */
    f32 field_0x15a4;         /* 0x15A4 */
    f32 field_0x15a8;         /* 0x15A8 */
    f32 field_0x15ac;         /* 0x15AC */
    int field_0x15b0;         /* 0x15B0 ? */
    void *field_0x15b4;       /* 0x15B4 ? */
    void *field_0x15b8;       /* 0x15B8 ? */
    void *field_0x15bc;       /* 0x15BC ? */
    void *field_0x15c0;       /* 0x15C0 ? */
    int field_0x15c4;         /* 0x15C4 ? */
    void *field_0x15c8;       /* 0x15C8 ? */
    void *field_0x15cc;       /* 0x15CC ? */
    void *field_0x15d0;       /* 0x15D0 ? */
    u8 field_0x15d4[0xC];     /* 0x15D4 */
    cVec field_0x15e0;         /* 0x15E0 ? */
    f32 field_0x15f0;         /* 0x15F0 ? */
    u8 field_0x15f4;          /* 0x15F4 */
    /* size 0x1600 */
};

#endif
