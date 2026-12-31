/* A bridge that is pulled up until enough blows or a button let it down. */
#ifndef COL1B_H
#define COL1B_H

#include "types.h"
#include "cOmBase.h"
#include "cOmSub.h"

class cDamageTake;

class cOl1b : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT,
        R0_OPEN,
        R0_CLOSE,
        R0_DIE
    };
    /* values of m_Rno1 in R0_open and R0_close */
    enum {
        MOVE_INIT,
        MOVE_WAIT, /* until m_Timer is over */
        MOVE_TURN,
        MOVE_END
    };

    cOl1b();
    virtual ~cOl1b();
    virtual int Initialize();
    virtual void Move();
    void startShake(); /* a blow that does not let it down */
    void moveShake();
    void R0_wait();
    void R0_open();
    void R0_close();
    void R0_die();
    virtual cVec *getLockOnPos();
    void setOpenFix(); /* ...Fix: at once */
    void setClose();
    void setCloseFix();
    u8 isOpen();
    u8 isActive(); /* it moves */

    u8 m_IsActive;              /* 0x600 */
    u8 m_IsOpen;                /* 0x601 it stands upright. GUESS: which of the two is called open; setClose lets it down */
    u8 m_IsDisabled;            /* 0x602: GUESS: 1: a blow does not let it down and it does not stand up any more */
    s16 m_Timer;                /* 0x604 frames */
    s16 m_ShakeTimer;           /* 0x606 frames */
    f32 m_ShakeAng;             /* 0x608 the angle of the first joint before it shakes */
    cDamageTake *m_pDamageTake; /* 0x60C */
    cOmSub m_Sub;               /* 0x610 of the first joint */
    cOmSub m_Sub2;              /* 0x770 of the third joint */
    cVec m_LockOnPos;           /* 0x8D0 */
    /* size 0x8E0 */
};

#endif
