#ifndef COMB6_H
#define COMB6_H

#include "cOmBase.h"

class cDamageGive;
class cDamageTake;

/* flies straight on until it hits something, then it begins again at its place */
class cOmb6 : public cOmBase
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
        MOVE_MISS = 3, /* the time is over, nothing was hit */
        MOVE_HIT = 4   /* stays hidden for the rest of the time */
    };

    /* the numbers of the bits in m_ShotFlag */
    enum {
        SHOT_FLAG_HIDE = 31 /* hidden while it waits */
    };

    cOmb6();
    virtual ~cOmb6();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_die();
    void setStartPos(cVec pos) { m_StartPos = pos; }

    cVec m_StartPos;            /* 0x600 */
    cVec m_Speed;               /* 0x610 */
    cDamageGive *m_pDamageGive; /* 0x620 */
    cDamageTake *m_pDamageTake; /* 0x624: never made */
    s16 m_Timer;                /* 0x628: frames */
    u32 m_ShotFlag;             /* 0x62C */
    /* size 0x630 */
};

#endif
