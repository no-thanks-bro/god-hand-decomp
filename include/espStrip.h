#ifndef ESPSTRIP_H
#define ESPSTRIP_H

#include "types.h"
#include "espWork.h"

class cObjBase;

class espStrip : public espBase
{
public:
    virtual ~espStrip();
    virtual int vfunc_17(int, int num);
    virtual void vfunc_02();
    virtual void vfunc_05();

    int field_0x2b0;       /* 0x2B0 ? */
    int field_0x2b4;       /* 0x2B4 ? */
    int field_0x2b8;       /* 0x2B8 ? */
    cVec *m_pPoint;        /* 0x2BC */
    cVec *field_0x2c0;     /* 0x2C0 */
    void *m_pPacket[2];    /* 0x2C4 one for each frame buffer */
    void *m_pPacketSub[2]; /* 0x2CC with flag 8 of field_0x2e0 */
    f32 field_0x2d4;       /* 0x2D4 */
    f32 m_Scroll;          /* 0x2D8 0 to 1 */
    f32 m_ScrollSpeed;     /* 0x2DC */
    int field_0x2e0;       /* 0x2E0 */
    int field_0x2e4;       /* 0x2E4 */
    u8 field_0x2e8[0x8];   /* 0x2E8 */
    /* size 0x2F0 or more */
};

class esp09 : public espStrip
{
public:
    esp09();
    virtual ~esp09();
    virtual int vfunc_03(tagEFF_PARAM *pParam);
    virtual void vfunc_02();
    /* size 0x2F0 or more */
};

class esp15 : public espBase
{
public:
    virtual ~esp15();
    esp15();
    virtual int vfunc_03(tagEFF_PARAM *pParam);
    virtual void vfunc_02();
    virtual void vfunc_05();
    /* size 0x2B0 or more */
};

#endif
