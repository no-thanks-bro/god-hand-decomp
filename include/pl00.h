/* The player; only what other files use so far. */
#ifndef PL00_H
#define PL00_H

#include "types.h"
#include "cPlBase.h"

class cOmThrow;
class cOmWeapon;

class pl00 : public cPlBase {
public:
    void clearMotionCam(u32 a, u32 b);
    void DiscardWeapon();
    void DiscardThrowObj();
    void setEventWait();
    void reset();
    int ckAtkActBtnEnable(); /* he can jump or strike with the action button now */
    void setJump(f32 angY);

    u8 field_0x5b0[0x50];    /* 0x05B0 */
    f32 m_AttackRate;        /* 0x0600 GUESS: the name; the damage of a blow is multiplied by it */
    u8 field_0x604[0x94];    /* 0x0604 */
    cOmWeapon *m_pWeapon;    /* 0x0698 what he holds, 0 = nothing */
    int field_0x69c;         /* 0x069C */
    cOmThrow *m_pThrowObj;   /* 0x06A0 */
    u8 field_0x6a4[0x4];     /* 0x06A4 */
    cObjBase *m_pHair;       /* 0x06A8 GUESS: the name; a model that belongs to the figure */
    u8 field_0x6ac[0xFE4];   /* 0x06AC */
    /* size 0x1690 */
};

cObjBase *GetJacket(); /* 0 when there is none */

#endif
