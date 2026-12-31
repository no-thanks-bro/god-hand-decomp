#ifndef COBJBASE_H
#define COBJBASE_H

#include "packet.h"
#include "types.h"
#include "IK.h"
#include "Quaternion.h"
#include "cObj.h"
#include "vec.h"

struct SEQ_DATA_HEADER_1;

/* one part of an object that throws a shadow. GUESS: the names of the members */
struct _COBJBASE_SHADOWDATA {
    enum {
        PARTS_END = 0xFF
    };

    f32 m_Size;    /* 0x0 */
    u8 m_PartsNo;  /* 0x4 PARTS_END: the list ends here */
    u8 m_Num;      /* 0x5 so many pictures up to the next part */
    u8 m_Alpha;    /* 0x6 */
    u8 field_0x7;  /* 0x7 */
};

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
extern _COBJBASE_SHADOWDATA Em64ShadowList[]; /* that of cEm00 of the kind 0x264. GUESS: the name */
extern _COBJBASE_SHADOWDATA Ol40ShadowList[]; /* that of cOl40. GUESS: the name */

/* an effect that the sequence of a motion starts or ends in this frame. GUESS: all names */
struct OBJ_SEQ_EFFECT {
    enum {
        FLAG_PARENT = 0x1, /* it belongs to the object */
        FLAG_4 = 0x4,      /* not while cObjBase::m_MotionEndCnt is set */
        FLAG_POS = 0x8,    /* only at the place of the object */
        FLAG_KILL = 0x80   /* it ends */
    };

    u8 m_DataType;    /* 0x0 eEffDataType */
    u8 m_Id;          /* 0x1 eEffId */
    u8 field_0x2[2];  /* 0x2 */
    int m_No;         /* 0x4 */
    u8 m_PartsNo;     /* 0x8 0xFF: none */
    u8 m_Flag;        /* 0x9 FLAG_... */
    u8 field_0xa[2];  /* 0xA */
    /* size 0xC */
};

void Gp_init_kage(GP_KAGE_WORK *p);
/* GUESS: the names of these two; one picture of the shadow, or none */
void setKageQuad(GP_KAGE_WORK::QUAD *pQuad, const cVec &pos, const Quaternion &rot, u8 alpha, f32 size);
void clearKageQuad(GP_KAGE_WORK::QUAD *pQuad);

class cObjBase : public cObj {
public:
    /* values of m_Rno1 in R0_scenario: the motion of m_Rno2 0 to 2 is started, played to its end, held */
    enum {
        SCENARIO_NONE,
        SCENARIO_MOTION,          /* it stays where it is */
        SCENARIO_MOTION_TURN,     /* it walks and turns to m_ScenarioPos */
        SCENARIO_MOTION_MOVE,     /* it walks */
        SCENARIO_MOTION_MOVE_ROT, /* it walks and turns as the motion says */
        SCENARIO_MOTION_FIX       /* place and angles are those of the motion */
    };

    enum { /* m_MotionMode, how a motion is played. GUESS: the names */
        MOTION_STOP = 0x1,          /* it stays in its frame */
        MOTION_MIRROR = 0x2,        /* left and right are exchanged */
        MOTION_BACK = 0x4,          /* from its end to its start */
        MOTION_NO_LOOP = 0x8,       /* it stays at its end */
        MOTION_PARTS_MOVE = 0x10,   /* the way moves the first part, not the object */
        MOTION_NO_SEQ_SPEED = 0x20, /* the speeds of the sequence do not count */
        MOTION_NO_START_MOVE = 0x40 /* the way from 0 to the first frame does not count */
    };
    enum { /* m_BaseFlag. GUESS: the names */
        BASE_NO_LIGHT_AREA = 0x10000000, /* its light is always that of area 0 */
        BASE_SHADOW_PARTS = 0x20000000,  /* its shadow has all parts also when it is far away */
        BASE_SHADOW_PL = 0x40000000,     /* its shadow is that of pl03; nothing asks for it */
        BASE_NO_SHADOW = 0x80000000
    };
    enum { /* m_SeqStop. GUESS: the name */
        SEQ_STOP_EFFECT = 0x1
    };

    cObjBase();
    virtual ~cObjBase();
    virtual void R0_scenario();
    void R1_motion();
    void R1_motionTurn();
    void R1_motionMove();
    void R1_motionMoveRot();
    void R1_motionFix();
    void KageInit(GP_KAGE_WORK *work, _COBJBASE_SHADOWDATA *data);
    void KageDraw();
    void addNullSpeed(f32);
    void addNullSpeed_Rotation(f32);
    void addNullSpeedDir(f32 angY, f32 rate); /* moves it by m_MotionPosDiff, turned to the direction angY */
    void SetSeqEffect();
    int setupFileModel(int no); /* GUESS: the name; the game does not have it any more */

