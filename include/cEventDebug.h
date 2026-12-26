/* Settings of a scene for the makers of the game. */
#ifndef CEVENTDEBUG_H
#define CEVENTDEBUG_H

#include "types.h"

class cEventDebug {
public:
    enum eFlag {
        FLAG_FREE_CAMERA = 0x02, /* GUESS: the name; the scene does not move the camera */
        FLAG_NO_STREAM = 0x01 /* GUESS: the name; without the sound from the disc */
    };

    bool flagCk(eFlag flag) const { return (m_Flag & flag) != 0; }

    u32 m_Flag; /* 0x00 */
};

extern cEventDebug EventDebug;

#endif
