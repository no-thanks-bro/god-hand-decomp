/* The shapes of a solid body. */
#ifndef CCOLLISIONSOLID_H
#define CCOLLISIONSOLID_H

#include "types.h"
#include "obb.h"
#include "vec.h"

class cCollisionSolid {
public:
    enum eType {
        TYPE_NONE,
        TYPE_SPHERE,
        TYPE_CAPSULE, /* GUESS: nothing makes one */
        TYPE_BOX
    };

    enum eFlag { /* the numbers of the bits in m_Flag */
        FLAG_ACTIVE,
        FLAG_HIT /* touches another one in this frame */
    };

    cCollisionSolid();
    virtual ~cCollisionSolid();
    virtual void draw(int color) = 0;
    virtual void update() = 0; /* its place in the world */

    cCollisionSolid *m_pNext; /* 0x00 */
    int m_Type;               /* 0x04 eType */
    u32 m_Flag;               /* 0x08 eFlag */
    cVec m_Min;               /* 0x10 the smallest and the largest corner */
    cVec m_Max;               /* 0x20 */
    /* 0x30: virtual table */
    /* size 0x40 */
};

class cCollisionSolidSphere : public cCollisionSolid {
public:
    cCollisionSolidSphere(const cMatrix &mtx, const cVec &offset, f32 radius);
    virtual ~cCollisionSolidSphere();
    virtual void draw(int color);
    virtual void update();

    const cMatrix *m_pMtx; /* 0x40 */
    cVec m_Offset;         /* 0x50 */
    cVec m_Pos;            /* 0x60 in the world */
    f32 m_Radius;          /* 0x70 */
    /* size 0x80 */
};

class cCollisionSolidCapsule : public cCollisionSolid {
public:
    virtual ~cCollisionSolidCapsule();
    virtual void draw(int color);
    virtual void update();
};

class cCollisionSolidBox : public cCollisionSolid {
public:
    enum {
        CORNER_NUM = 8
    };

    virtual ~cCollisionSolidBox();
    virtual void draw(int color);
    virtual void update();

    const cMatrix *m_pMtx;          /* 0x040 */
    cVec m_Offset;                  /* 0x050 */
    cVec m_Size;                    /* 0x060 */
    cVec m_Corner[CORNER_NUM];      /* 0x070 */
    cVec m_WorldCorner[CORNER_NUM]; /* 0x0F0 */
    f32 m_Radius;                   /* 0x170 around the center */
    cObb m_Obb;                     /* 0x180 in the world */
    /* size 0x1E0 */
};

#endif
