/* The time that was played, in frames (30 a second). */
#ifndef CWORLDTIME_H
#define CWORLDTIME_H

#include "types.h"

class cWorldTime {
public:
    cWorldTime() {}
    void gameInit();
    void roomInit(); /* does nothing */
    void roomInitBegin(); /* before and after the init function of the room; do nothing. GUESS: the names of the two */
    void roomInitEnd();
    void move(); /* one more frame, when the player plays. GUESS: the names of this one and the next three */
    void moveGlobalTime();
    void moveStageTime();
    void getHMS(u32 time, u32 *hour, u32 *minute, u32 *second);
    void setGlobalTime(u32 time);
    void setStageTime(u32 time);
    void getGlobalHMS(u32 *hour, u32 *minute, u32 *second); /* each may be 0 */
    void getStageHMS(u32 *hour, u32 *minute, u32 *second);

    u32 m_GlobalTime; /* 0x0 */
    u32 m_StageTime;  /* 0x4 */
};

extern cWorldTime WorldTime;

#endif
