/* The weapons that enemies and the player hold, throw and find on the ground. */
#ifndef COMWEAPON_H
#define COMWEAPON_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageGive;
class cGameObj;

class cOmWeapon : public cOmBase {
public:
    cOmWeapon();
    virtual ~cOmWeapon();
    virtual int Initialize();
    virtual void Move();
    void setParent(cGameObj *, u32, const cVec &, const cVec &);
    void setFall();
    void setThrow(const cVec &, cGameObj *);
    void setThrowPL(const cVec &);
    void setWing();
    int ckGetEnable();
    int SetDamage(int);
    void SetBreak();
    void reserve();     /* GUESS: the name; an enemy is on its way to it, the others leave it alone for 450 frames */
    int func_001D0B08(); /* it is in state 0, 4 */

    cGameObj *field_0x600;    /* 0x600 */
    int field_0x604;          /* 0x604 ? */
    u8 field_0x608[0x8];      /* 0x608 */
    cVec field_0x610;          /* 0x610 ? */
    cVec field_0x620;          /* 0x620 ? */
    f32 field_0x630;          /* 0x630 */
    u8 field_0x634[0xC];      /* 0x634 */
    cVec field_0x640;          /* 0x640 */
    cDamageGive *field_0x650; /* 0x650 */
    int field_0x654;          /* 0x654 */
    cDamageGive *field_0x658; /* 0x658 */
    int field_0x65c;          /* 0x65C ? */
    f32 field_0x660;          /* 0x660 */
    u8 field_0x664;           /* 0x664 */
    u8 field_0x665;           /* 0x665 ? */
    u8 field_0x666[0x2];      /* 0x666 */
    int field_0x668;          /* 0x668 */
    f32 m_ReserveTime;        /* 0x66C: counts down, see reserve */
    cGameObj *field_0x670;    /* 0x670 */
    f32 field_0x674;          /* 0x674 */
    f32 field_0x678;          /* 0x678 ? */
    u8 field_0x67c[0xC];      /* 0x67C */
    u8 field_0x688;           /* 0x688 ? */
    u8 field_0x689[0x3];      /* 0x689 */
    cOmWeapon *field_0x68c;   /* 0x68C */
    int field_0x690;          /* 0x690 ? */
    f32 field_0x694;          /* 0x694 ? */
    u8 field_0x698[0x8];      /* 0x698 */
    int field_0x6a0;          /* 0x6A0 ? */
    f32 field_0x6a4;          /* 0x6A4 ? */
    f32 field_0x6a8;          /* 0x6A8 ? */
    u8 field_0x6ac[0x4];      /* 0x6AC */
    cVec field_0x6b0;          /* 0x6B0 ? */
    cVec field_0x6c0;          /* 0x6C0 ? */
    cVec field_0x6d0;          /* 0x6D0 ? */
    cVec field_0x6e0;          /* 0x6E0 ? */
    u8 field_0x6f0[0xA0];     /* 0x6F0 */
    /* size 0x790 */
};

/* The first one in reach that nobody holds and nothing stands before. all: also those that an enemy goes to. GUESS: the names */
cOmWeapon *searchWeapon(const cVec &pos, f32 range, int all);

#endif
