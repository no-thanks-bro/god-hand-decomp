/* Settings of a scene for the makers of the game. */
#ifndef CEVENTDEBUG_H
#define CEVENTDEBUG_H

#include "types.h"

class cEventDebug {
public:
    enum {
        FLAG_NO_STREAM = 0x01 /* GUESS: the name; without the sound from the disc */
    };

    u32 m_Flag; /* 0x00 */
};

extern cEventDebug EventDebug;

#endif
