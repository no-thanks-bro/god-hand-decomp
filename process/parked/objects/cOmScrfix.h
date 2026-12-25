/* Fixed objects of the scenery that break into pieces: walls, fences, boxes. */
#ifndef COMSCRFIX_H
#define COMSCRFIX_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageGive;
class cDamageTake;

/* One piece of a broken object while it flies away.
   GUESS: the names of this class and of its members; the game has none for them */
class cScrPiece {
public:
    cScrPiece() { setActive(0); }
    void setActive(u8 active) { m_Active = active; }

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

class cOmScrfix : public cOmBase
{
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* hit, but not broken */
        R0_BREAK = 2,  /* the pieces fly, then they fade */
        R0_DIE = 3
    };

    cOmScrfix();
    virtual ~cOmScrfix();
    virtual int Initialize();
    virtual void Move();
    virtual void setPos(const cVec &);
    virtual void setRot(const cVec &);
    virtual void vfunc_20();
    virtual void setDamageEffect();
    virtual void setBreakEffect();
    virtual void callDamageSe();
    virtual void callBreakSe();

    cDamageTake *m_pDamageTake; /* 0x600 */
    cDamageGive *m_pDamageGive; /* 0x604 */
    cScrPiece *m_pPiece;        /* 0x608: in the derived class */
    s8 m_PieceNum;              /* 0x60C */
    u8 field_0x60d;             /* 0x60D */
    s16 m_BreakTimer;           /* 0x60E: frames */
    s16 field_0x610;            /* 0x610: 30 at the start, counts down to 0 */
    u8 field_0x612[0xE];        /* 0x612 */
    /* size 0x620 */
};

#endif
