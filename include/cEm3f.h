/* Hangs on a joint of another object (kind OBJ_ID_EM3F) and does nothing by itself. */
#ifndef CEM3F_H
#define CEM3F_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

class cEm3f : public cEmBase {
public:
    cEm3f();
    virtual ~cEm3f();
    virtual int Initialize();
    virtual void Release();
    virtual void Move();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    void calcParentPos(); /* place, angle and transparency from m_pParent */
    virtual cVec *getLockOnPos();
    cGameObj *getParent();

    u8 field_0x670[0x20];       /* 0x670 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x690 GUESS: nothing uses it */
    cVec field_0x1530;          /* 0x1530 */
    cVec field_0x1540;          /* 0x1540 */
    cVec field_0x1550;          /* 0x1550 */
    u8 field_0x1560[0x4];       /* 0x1560 */
    f32 m_Gravity;              /* 0x1564 as in cEm30; nothing reads it */
    int m_FallSpeed;            /* 0x1568 */
    u8 field_0x156c[0x14];      /* 0x156C */
    cGameObj *m_pParent;        /* 0x1580 it hangs on this one */
    int m_ParentParts;          /* 0x1584 the number of the joint */
    cVec m_ParentPos;           /* 0x1590 its place on that joint */
    cVec m_ParentRot;           /* 0x15A0 */
    /* size 0x15B0 or more */
};

#endif
