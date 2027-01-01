/* Turns about its foot until it lies flat. */
#ifndef COL16_H
#define COL16_H

#include "types.h"
#include "cOmBase.h"

class cOl16 : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_FALL = 1,
        R0_DIE = 2
    };

    cOl16();
    virtual ~cOl16();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_fall();
    void R0_die();

    f32 m_FallSpeed; /* 0x600: its square is the angle of a frame in degrees */
    /* size 0x610 */
};

#endif
