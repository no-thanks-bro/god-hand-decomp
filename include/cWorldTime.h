/* The time that was played, in frames (30 a second). */
#ifndef CWORLDTIME_H
#define CWORLDTIME_H

#include "types.h"

class cWorldTime {
public:
    void gameInit();
    void roomInit(); /* does nothing */
    void setGlobalTime(u32 time);
    void setStageTime(u32 time);
    void getGlobalHMS(u32 *hour, u32 *minute, u32 *second); /* each may be 0 */
    void getStageHMS(u32 *hour, u32 *minute, u32 *second);

    u32 m_GlobalTime; /* 0x0 */
    u32 m_StageTime;  /* 0x4 */
};

extern cWorldTime WorldTime;

#endif
