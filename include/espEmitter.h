#ifndef ESPEMITTER_H
#define ESPEMITTER_H

#include "types.h"
#include "cNode.h"
#include "espSys.h"
#include "espWork.h"
#include "vec.h"

class espEmitter : public cNode
{
public:
    espEmitter();
    virtual ~espEmitter();
    virtual int vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int frame, int mode);
    virtual void vfunc_06(espBase *pEsp);
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10(); /* return type ? */

    EST_DATA *m_pEst;     /* 0x100 */
    cNode *m_pNode;       /* 0x104 the parts of m_pObj it follows */
    cObj *m_pObj;         /* 0x108 */
    cObj *m_pOwner;       /* 0x10C with m_OwnerId for KillEffect */
    int m_OwnerId;        /* 0x110 */
    int m_Flag;           /* 0x114 */
    int m_ParamFlag;      /* 0x118 tagEFF_PARAM::m_Flag */
    f32 m_Speed[3];       /* 0x11C */
    f32 m_RotSpeed[3];    /* 0x128 */
    f32 m_Accel[3];       /* 0x134 GUESS */
    f32 field_0x140;      /* 0x140 */
    f32 field_0x144;      /* 0x144 */
    f32 field_0x148;      /* 0x148 */
    f32 m_TransSpeed[3];  /* 0x14C */
    int field_0x158;      /* 0x158 ? */
    int field_0x15c;      /* 0x15C ? */
    int field_0x160;      /* 0x160 ? */
    f32 field_0x164;      /* 0x164 */
    f32 field_0x168;      /* 0x168 */
    f32 field_0x16c;      /* 0x16C */
    f32 field_0x170;      /* 0x170 */
    f32 field_0x174;      /* 0x174 */
    f32 m_Gravity;        /* 0x178 */
    f32 field_0x17c;      /* 0x17C */
    f32 m_Timer;          /* 0x180 */
    u16 field_0x184;      /* 0x184 ? */
    s16 m_StartFrame;     /* 0x186 first m_Timer with a new effect */
    s16 field_0x188;      /* 0x188 */
    s16 m_DetachCnt;      /* 0x18A */
    s16 m_DataType;       /* 0x18C eEffDataType */
    u16 m_EffId;          /* 0x18E eEffId */
    u8 field_0x190;       /* 0x190 ? */
    u8 field_0x191[0xF];  /* 0x191 */
    tagEFF_PARAM m_Param; /* 0x1A0 handed to each effect it makes */
    int m_RandSeed;       /* 0x220 */
    u16 m_EndFrame;       /* 0x224 0: no end */
    u8 field_0x226[0x2];  /* 0x226 */
    f32 m_FrameCnt;       /* 0x228 */
    f32 field_0x22c;      /* 0x22C */
    u8 field_0x230;       /* 0x230 ? */
    /* size 0x240 or more */
};

class espEmitter02 : public espEmitter
{
public:
    espEmitter02();
    virtual ~espEmitter02();
    virtual void vfunc_04();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10(); /* return type ? */
    virtual int vfunc_03();

    f32 field_0x240;     /* 0x240 */
    f32 field_0x244;     /* 0x244 */
    f32 field_0x248;     /* 0x248 */
    f32 field_0x24c;     /* 0x24C */
    f32 field_0x250;     /* 0x250 ? */
    u8 field_0x254;      /* 0x254 */
    u8 field_0x255[0xB]; /* 0x255 */
    /* size 0x260 or more */
};

class espEmitter03 : public espEmitter
{
public:
    espEmitter03();
    virtual ~espEmitter03();
    virtual int vfunc_03();
    virtual void vfunc_04();

    int field_0x240; /* 0x240 */
    int field_0x244; /* 0x244 */
    int field_0x248; /* 0x248 */
    int field_0x24c; /* 0x24C */
    /* size 0x250 or more */
};

class espEmitter01 : public espEmitter
{
public:
    espEmitter01();
    virtual ~espEmitter01();
    virtual void vfunc_06(espBase *pEsp);
    /* size 0x240 or more */
};

class espFF : public espBase
{
public:
    virtual ~espFF();
    virtual void vfunc_04();
    /* size 0x2B0 or more */
};

extern int g_iEmitterNum[76]; /* 0x3C3BC0 ? */

void InitEmitterWork();
void MoveEmitter();
void EmitterAllKill();
void KillEventEmitter();

#endif
