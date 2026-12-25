/* One frame of the game after the other. */
#ifndef CGAME_H
#define CGAME_H

#include "types.h"

class cGame {
public:
    void gameLoop();
    void setReleaseActiveHeap(int);
    int isReleaseActiveHeap();

    u8 field_0x000[0x1A8]; /* 0x000 */
    int field_0x1a8;       /* 0x1A8 */
    f32 field_0x1ac;       /* 0x1AC */
    s16 m_NoSubScrTime;    /* 0x1B0 frames in which the button does not open the sub screen */
    s16 field_0x1b2;       /* 0x1B2 */
    /* size 0x1B4 or more */
};

extern cGame Game;

#endif
