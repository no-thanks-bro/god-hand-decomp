#ifndef COMBF_H
#define COMBF_H

#include "cOmBase.h"

class cOmbf : public cOmBase
{
public:
    /* values of m_Rno0 */
    enum {
        R0_MOVE = 0,
        R0_DIE = 1
    };

    /* values of m_Rno2 in R0_move */
    enum {
        MOVE_INIT = 0,
        MOVE_SINK = 1,
        MOVE_JUMP_INIT = 2,
        MOVE_JUMP = 3 /* turns over in the air and fades */
    };

    cOmbf();
    virtual ~cOmbf();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_die();
};

#endif
