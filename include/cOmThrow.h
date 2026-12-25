/* Objects that can be lifted and thrown: barrels, boxes, chairs. */
#ifndef COMTHROW_H
#define COMTHROW_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageGive;

class cOmThrow : public cOmBase {
public:
    cOmThrow();
    virtual ~cOmThrow();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreak() = 0;
    virtual void setCarry() = 0; /* somebody lifts it. GUESS: the name; SetParent calls it first */
    void SetParent(cGameObj *pParent);
    void SetThrow(const cVec &speed);
    void SetFall();

    cDamageGive *m_pDamageGive; /* 0x600: hits what the object flies against */
    int m_DamageCollNo;         /* 0x604: of m_pDamageGive, -1 = none */
    u8 field_0x608[0x8];        /* 0x608 */
    cVec m_ThrowSpeed;          /* 0x610 */
    u8 field_0x620[0x4];        /* 0x620 */
    int field_0x624;            /* 0x624 */
    u8 field_0x628[0x8];        /* 0x628 */
    cVec m_CarryPos;            /* 0x630: the place of the first joint of the model when it is lifted */
    u8 field_0x640;             /* 0x640 */
    cGameObj *m_pParent;        /* 0x644: who carries it, 0 = nobody */
    /* size 0x650 */
};

#endif
