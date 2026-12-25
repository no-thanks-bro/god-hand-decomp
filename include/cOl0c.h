/* A flag; only what other files use so far. */
#ifndef COL0C_H
#define COL0C_H

#include "types.h"
#include "Cloth.h"
#include "cOmBase.h"

class cOl0c : public cOmBase {
public:
    cOl0c();
    virtual ~cOl0c();
    virtual int Initialize();
    virtual void Move();
    virtual void setPos(const cVec &pos);
    virtual void setRot(const cVec &rot);

    u8 field_0x600[0x14E0]; /* 0x0600 */
    Cloth m_Cloth;          /* 0x1AE0 */
    /* size 0x2B10 */
};

#endif
