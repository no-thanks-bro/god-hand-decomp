#ifndef CPLBASE_H
#define CPLBASE_H

#include "types.h"
#include "cGameObj.h"

/* the player */
class cPlBase : public cGameObj {
public:
    cPlBase();
    virtual ~cPlBase();
    virtual void Move();
    virtual int Initialize();
    /* GUESS: the name */
    void setHp(s16 hp) {
        if (hp >= m_HpMax) {
            m_Hp = m_HpMax;
        } else {
            m_Hp = hp;
        }
    }
    /* size 0x5B0 */
};

cPlBase *Getplayer();
void setPlayerPos(const cVec &pos, f32 angY);

#endif
