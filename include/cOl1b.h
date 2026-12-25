/* A bridge that is let down; only what other files use so far. */
#ifndef COL1B_H
#define COL1B_H

#include "types.h"
#include "cOmBase.h"

class cOl1b : public cOmBase {
public:
    cOl1b();
    virtual ~cOl1b();
    virtual int Initialize();
    virtual void Move();
    virtual cVec *getLockOnPos();
    void setClose();
    void setCloseFix(); /* closed at once */
    u8 isActive();      /* it moves */

    u8 m_IsActive;           /* 0x600 */
    u8 field_0x601;          /* 0x601 setClose does something only while it is 1 */
    u8 field_0x602[0x2DE];   /* 0x602 */
    /* size 0x8E0 */
};

#endif
