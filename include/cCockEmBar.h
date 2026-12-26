/* The bars above the heads of the enemies, one for each kind of enemy. */
#ifndef CCOCKEMBAR_H
#define CCOCKEMBAR_H

#include "types.h"
#include "cCockBase.h"

/* m_ID is the bar of a strong enemy. GUESS: the use, by the kinds that take it: 0x220 to 0x222 */
class cCockEmBar : public cCockBase {
public:
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();

    int field_0x90;     /* 0x90 */
    cIDBase m_Em23ID;   /* 0xA0 the kind 0x223 */
    cIDBase m_Em09ID;   /* 0xF0 the kind 0x209 */
    cIDBase m_NormalID; /* 0x140 */
    cIDBase m_DevilID;  /* 0x190 OBJ_ID_DEVIL and what follows it */
    /* size 0x1E0 */
};

#endif
