/* A gate that falls open. */
#ifndef COL26_H
#define COL26_H

#include "types.h"
#include "cOmBase.h"

class cOl26 : public cOmBase
{
public:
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
