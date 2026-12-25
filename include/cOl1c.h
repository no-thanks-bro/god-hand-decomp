/* A flag that hangs in a room; only what other files use so far. */
#ifndef COL1C_H
#define COL1C_H

#include "types.h"
#include "Cloth.h"
#include "cOmBase.h"

class cOl1c : public cOmBase {
public:
    cOl1c();
    virtual ~cOl1c();
    virtual int Initialize();
    virtual void Move();
    virtual void setPos(const cVec &pos);
    virtual void setRot(const cVec &rot);

    u8 field_0x600[0x780];  /* 0x0600 */
    Cloth m_Cloth;          /* 0x0D80 */
    /* size 0x1DB0 */
};

#endif