    cVec m_MotionPos;                    /* 0x310: the way of the motion now */
    cVec m_MotionPosOld;                 /* 0x320: in the frame before */
    cVec m_MotionPosDiff;                /* 0x330: what it moves in this frame, turned by m_MotionRot */
    Quaternion m_MotionRot;              /* 0x340: its three angles; w does not count */
    Quaternion m_MotionRotOld;           /* 0x350: in the frame before */
    cVec m_MotionRotDiff;                /* 0x360: what it turns in this frame */
    cVec m_MotionScale;                  /* 0x370: its size */
    cVec m_MotionScaleOld;               /* 0x380: in the frame before */
    cVec m_MotionScaleDiff;              /* 0x390 */
    u16 m_SeqSeNo;                       /* 0x3A0: the last sound of the sequence */
    u16 m_SeqSeBlk;                      /* 0x3A2: its block, bits 0x30 belong to the number */
    u16 m_SeqSeRandNum;                  /* 0x3A4: one of so many from m_SeqSeNo on, 0 = only this one */
    f32 m_SeqSpeedOld;                   /* 0x3A8: m_SeqSpeed of the frame before */
    u16 m_SeqFlag;                       /* 0x3AC: what the sequence marks in this frame, SEQ_... of the class */
    u16 m_SeqEffNum;                     /* 0x3AE: so many of m_SeqEff are used */
    OBJ_SEQ_EFFECT m_SeqEff[8];          /* 0x3B0 GUESS: how many; m_SeqEffNum of them are used */
    u8 m_SeqEffState[0x8];               /* 0x410: 0x80: this one is started */
    SEQ_DATA_HEADER_1 *m_pSeqSpd;        /* 0x418: the speeds of the sequence (SEQ_SPD_DATA) */
    f32 m_SeqFrame;                      /* 0x41C: the frame that the sequence did last */
    u8 m_SeqStop;                        /* 0x420: SEQ_STOP_EFFECT: the sequence starts no effects */
    int m_SeqSeBase;                     /* 0x424: SetSeqSEBase */
    void *m_pMotionData;                 /* 0x428: MOTION_DATA */
    SEQ_DATA_HEADER_1 *m_pSeq;           /* 0x42C: its sequence: speeds, sounds, marks, effects; 0 = none */
    f32 m_MotionFrame;                   /* 0x430: where it is */
    u16 m_MotionMode;                    /* 0x434: MOTION_... */
    u8 m_MotionEndCnt;                   /* 0x436: so often it has ended */
    f32 m_MotionBlend;                   /* 0x438: frames until only the new motion counts */
    f32 m_MotionBlendMax;                /* 0x43C: the same at the start */
    f32 m_SeqSpeed;                      /* 0x440: the speed that the sequence gives for this frame, 1 = as usual */
    f32 m_MotionStep;                    /* 0x444: frames in a frame, SetMotionStep */
    IK m_IK;                             /* 0x448 */
    _COBJBASE_SHADOWDATA *m_pShadowData; /* 0x44C */
    GP_KAGE_WORK *m_pKageWork;           /* 0x450: two of them */
    u8 field_0x454[0xC];                 /* 0x454 */
    cVec m_KageNormal;                   /* 0x460: the ground under the simple shadow */
    f32 m_KageY;                         /* 0x470: the height of the simple shadow */
    int m_FloorAttr;                     /* 0x474 GUESS: the kind of the ground on which it stands, 0 = none */
    u8 field_0x478[0x8];                 /* 0x478 */
    cVec m_GroundNormal;                 /* 0x480: of the ground on which it stands */
    cVec m_PosOld;                       /* 0x490 GUESS: cGameObj::setPos sets it together with *m_pPos */
    int field_0x4a0;                     /* 0x4A0 */
    int field_0x4a4;                     /* 0x4A4 */
    int m_BaseFlag;                      /* 0x4A8: BASE_... GUESS: the name */
    const char *m_pClassName;            /* 0x4AC */
    int field_0x4b0;                     /* 0x4B0 */
    int field_0x4b4;                     /* 0x4B4 */
    f32 m_ScenarioTurn;                  /* 0x4B8 how fast it turns to m_ScenarioPos */
    u8 field_0x4bc[0x4];                 /* 0x4BC */
    cVec m_ScenarioPos;                  /* 0x4C0 */
    /* size 0x4D0 */
};

#endif
