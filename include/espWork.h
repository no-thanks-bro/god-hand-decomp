#ifndef ESPWORK_H
#define ESPWORK_H

#include "types.h"
#include "cNode.h"
#include "cObj.h"
#include "Sys.h"
#include "bit.h"
#include "espSys.h"
#include "libvu0.h"
#include "packet.h"
#include "vec.h"

/* One effect of the effect data. The rest of it is read by the class of the effect. */
struct EST_DATA
{
    enum eFlag2
    {
        FLAG2_1000 = 0x1000,          /* GUESS: also the alpha of the picture is drawn */
        FLAG2_OWN_SPEED = 0x2000,     /* espSys::m_SpeedRate does not count */
        FLAG2_SUB_TIM2 = 0x8000000,   /* the second picture has its own texture, m_Tim2SubNo */
        FLAG2_SUB_ALPHA = 0x10000000, /* its alpha does not depend on the first one */
        FLAG2_SUB_COLOR = 0x20000000, /* its colour does not depend on the first one */
        FLAG2_SUB_BEHIND = 0x40000000, /* it is drawn before the first one */
        FLAG2_SUB = 0x80000000        /* there is a second picture around the first one, for example a glow */
    };

    int m_Flag;              /* 0x000 */
    int m_Flag2;             /* 0x004 */
    f32 field_0x08;          /* 0x008 */
    u8 field_0x0c[0x4];      /* 0x00C */
    f32 field_0x10;          /* 0x010 */
    f32 field_0x14;          /* 0x014 */
    u8 field_0x18[0x64];     /* 0x018 */
    f32 m_Trans[3];          /* 0x07C */
    u8 field_0x88[0x36];     /* 0x088 */
    s8 m_PartsNo;            /* 0x0BE -1: the object itself, -4: no parent */
    u8 field_0xbf[0x69];     /* 0x0BF */
    u8 m_EmitterId;          /* 0x128 */
    u8 field_0x129;          /* 0x129 */
    u8 field_0x12a;          /* 0x12A */
    u8 field_0x12b;          /* 0x12B */
    u8 field_0x12c;          /* 0x12C */
    u8 field_0x12d;          /* 0x12D */
    u8 m_Tim2No;             /* 0x12E */
    u8 field_0x12f[0x4];     /* 0x12F */
    u8 m_EspId;              /* 0x133 eEspId */
    u8 field_0x134[0x2];     /* 0x134 */
    u8 m_Group;              /* 0x136 */
    u8 field_0x137[0x5];     /* 0x137 */
    f32 m_ParamF[12];        /* 0x13C the parameters: what they mean is up to the class of the effect */
    int m_ParamI[8];         /* 0x16C */
    s8 m_ParamB[16];         /* 0x18C some classes read them as u8 */
    u8 field_0x19c[0xF0];    /* 0x19C */
    s16 m_Tim2Type;          /* 0x28C eEffDataType */
    u8 m_IsSameRand;         /* 0x28E */
    u8 field_0x28f[0x5];     /* 0x28F */
    u8 m_SubFlick;           /* 0x294 how much the size of the second picture changes */
    u8 m_SubFlickSpeed;      /* 0x295 0: not at all */
    u8 m_SubBlendId;         /* 0x296 m_BlendId of the second picture */
    u8 m_Tim2SubNo;          /* 0x297 */
    u8 m_SubColor[4];        /* 0x298 its colour and alpha; alpha 0 stands for 255 */
    f32 m_SubScale;          /* 0x29C so much larger it is, in twentieths */
    u32 m_EventObjId;        /* 0x2A0 for getEventObjPtr */
    u8 field_0x2a4[0x4C];    /* 0x2A4 */
    /* size 0x2F0 */
};

enum eEspId
{
    eEspId_0
};

class cObj;
struct tagEFF_PARAM;
struct PACKET_REG;
struct ESP_CONTROL;

/* With this the owner of an effect changes it while it is there. GUESS: all names */
struct ESP_CONTROL
{
    int isValid(); /* 1: m_Magic is right */

    u32 m_Magic;         /* 0x00 0xCDCDCDCD */
    f32 m_Scale;         /* 0x04 only with bit 0 of m_Flag */
    f32 m_Alpha;         /* 0x08 only with bit 1 of m_Flag */
    cObj *m_pObj;        /* 0x0C */
    int m_Flag;          /* 0x10 */
};

