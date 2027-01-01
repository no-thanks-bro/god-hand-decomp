#ifndef COMB2_H
#define COMB2_H

#include "cOmBase.h"
#include "cOmSub.h"

/* stands still until SetMove sends it off */
class cOmb2 : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_MOVE = 1,
        R0_DIE = 2
    };

    cOmb2();
    virtual ~cOmb2();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_move();
    void R0_die();
    void SetMove(cVec rot, cVec move, f32 accel);

    int field_0x600; /* 0x600 */
    cOmSub m_Sub;    /* 0x610 */
    /* size 0x780 */
};

#endif
