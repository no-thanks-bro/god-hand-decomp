#ifndef COL29_H
#define COL29_H

#include "cOmBase.h"
#include "cOmSub.h"

/* A door that slides to the side and back. */
class cOl29 : public cOmBase {
public:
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
        MOVE_SLIDE = 1
    };

    cOl29();
    virtual ~cOl29();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_open();
    void R0_close();
    void R0_die();
    void setOpen();     /* it slides open */
    void setClose();
    void setOpenFix();  /* it is open at once */
    void setCloseFix();
    u8 isOpen();

    cOmSub m_Sub;      /* 0x600 */
    u8 field_0x760[4]; /* 0x760 */
    u8 m_IsOpen;       /* 0x764 */
    u8 m_IsMove;       /* 0x765 */
    /* size 0x770 */
};

#endif
