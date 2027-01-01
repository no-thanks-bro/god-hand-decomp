/* A gate that falls open. */
#ifndef COL26_H
#define COL26_H

#include "types.h"
#include "cOmBase.h"

class cOl26 : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_OPEN = 1,
        R0_DIE = 2
    };

    /* values of m_Rno1 in R0_open */
    enum {
        OPEN_INIT = 0,
        OPEN_WAIT = 1, /* until m_Timer is over */
        OPEN_FALL = 2,
        OPEN_END = 3
    };

    cOl26();
    virtual ~cOl26();
    virtual int Initialize();
    virtual void Move();
    void R0_open();
    void R0_wait();
    void R0_die();
    void setOpen();
    int isOpen();

    u8 m_IsOpen;     /* 0x600 */
    f32 m_Timer;     /* 0x604: frames */
    f32 m_OpenSpeed; /* 0x608: degrees in a frame */
    /* size 0x610 */
};

#endif
