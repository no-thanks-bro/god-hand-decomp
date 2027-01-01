/* A big ball that rolls when it is hit, and falls into a hole of the room (r505). */
#ifndef COMB0_H
#define COMB0_H

#include "types.h"
#include "cOmBase.h"
#include "cSnd.h"
#include "vec.h"

class cDamageTake;

class cOmb0 : public cOmBase {
public:
    enum {
        R0_WAIT,
        R0_DIE
    };
    enum {
        R1_ROLL,
        R1_OPEN,
        R1_STAY
    };
    /* the layers of the meshes */
    enum {
        LAYER_CLOSED = 0,
        LAYER_OPEN = 64
    };

    cOmb0();
    virtual ~cOmb0();
    virtual int Initialize();
    virtual void Move();
    void SetCollision();
    void ReleaseCollision();

    void R0_wait();
    void R0_die();
    void R1_roll();
    void R1_open(); /* its part 2 turns up to 180 degrees */
    void R1_stay();

    cDamageTake *m_pDamage; /* 0x600 */
    cVec m_Speed;           /* 0x610 */
    f32 m_SpeedMax;         /* 0x620 */
    f32 m_BounceRate;       /* 0x624: how much of its speed it keeps when it hits a wall */
    f32 m_BrakeRate;        /* 0x628: the part of its speed that it loses in a frame */
    u8 m_IsColl;            /* 0x62C: it has its collision and can be hit */
    u8 m_IsRollSe;          /* 0x62D: the sound of the rolling is played */
    eSndId m_RollSeId;      /* 0x630 */
    /* size 0x640 */
};

#endif
