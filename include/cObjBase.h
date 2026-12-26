#ifndef COBJBASE_H
#define COBJBASE_H

#include "packet.h"
#include "types.h"
#include "IK.h"
#include "cObj.h"
#include "vec.h"

struct SEQ_DATA_HEADER_1;
struct _COBJBASE_SHADOWDATA;

/* the packets of a shadow; an object has two, one for each of the two pictures */
struct GP_KAGE_WORK {
    enum {
        QUAD_NUM = 12
    };
    struct VTX {
        PACKET_REG st;
        PACKET_REG xyz;
    };
    struct QUAD {
        PACKET_REG rgbaq;
        VTX vtx[4];
    };

    PACKET_HEAD head;    /* 0x000 */
    PACKET_REG alpha;    /* 0x020 */
    PACKET_REG test;     /* 0x030 */
    PACKET_REG clamp;    /* 0x040 */
    PACKET_REG zbuf;     /* 0x050 the shadow does not change the depth */
    PACKET_REG tex0;     /* 0x060 */
    PACKET_REG tex1;     /* 0x070 */
    QUAD quad[QUAD_NUM]; /* 0x080 */
    PACKET_REG zbufEnd;  /* 0x740 */
};

/* the shadow of a man: which parts throw it */
extern _COBJBASE_SHADOWDATA HUMAN_SHADOWLIST[];
extern _COBJBASE_SHADOWDATA PlShadowList[]; /* that of pl03. GUESS: the name */

class cObjBase : public cObj {
public:
    cObjBase();
    virtual ~cObjBase();
    virtual void R0_scenario();
    void KageInit(GP_KAGE_WORK *work, _COBJBASE_SHADOWDATA *data);
    void KageDraw();
    void addNullSpeed(f32);
    void addNullSpeed_Rotation(f32);
    void addNullSpeedDir(f32 angY, f32 rate); /* moves it by field_0x330, turned to the direction angY */
    void SetSeqEffect();

    cVec field_0x310;                    /* 0x310 */
    cVec field_0x320;                    /* 0x320 */
    cVec field_0x330;                    /* 0x330 */
    u8 field_0x340[0x10];                /* 0x340: a Quaternion */
    f32 field_0x350[4];                  /* 0x350 */
    cVec field_0x360;                    /* 0x360 */
    cVec field_0x370;                    /* 0x370 */
    cVec field_0x380;                    /* 0x380 */
    cVec field_0x390;                    /* 0x390 */
    u16 field_0x3a0;                     /* 0x3A0 ? */
    u16 field_0x3a2;                     /* 0x3A2 ? */
    u16 field_0x3a4;                     /* 0x3A4 ? */
    f32 field_0x3a8;                     /* 0x3A8 */
    u16 field_0x3ac;                     /* 0x3AC */
    u16 field_0x3ae;                     /* 0x3AE */
    u8 field_0x3b0;                      /* 0x3B0 */
    u8 field_0x3b1;                      /* 0x3B1 */
    int field_0x3b4;                     /* 0x3B4 */
    u8 field_0x3b8;                      /* 0x3B8 */
    u8 field_0x3b9[0x5F];                /* 0x3B9 */
    SEQ_DATA_HEADER_1 *field_0x418;      /* 0x418 ? */
    f32 field_0x41c;                     /* 0x41C ? */
    u8 field_0x420;                      /* 0x420 */
    int field_0x424;                     /* 0x424 ? */
    void *field_0x428;                   /* 0x428 */
    SEQ_DATA_HEADER_1 *field_0x42c;      /* 0x42C */
    f32 field_0x430;                     /* 0x430 */
    u16 field_0x434;                     /* 0x434 */
    u8 field_0x436;                      /* 0x436 */
    f32 field_0x438;                     /* 0x438 */
    f32 field_0x43c;                     /* 0x43C */
    f32 field_0x440;                     /* 0x440 */
    f32 field_0x444;                     /* 0x444 */
    IK m_IK;                             /* 0x448 */
    _COBJBASE_SHADOWDATA *m_pShadowData; /* 0x44C */
    GP_KAGE_WORK *m_pKageWork;           /* 0x450: two of them */
    u8 field_0x454[0xC];                 /* 0x454 */
    cVec field_0x460;                    /* 0x460 */
    u8 field_0x470[0x4];                 /* 0x470 */
    int m_FloorAttr;                     /* 0x474 GUESS: the kind of the ground on which it stands, 0 = none */
    u8 field_0x478[0x8];                 /* 0x478 */
    cVec field_0x480;                    /* 0x480 */
    cVec m_PosOld;                       /* 0x490 GUESS: cGameObj::setPos sets it together with *m_pPos */
    int field_0x4a0;                     /* 0x4A0 */
    int field_0x4a4;                     /* 0x4A4 */
    int field_0x4a8;                     /* 0x4A8 */
    const char *m_pClassName;            /* 0x4AC */
    int field_0x4b0;                     /* 0x4B0 */
    int field_0x4b4;                     /* 0x4B4 */
    u8 field_0x4b8[0x8];                 /* 0x4B8 */
    cVec field_0x4c0;                    /* 0x4C0 */
    /* size 0x4D0 */
};

#endif
