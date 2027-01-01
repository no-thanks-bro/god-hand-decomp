#ifndef CPARTS_H
#define CPARTS_H

#include "types.h"
#include "Quaternion.h"
#include "vec.h"

/* An angle that changes with the time: the two keys around the present frame. GUESS: the names of this type and of its members */
struct MOTION_CURVE {
    u8 m_Type;           /* 0x00 MOTION_TRACK::m_Type; 0: always m_From */
    const void *m_pHead; /* 0x04 the scales of the numbers */
    const void *m_pKey;  /* 0x08 the key behind the present frame */
    u16 m_FrameFrom;     /* 0x0C */
    u16 m_FrameTo;       /* 0x0E */
    f32 m_From;          /* 0x10 */
    f32 m_To;            /* 0x14 */
    f32 m_SpeedFrom;     /* 0x18 how fast it changes at the key */
    f32 m_SpeedTo;       /* 0x1C */
    /* size 0x20 */
};

/* one joint of a model: its place against its parent, and its matrix */
class cParts {
public:
    /* the numbers of the bits in m_PartsFlag */
    enum {
        PARTS_NO_MOTION = 0,     /* the motion leaves it out */
        PARTS_NO_CALC_LOCAL = 3, /* cModel::calcParts leaves m_LocalMtx as it is */
        PARTS_NO_CALC_WORLD = 4, /* the same for m_Mtx */
        PARTS_MOVED = 7,         /* the motion has a number for it */
        PARTS_NO_MOTION_ROT = 8, /* the motion leaves m_Rot as it is */
        PARTS_NO_MOTION_POS = 9,
        PARTS_NO_MOTION_SCALE = 10,
        PARTS_TURN_Y = 11,       /* m_Mtx is turned by m_TurnY around the vertical axis */
        PARTS_IK_OFF = 12,       /* IK leaves the chain out. GUESS: the names of all with IK */
        PARTS_IK = 13,           /* the first part of a chain that IK bends */
        PARTS_IK_PLACE = 14,     /* the chain ends in a hand with a turn of its own */
        PARTS_RESET_ROT = 15,    /* without a number in the motion m_Rot becomes 0; IK_LOCAL comes with it */
        PARTS_IK_LOCAL = 21,     /* IK: the place counts from the model */
        PARTS_IK_ON = 22,        /* IK works in this frame */
        PARTS_NO_BLEND = 20,     /* m_BlendMtx does not count */
        PARTS_CAMERA_EYE = 24,   /* of a camera: a mirrored motion does not turn it. GUESS: the names of this one and the next */
        PARTS_CAMERA_TARGET = 25,
        PARTS_NO_MIRROR = 23     /* m_pLinked is not used for a mirrored motion */
    };

    /* values of m_PartsFlag: the axis that the bone lies on. GUESS: the names */
    enum {
        PARTS_LINE_X = 0x30000,
        PARTS_LINE_Y = 0x50000,
        PARTS_LINE_Z = 0x90000,
        PARTS_LINE_MASK = 0xF0000
    };

    cParts();
    virtual ~cParts();
    void setRotationOrder(u8 order);
    void calcLocalMtx();
    void getSkinMtx(cMatrix &mtx) const; /* from the pose of the data file to the present one */
    void calcWorldMtx(u32 modelFlag); /* m_Mtx from m_LocalMtx and the matrix of the parent */
    /* GUESS: the name; the translation of m_Mtx */
    cVec getWorldTranslation() const { return cVec(m_Mtx.m[3][0], m_Mtx.m[3][1], m_Mtx.m[3][2]); }
    /* GUESS: the name; the translation of m_LocalMtx */
    cVec getLocalTranslation() const { return cVec(m_LocalMtx.m[3][0], m_LocalMtx.m[3][1], m_LocalMtx.m[3][2]); }
    void setRot(const cVec &rot) { m_Rot = rot; } /* GUESS: the name */

    cMatrix m_LocalMtx;     /* 0x000 against the parent */
    cMatrix m_BlendMtx;     /* 0x040 m_LocalMtx at the start of a change of motion, cModel::m_BlendRate */
    cMatrix m_Mtx;          /* 0x080 */
    cVec m_InvBasePos;      /* 0x0C0 translation of the inverse of m_Mtx in the pose of the data file */
    cVec *m_pLocalPos;      /* 0x0D0 the translation of m_LocalMtx */
    cVec m_JointPos;        /* 0x0E0 the place that the model gives it */
    cVec *m_pPos;           /* 0x0F0 the translation of m_Mtx */
    cVec m_Rot;             /* 0x100 */
    cVec m_Scale;           /* 0x110 */
    cVec m_WorldScale;      /* 0x120 m_Scale multiplied with that of all parents */
    cVec m_RotAdd;          /* 0x130 added to m_Rot */
    u8 m_RotOrder;          /* 0x140 */
    cParts *m_pNext;        /* 0x144 */
    cParts *m_pParentParts; /* 0x148 the root is the model itself */
    cParts *m_pLinked;      /* 0x14C GUESS: the name; another part of the same model, may be 0. An effect with tagEFF_PARAM::FLAG_LINKED_PARTS goes to it */
    f32 m_TurnY;            /* 0x150 PARTS_TURN_Y */
    u32 m_PartsFlag;        /* 0x154 */
    /* for IK. GUESS: the names of these */
    f32 m_Length;               /* 0x158 to the next part */
    Quaternion m_BoneRot;       /* 0x160 from the direction of the bone back to that of the part */
    u8 field_0x170[0x30];       /* 0x170 */
    cVec m_JointAxis;           /* 0x1A0 the joint turns around it */
    f32 m_FootLift;             /* 0x1B0 how far the ground lifts the foot */
    MOTION_CURVE m_RotCurve[3]; /* 0x1B4 for m_Rot */
    /* 0x214: virtual table */
    /* size 0x220 */
};

/* The memory for the parts of all models. GUESS: the names */
void releasePartsPool();
void initPartsPool(u32 num);
cParts *newParts(); /* 0: none is left */
void deleteParts(cParts *pParts);

#endif
