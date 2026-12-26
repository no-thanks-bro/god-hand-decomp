#ifndef COMBB_H
#define COMBB_H

#include "cOmBase.h"
#include "cSnd.h"

/* A thing with a fuse: an enemy lights it, it burns down and goes off. It can be used again after a while */
class cOmbb : public cOmBase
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
        MOVE_STAY = 1,
        MOVE_FIRE_INIT = 2,
        MOVE_FIRE = 3, /* until the motion is over */
        MOVE_CLEAR = 4,
        MOVE_END = 5
    };

    cOmbb();
    virtual ~cOmbb();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_die();
    void setFire();
    void clearFire();
    bool isFire();
    bool isWait();
    void setWait();
    bool ckBomb();
    const cVec &getPartsPos();

    bool m_IsFire;  /* 0x600 */
    bool m_IsBomb;  /* 0x601: the fuse has burnt down */
    f32 m_WaitTime; /* 0x604: frames; no enemy lights it before they are over */
    eSndId m_SeId;  /* 0x608: the sound of the fuse */
    /* size 0x610 */
};

#endif
