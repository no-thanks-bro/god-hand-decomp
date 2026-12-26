#ifndef CPARTS_H
#define CPARTS_H

#include "types.h"
#include "vec.h"

/* one joint of a model: its place against its parent, and its matrix */
class cParts {
public:
    /* the numbers of the bits in m_PartsFlag */
    enum {
        PARTS_NO_CALC_LOCAL = 3, /* cModel::calcParts leaves m_LocalMtx as it is */
        PARTS_NO_CALC_WORLD = 4, /* the same for m_Mtx */
        PARTS_TURN_Y = 11,       /* m_Mtx is turned by m_TurnY around the vertical axis */
        PARTS_NO_BLEND = 20      /* m_BlendMtx does not count */
    };

    cParts();
    virtual ~cParts();
    void setRotationOrder(u8 order);
    void calcLocalMtx();
    void getSkinMtx(cMatrix &mtx) const; /* from the pose of the data file to the present one */
    void calcWorldMtx(u32 modelFlag); /* m_Mtx from m_LocalMtx and the matrix of the parent */
    /* GUESS: the name; the translation of m_Mtx */
    cVec getWorldTranslation() const { return cVec(m_Mtx.m[3][0], m_Mtx.m[3][1], m_Mtx.m[3][2]); }

    cMatrix m_LocalMtx;    /* 0x000: against the parent */
    cMatrix m_BlendMtx;    /* 0x040: m_LocalMtx at the start of a change of motion, cModel::m_BlendRate */
    cMatrix m_Mtx;         /* 0x080 */
    cVec m_InvBasePos;     /* 0x0C0: translation of the inverse of m_Mtx in the pose of the data file */
    cVec *m_pLocalPos;     /* 0x0D0: the translation of m_LocalMtx */
    cVec field_0xe0;       /* 0x0E0 */
    cVec *m_pPos;          /* 0x0F0: the translation of m_Mtx */
    cVec m_Rot;            /* 0x100 */
    cVec m_Scale;          /* 0x110 */
    cVec m_WorldScale;     /* 0x120: m_Scale multiplied with that of all parents */
    cVec m_RotAdd;         /* 0x130: added to m_Rot */
    u8 m_RotOrder;         /* 0x140 */
    cParts *m_pNext;       /* 0x144 */
    cParts *m_pParentParts; /* 0x148: the root is the model itself */
    cParts *m_pLinked;     /* 0x14C: GUESS: the name; another part of the same model, may be 0. An effect with tagEFF_PARAM::FLAG_LINKED_PARTS goes to it */
    f32 m_TurnY;           /* 0x150: PARTS_TURN_Y */
    u32 m_PartsFlag;       /* 0x154 */
    int field_0x158;       /* 0x158 */
    u8 field_0x15c[0x44];  /* 0x15C */
    cVec field_0x1a0;      /* 0x1A0 */
    u8 field_0x1b0[0x64];  /* 0x1B0 */
    /* 0x214: virtual table */
    /* size 0x220 */
};

/* The memory for the parts of all models. GUESS: the names */
void releasePartsPool();
void initPartsPool(u32 num);
cParts *newParts(); /* 0: none is left */
void deleteParts(cParts *pParts);

#endif
