#ifndef COMBASE_H
#define COMBASE_H

#include "types.h"
#include "cGameObj.h"
#include "espSys.h"
#include "vec.h"

class cDamageTake;
class cVec;

class cOmBase : public cGameObj
{
public:
    cOmBase();
    virtual ~cOmBase();
    virtual int Initialize();
    virtual int vfunc_19(int);
    virtual void Move();
    void setMeshColorFromLayer(u32, f32, f32, f32);
    void setMeshDispFromLayer(u32, bool);
    int checkDamage(cDamageTake *);
    void setScrSollEnable(bool);
    int moveBegin();
    void moveEnd();
    void dieCommon();
    int canCarry();
    int canItemDrop();
    void calcParabolaVector(cVec &, const cVec &, const cVec &, f32, f32);
    void setTexChange(u32);
    virtual void setPos(const cVec &);
    virtual void setRot(const cVec &);
    virtual void vfunc_20();
    virtual bool isClip() const;

    int field_0x5b0;     /* 0x5B0 ? */
    u32 field_0x5b4;     /* 0x5B4 ? */
    int field_0x5b8;     /* 0x5B8 */
    u8 field_0x5bc[0x4]; /* 0x5BC */
    u8 field_0x5c0[16];     /* 0x5C0 */
    f32 field_0x5d0;     /* 0x5D0 */
    f32 field_0x5d4;     /* 0x5D4 */
    f32 field_0x5d8;     /* 0x5D8 */
    f32 field_0x5dc;     /* 0x5DC */
    void *field_0x5e0;   /* 0x5E0 */
    eEffId m_DamageEffId;     /* 0x5E4 */
    eEffDataType m_DamageEffType;     /* 0x5E8 ? */
    eEffId m_BreakEffId;     /* 0x5EC */
    eEffDataType m_BreakEffType;     /* 0x5F0 */
    s16 m_DamageSe;     /* 0x5F4 */
    s16 m_BreakSe;     /* 0x5F6 */
    /* size 0x600 */
};

#endif
