/* The shapes of a solid body. */
#ifndef CCOLLISIONSOLID_H
#define CCOLLISIONSOLID_H

#include "types.h"
#include "vec.h"

class cCollisionSolid {
public:
    enum eType {
        TYPE_SPHERE = 1
    };

    enum eFlag {
        FLAG_ACTIVE = 1,
        FLAG_HIT = 2 /* touches another one in this frame */
    };

    cCollisionSolid();
    virtual ~cCollisionSolid();
    virtual void vfunc_02(int color) = 0; /* draws it */
    virtual void vfunc_03() = 0;          /* its place in the world */

    cCollisionSolid *m_pNext; /* 0x00 */
    int m_Type;               /* 0x04 eType */
    int m_Flag;               /* 0x08 eFlag */
    cVec m_Min;               /* 0x10 the smallest and the largest corner */
    cVec m_Max;               /* 0x20 */
    /* 0x30: virtual table */
    /* size 0x40 */
};

class cCollisionSolidSphere : public cCollisionSolid {
public:
    cCollisionSolidSphere(const cMatrix &mtx, const cVec &offset, f32 radius);
    virtual void vfunc_02(int color);
    virtual void vfunc_03();

    const cMatrix *m_pMtx; /* 0x40 */
    cVec m_Offset;         /* 0x50 */
    cVec m_Pos;            /* 0x60 in the world */
    f32 m_Radius;          /* 0x70 */
    /* size 0x80 */
};

#endif
