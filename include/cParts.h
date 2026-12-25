#ifndef CPARTS_H
#define CPARTS_H

#include "types.h"
#include "vec.h"

/* one joint of a model: its place against its parent, and its matrix */
class cParts {
public:
    /* the numbers of the bits in m_PartsFlag */
    enum {
        PARTS_NO_CALC_LOCAL = 3, /* cModel::calcParts leaves field_0x00 as it is */
        PARTS_NO_CALC_WORLD = 4  /* the same for m_Mtx */
    };

    cParts();
    virtual ~cParts();
    void setRotationOrder(u8 order);
    void calcWorldMtx(u32 modelFlag); /* m_Mtx from field_0x00 and the matrix of the parent */

    cMatrix field_0x00;    /* 0x000 */
    u8 field_0x40[0x40];   /* 0x040 */
    cMatrix m_Mtx;         /* 0x080 */
    cVec field_0xc0;       /* 0x0C0 */
    cVec *field_0xd0;      /* 0x0D0: the translation of field_0x00 */
    cVec field_0xe0;       /* 0x0E0 */
    cVec *m_pPos;          /* 0x0F0: the translation of m_Mtx */
    cVec m_Rot;            /* 0x100 */
    cVec m_Scale;          /* 0x110 */
    cVec m_ScaleOld;       /* 0x120 GUESS: cModel::calcParts copies m_Scale to it */
    cVec field_0x130;      /* 0x130 */
    u8 m_RotOrder;         /* 0x140 */
    cParts *m_pNext;       /* 0x144 */
    int field_0x148;       /* 0x148 */
    int field_0x14c;       /* 0x14C */
    u8 field_0x150[0x4];   /* 0x150 */
    u32 m_PartsFlag;       /* 0x154 */
    int field_0x158;       /* 0x158 */
    u8 field_0x15c[0x44];  /* 0x15C */
    cVec field_0x1a0;      /* 0x1A0 */
    u8 field_0x1b0[0x64];  /* 0x1B0 */
    /* 0x214: virtual table */
    /* size 0x220 */
};

#endif
