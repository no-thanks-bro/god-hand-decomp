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

/* the state and its steps. GUESS: the name */
inline void setRno(cObj *obj, u8 no0, u8 no1, u8 no2, u8 no3) {
    obj->m_Rno0 = no0;
    obj->m_Rno1 = no1;
    obj->m_Rno2 = no2;
    obj->m_Rno3 = no3;
}

/* GUESS: the name */
inline void setHp(cPlBase *pl, s16 hp) {
    if (hp >= pl->m_HpMax) {
        pl->m_Hp = pl->m_HpMax;
    } else {
        pl->m_Hp = hp;
    }
}

cPlBase *Getplayer();
void setPlayerPos(const cVec &pos, f32 angY);

#endif
