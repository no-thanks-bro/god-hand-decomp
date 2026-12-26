/* An object of the scenery that is switched on and off; only what other files use so far. */
#ifndef COMB5_H
#define COMB5_H

#include "types.h"
#include "cOmBase.h"

class cOmb5 : public cOmBase {
public:
    cOmb5();
    virtual ~cOmb5();
    virtual int Initialize();
    virtual void Move();
    void setActive(bool on);

    u8 field_0x600[0xC0]; /* 0x600 */
    /* size 0x6C0 or more */
};

#endif
