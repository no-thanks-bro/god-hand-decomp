#ifndef COMBD_H
#define COMBD_H

#include "cOmBase.h"
#include "cSnd.h"

class cDamageGive;
class cDamageTake;

/* flies in an arc to a place near the player, explodes there and begins again */
class cOmbd : public cOmBase
{
public:
    /* values of m_Rno0 */
    enum {
        R0_MOVE = 0,
        R0_DIE = 1
    };

    /* values of m_Rno1 in R0_move */
    enum {
        MOVE_INIT = 0,
        MOVE_WAIT = 1,
        MOVE_FLY = 2,
        MOVE_EXPLODE = 3
    };

    cOmbd();
    virtual ~cOmbd();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_die();

    cVec m_StartPos;            /* 0x600 */
    cVec m_Speed;               /* 0x610 */
    cDamageGive *m_pDamageGive; /* 0x620: the blow of the explosion */
    cDamageTake *m_pDamageTake; /* 0x624: it can be hit while it flies */
    s16 m_Timer;                /* 0x628: frames */
    eSndId m_SeId;              /* 0x62C: the sound of the flight */
    bool m_IsStarted;           /* 0x630: false: the first flight begins sooner */
    /* size 0x640 */
};

#endif
