/* Objects that can be lifted and thrown: barrels, boxes, chairs. */
#ifndef COMTHROW_H
#define COMTHROW_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageGive;

class cOmThrow : public cOmBase {
public:
    /* the only value of m_Rno0 in Move of this class; what is made of it has states of its own */
    enum {
        R0_MOVE = 0
    };

    /* values of m_Rno1 in R0_move */
    enum {
        R1_CARRY = 0,
        R1_THROW = 1,
        R1_FALL = 2,
        R1_DISCARD = 3
    };

    cOmThrow();
    virtual ~cOmThrow();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreak() = 0;
    virtual void setCarry() = 0; /* somebody lifts it. GUESS: the name; SetParent calls it first */
    void SetParent(cGameObj *pParent);
    void SetThrow(const cVec &speed);
    void SetFall();
    void SetDiscard(); /* it is let go, falls through everything and is gone after a moment */
    void R0_move();
    void R1_carry();
    void R1_throw();
    void R1_fall();
    void R1_discard();
    void endThrow();      /* it breaks; under water it is just gone */
    void ckWaterSplash(); /* the splash when it falls into water */

    cDamageGive *m_pDamageGive; /* 0x600: hits what the object flies against */
    int m_DamageCollNo;         /* 0x604: of m_pDamageGive, -1 = none */
    cVec m_ThrowSpeed;          /* 0x610 */
    f32 m_LifeTime;             /* 0x620: how long it still flies */
    f32 m_CarryRate;            /* 0x624: from 0 to 1 while it is lifted into its place in the hands */
    f32 m_StraightTime;         /* 0x628: how long it flies without falling */
    cVec m_CarryPos;            /* 0x630: the place of the first joint of the model when it is lifted */
    u8 m_IsSplash;              /* 0x640: it has fallen into water */
    cGameObj *m_pParent;        /* 0x644: who carries it, 0 = nobody */
    /* size 0x650 */
};

#endif
