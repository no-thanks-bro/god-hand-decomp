/* Numbers for tests, of a file whose functions the linker removed. */
#ifndef DEBUGPARAM_H
#define DEBUGPARAM_H

#include "types.h"

/* GUESS: the names. Of the two numbers only the second one is still read */
struct DEBUG_PARAM {
    u8 field_0x0[2]; /* 0x0 */
    u8 field_0x2;    /* 0x2 */
    s16 m_Em50Hp;    /* 0x4 the energy of the enemy 0x250 in the room 0x45, when bit 144 or 145 of m_Flag58c is set */

    DEBUG_PARAM() {
        field_0x2 = 20;
        m_Em50Hp = 1000;
    }
};

extern DEBUG_PARAM DebugParam;

#endif
