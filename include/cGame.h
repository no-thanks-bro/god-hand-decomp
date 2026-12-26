/* One frame of the game after the other. */
#ifndef CGAME_H
#define CGAME_H

#include "types.h"
#include "PathFinding.h"

class cGame {
public:
    void gameLoop();
    void setReleaseActiveHeap(int);
    int isReleaseActiveHeap();
    u16 getContinueNum() const { return m_ContinueNum; } /* GUESS: the name */
    PathFinding *getPath() { return &m_Path; } /* GUESS: the name */

    u8 field_0x000[0x4];   /* 0x000 */
    int m_ContinueNum;     /* 0x004 GUESS: the name; the continues of this stage: from 2 on the points for the level of the game count less, from 4 on the player gets better items (not when it is hard) */
    u8 field_0x008[0x184]; /* 0x008 */
    PathFinding m_Path;    /* 0x18C the ways of the room */
    u8 field_0x1a0[0x8];   /* 0x1A0 */
    int field_0x1a8;       /* 0x1A8 */
    f32 m_PathHeight;      /* 0x1AC GUESS: the ways are looked for at this height above the ground */
    s16 m_NoSubScrTime;    /* 0x1B0 frames in which the button does not open the sub screen */
    s16 field_0x1b2;       /* 0x1B2 */
    /* size 0x1B4 or more */
};

extern cGame Game;

#endif