class espWork : public cNode
{
public:
    espWork();
    virtual ~espWork();
    virtual int setup(tagEFF_PARAM *pParam); /* 0: it is not made */
    virtual void Move();
    virtual void update();
    virtual void Trans();
    virtual void vanish(int frame); /* gets fainter and is gone after so many frames */
    virtual void setEndFrame(int frame, int mode);
    void kill();
    /* size 0x100 */
};

class espBase : public espWork
{
public:
    enum eFlag
    {
        FLAG_LOOP_PAT = 0x400,     /* m_PatNo begins again at 0 */
        FLAG_STAY_PAT = 0x800,     /* m_PatNo stays at the last one */
        FLAG_DETACHED = 0x8000,    /* has left its parent */
        FLAG_STOP = 0x10000,       /* does not move */
        FLAG_HIDE = 0x800000,      /* is not drawn */
        FLAG_DEPTH = 0x1000000,    /* GUESS: a strip without it lies in front of everything */
        FLAG_FLIP_T = 0x8000000,   /* the picture of a strip lies the other way round */
        FLAG_FLIP_S = 0x10000000,
        FLAG_FACE_CAMERA = 0x20000000,  /* with the two below: always faces the camera. GUESS: the names of this one and the last one */
        FLAG_KEEP_ROT = 0x40000000,     /* keeps its own rotation when it leaves its parent */
        FLAG_CAMERA_ROT = (int)0x80000000 /* turns with the camera */
    };

    enum
    {
        FLAG_OWN_ALPHA = 7,    /* does not fade with its object */
        FLAG_NO_SPEED_RATE = 8 /* number of a bit in m_Flag: moves with espSys::m_SpeedRate, see scaleSpeed */
    };

    espBase();
    virtual ~espBase();
    virtual void Move();
    virtual int setup(tagEFF_PARAM *pParam); /* 0: it is not made */
    virtual void update();
    virtual void Trans();
    virtual void vanish(int frame); /* gets fainter and is gone after so many frames */
    virtual void setEndFrame(int frame, int mode);
    virtual void vfunc_08();
    virtual int stepPattern(); /* 1: it has ended */
    virtual void leaveParent(); /* return type ? */
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void draw(); /* return type ? */

    int calcCorner(sceVu0IVECTOR *pCorner);     /* the four corners on the screen and g_EspCornerQ; returns the depth, below 0: not to be seen. GUESS: the names of both */
    int calcCornerFlat(sceVu0IVECTOR *pCorner); /* the same without the camera: m_Pos is a place on the screen */
    void addOt(int z, void *pPacket, int unknown); /* puts a packet into the drawing list. GUESS: the name */
    void addOt(int z, void *pPacket, int unknown, int unknown2, int unknown3); /* the same for a picture that changes what is drawn so far */
    void setAlphaReg(PACKET_REG *pReg);            /* by m_BlendId */
    int stepVanish(); /* 1: it is gone now */
    void killOf(cObj *pOwner, int ownerId);
    /* GUESS: the names of both */
    bool isControlled() {
        if (m_pControl) {
            if (!(m_pControl->m_pObj->m_ModelFlag & 0x80000000)) {
                if (m_pControl->isValid() == 1) {
                    return true;
                }
            } else {
                m_pControl = 0;
            }
        }
        return false;
    }
    bool isFlag(int no) { return bitTest(m_Flag, no); } /* GUESS: the name */
    int checkFlag(int flag) { return m_Flag & flag; } /* flag: a value of eFlag. GUESS: the name */
    /* a speed in the units of the usual speed -> the one of this frame. GUESS: the name */
    void scaleSpeed(cVec &speed) {
        if ((!(m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) && isFlag(FLAG_NO_SPEED_RATE)) || bitCkTop(Sys.m_Flag5e4, cSys::FLAG5E4_SLOW)) {
            sceVu0ScaleVector(speed, (const cVec &)speed, EspSys.m_SpeedRate * Sys.m_SpeedRate);
        }
    }
    f32 getFadeRate() {
        f32 rate = 1.0f;
        if (m_VanishFrame) {
            rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
        }
        if (isControlled() == 1 && (m_pControl->m_Flag >> 1) & 1) {
            rate *= m_pControl->m_Alpha;
        }
        return rate;
    }

