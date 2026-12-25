#ifndef CSCRPIECE_H
#define CSCRPIECE_H

#include "types.h"
#include "vec.h"

/* One piece of a broken object while it flies away.
   GUESS: the names of this class and of its members; the game has none for them */
class cScrPiece {
public:
    cScrPiece() { setActive(0); }
    void setActive(u8 active) { m_Active = active; }
    u8 isActive() { return m_Active; }
    void setSpeed(const cVec &speed) { m_Speed = speed; }
    void setRotSpeed(const cVec &speed) { m_RotSpeed = speed; }
    void setScale(const cVec &scale) { m_Scale = scale; }
    void setMat(cMatrix *mat) { m_pMat = mat; }

    cVec m_Pos;           /* 0x00 */
    cVec m_Rot;           /* 0x10 */
    cVec m_Speed;         /* 0x20 */
    cVec m_RotSpeed;      /* 0x30 */
    cVec m_Scale;         /* 0x40 */
    cMatrix *m_pMat;      /* 0x50: the matrix of the mesh that the piece moves */
    u8 m_Active;          /* 0x54 */
    u8 field_0x55[0x3];   /* 0x55 */
    f32 m_Gravity;        /* 0x58: added to the speed in each frame */
    u8 field_0x5c[0x4];   /* 0x5C */
    /* size 0x60 */
};

#endif
