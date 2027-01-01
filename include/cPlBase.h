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
    /* size 0x5B0 */
};

/* GUESS: the name */
inline void setHp(cPlBase *pPl, s16 hp) {
    if (hp >= pPl->m_HpMax) {
        pPl->m_Hp = pPl->m_HpMax;
    } else {
        pPl->m_Hp = hp;
    }
}

cPlBase *Getplayer();
void setPlayerPos(const cVec &pos, f32 angY);

#endif
