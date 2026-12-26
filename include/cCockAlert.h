/* The signs for the sides from which an enemy outside of the picture attacks. */
#ifndef CCOCKALERT_H
#define CCOCKALERT_H

#include "types.h"
#include "cCockBase.h"

class cCockAlert : public cCockBase {
public:
    /* bits of m_Flag, one for each part of the picture. GUESS: the order of the sides is open */
    enum {
        FLAG_ALERT0 = 0x80000000,
        FLAG_ALERT1 = 0x40000000,
        FLAG_ALERT2 = 0x20000000,
        FLAG_ALERT3 = 0x10000000,
        ALERT_NUM = 4
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();

    int field_0x90;              /* 0x90 */
    u32 m_Flag;                  /* 0x94 asked for anew in each frame */
    cIDWork *m_pWork[ALERT_NUM]; /* 0x98 */
    /* size 0xB0 */
};

#endif
