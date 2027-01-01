#ifndef COL22_H
#define COL22_H

#include "cOmBase.h"
#include "cOmSub.h"

/* A flap that turns by a quarter and back. */
class cOl22 : public cOmBase {
public:
    enum { PARTS_FLAP = 1 };
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_OPEN = 1,
        R0_CLOSE = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_open and R0_close */
    enum {
        MOVE_INIT = 0,
        MOVE_WAIT = 1, /* until m_Timer is over */
        MOVE_TURN = 2,
        MOVE_END = 3   /* until m_Timer is over */
    };

    cOl22();
    virtual ~cOl22();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_open();
    void R0_close();
    void R0_die();
    void setOpen();     /* it turns */
    void setOpenFix();  /* it is open at once */
    void setCloseFix();
    u8 isOpen();

    u8 m_IsMove;       /* 0x600 */
    u8 m_IsOpen;       /* 0x601 */
    s16 m_Timer;       /* 0x602 frames */
    cOmSub m_Sub;      /* 0x610 */
    cVec field_0x770;  /* 0x770 */
    /* size 0x780 */
};

#endif