    u8 field_0x100[0x1];  /* 0x100 */
    s8 field_0x101;       /* 0x101 */
    u8 m_EspId;           /* 0x102 eEspId */
    s8 m_DetachFrame;     /* 0x103 at this m_PatNo it leaves its parent, below 0: never */
    int m_ParamFlag;      /* 0x104 tagEFF_PARAM::m_Flag */
    cObj *m_pOwner;       /* 0x108 with m_OwnerId for KillEffect */
    int m_OwnerId;        /* 0x10C */
    EST_DATA *m_pEst;     /* 0x110 */
    cObj *m_pObj;         /* 0x114 the object it belongs to, may be 0 */
    void *m_pTim2;        /* 0x118 */
    int m_Flag;           /* 0x11C */
    ESP_CONTROL *m_pControl; /* 0x120 may be 0 */
    f32 m_Pos[3];         /* 0x124 */
    f32 field_0x130;      /* 0x130 */
    f32 m_Speed[3];       /* 0x134 added to m_Pos in each frame */
    u8 field_0x140;       /* 0x140 ? */
    u8 field_0x141;       /* 0x141 */
    u8 field_0x142[0x2];  /* 0x142 */
    f32 field_0x144;      /* 0x144 ? */
    f32 field_0x148;      /* 0x148 ? */
    f32 field_0x14c;      /* 0x14C ? */
    f32 field_0x150;      /* 0x150 ? */
    f32 field_0x154;      /* 0x154 ? */
    f32 field_0x158;      /* 0x158 ? */
    f32 field_0x15c;      /* 0x15C ? */
    s16 field_0x160;      /* 0x160 ? */
    s16 field_0x162;      /* 0x162 ? */
    u16 field_0x164;      /* 0x164 ? */
    u16 field_0x166;      /* 0x166 ? */
    u8 field_0x168[0x10]; /* 0x168 */
    f32 field_0x178;      /* 0x178 */
    f32 field_0x17c;      /* 0x17C */
    f32 field_0x180;      /* 0x180 */
    u8 field_0x184[0x1];  /* 0x184 */
    u8 field_0x185;       /* 0x185 ? */
    u8 field_0x186;       /* 0x186 ? */
    u8 field_0x187;       /* 0x187 ? */
    ESP_COLOR m_Color;    /* 0x188 */
    f32 field_0x198;      /* 0x198 ? */
    f32 field_0x19c;      /* 0x19C ? */
    f32 field_0x1a0;      /* 0x1A0 ? */
    f32 field_0x1a4;      /* 0x1A4 ? */
    f32 field_0x1a8;      /* 0x1A8 ? */
    f32 field_0x1ac;      /* 0x1AC ? */
    f32 field_0x1b0;      /* 0x1B0 ? */
    f32 field_0x1b4;      /* 0x1B4 ? */
    f32 field_0x1b8;      /* 0x1B8 ? */
    f32 field_0x1bc;      /* 0x1BC ? */
    f32 field_0x1c0;      /* 0x1C0 ? */
    f32 field_0x1c4;      /* 0x1C4 ? */
    f32 field_0x1c8;      /* 0x1C8 ? */
    f32 field_0x1cc;      /* 0x1CC ? */
    f32 field_0x1d0;      /* 0x1D0 ? */
    f32 field_0x1d4;      /* 0x1D4 ? */
    u8 field_0x1d8[0x20]; /* 0x1D8 */
    f32 field_0x1f8[4];   /* 0x1F8 1 at first, like m_Color */
    f32 field_0x208;      /* 0x208 ? */
    u8 field_0x20c;       /* 0x20C ? */
    u8 field_0x20d;       /* 0x20D ? */
    u8 field_0x20e;       /* 0x20E ? */
    u8 field_0x20f;       /* 0x20F ? */
    cVec field_0x210;     /* 0x210 ? */
    u32 m_RandSeed;       /* 0x220 */
    u16 m_Frame;          /* 0x224 whole part of m_FrameCnt */
    u8 field_0x226[0x2];  /* 0x226 */
    f32 m_FrameCnt;       /* 0x228 */
    u16 m_EndFrame;       /* 0x22C 0: no end */
    s16 m_PatNo;          /* 0x22E picture that is shown, whole part of m_PatCnt */
    s16 m_OldPatNo;       /* 0x230 */
    u8 field_0x232[0x2];  /* 0x232 */
    f32 m_PatCnt;         /* 0x234 */
    s16 m_PatNum;         /* 0x238 0 or less: no end */
    s16 m_DataType;       /* 0x23A eEffDataType */
    u16 m_EffId;          /* 0x23C eEffId */
    u8 field_0x23e;       /* 0x23E ? */
    s8 field_0x23f;       /* 0x23F */
    f32 field_0x240;      /* 0x240 */
    s8 m_PatPicNo;        /* 0x244 number of the picture in the texture */
    u8 m_PatCols;         /* 0x245 pictures beside each other in the texture */
    u8 m_PatRows;         /* 0x246 pictures below each other */
    u8 m_BlendId;         /* 0x247 how it is mixed with the picture */
    u8 field_0x248[0x1];  /* 0x248 */
    s8 m_PointNum;        /* 0x249 points of a strip (espStrip) */
    u8 m_NearFade;        /* 0x24A nearer than this (in 2 units of the depth list) it is not drawn, 0: always */
    u8 m_FadeWidth;       /* 0x24B so far before m_NearFade and m_FarFade it gets fainter */
    u8 m_VanishFrame;     /* 0x24C 0: does not vanish */
    u8 m_VanishCnt;       /* 0x24D whole part of m_VanishTimer */
    u8 field_0x24e[0x2];  /* 0x24E */
    f32 m_VanishTimer;    /* 0x250 */
    f32 m_DepthOffset;    /* 0x254 so far behind its place it is drawn */
    f32 m_SubFlickAng;    /* 0x258 */
    void *m_pTim2Sub;     /* 0x25C */
    f32 field_0x260;      /* 0x260 ? */
    f32 field_0x264;      /* 0x264 ? */
    f32 field_0x268;      /* 0x268 ? */
    f32 field_0x26c;      /* 0x26C ? */
    f32 field_0x270;      /* 0x270 ? */
    u8 field_0x274[0x2];  /* 0x274 */
    u16 m_FarFade;        /* 0x276 farther than this it is not drawn, 0: always */
    u8 field_0x278[0x8];  /* 0x278 */
    cVec field_0x280;     /* 0x280 ? */
    int field_0x290;      /* 0x290 ? */
    int field_0x294;      /* 0x294 ? */
    int field_0x298;      /* 0x298 ? */
    u8 field_0x29c[0x4];  /* 0x29C */
    s8 field_0x2a0;       /* 0x2A0 */
    u8 field_0x2a1;       /* 0x2A1 ? */
    /* size 0x2B0 or more */
};

