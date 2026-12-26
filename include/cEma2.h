/* The woman of the room r408 who has to be saved; what other files use so far. */
#ifndef CEMA2_H
#define CEMA2_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

class cEma2 : public cEmBase {
public:
    cEma2();
    virtual ~cEma2();
    virtual int vfunc_19(int, int);
    virtual void Release();
    virtual void Move();
    virtual bool isClip() const;
    virtual void vfunc_20();
    void setDamage();
    void StartEscape();
    void SetEscPos(const cVec &pos);
    void SetPoison();
    void SetPoisonDie();
    void gotoSwitch(const cVec &pos);
    void func_002896B0(); /* in state 0, 8: the next step */
    void GetPlMotion(int type, f32 a, f32 b); /* GUESS: the name, after cEm00; type is not used. The motion of the player that goes with hers */
    int ckKiss(); /* 1: she has kissed the player */

    u8 field_0x670[0xF41];  /* 0x0670 */
    u8 field_0x15b1;        /* 0x15B1 bit 0: ckKiss */
    u8 field_0x15b2[0x5E];  /* 0x15B2 */
    /* size 0x1610 */
};

#endif