/* Is a place on the screen? The place 0, 0, 0 of a matrix, its depth goes to *pZ; 0: yes, -1: no. GUESS: the names of both */
int calcDepth(const cMatrix &mtx, int *pZ);
/* also: so much farther away (*pOffset) it is when it is moved by offset away from the camera; pos: the place in the world */
int calcDepthOffset(const cMatrix &mtx, const cVec &pos, f32 offset, int *pZ, f32 *pOffset);

extern int g_iObjCnt; /* 0x3C3BB8 ? */
extern u16 *g_pEspGifTag; /* 0x61B7A0 the open GIF tag of a packet, or 0. GUESS: the names of both */
extern f32 g_EspCornerQ[4]; /* 0x61B7A8 1 / w of the four corners */

void InitEspWork();
espWork *PullEsp(eEspId);
void PushEsp(espWork *);
bool isEspUsed(espWork *); /* false also when it is about to be removed. GUESS: the name */
void MoveEsp();
void TransEsp();
void KillEventEsp();
void EspAllKill();

/* GUESS: the name; a tag ends the packet of the one before it */
inline void closeGifTag() {
    if (g_pEspGifTag) {
        *g_pEspGifTag &= ~1;
    }
}

/* GUESS: the name; a parameter of EST_DATA that is 0 stands for the usual value */
inline f32 getParamOr(f32 param, f32 usual) {
    if (param == 0.0f) {
        return usual;
    }
    return param;
}

#endif
