/* Everything that stands on the screen during the game. */
#ifndef CCOCKPIT_H
#define CCOCKPIT_H

#include "types.h"
#include "cCockMiddleBoss.h"

/* the parts before and behind: cCockGameOver 0x0000, cCockLoading 0x03A0, cCockPlBar 0x0460, cCockRader 0x06E0, cCockEmBar 0x0CC0, cCockRoulette 0x0EA0,
   cCockActButton 0x1380, cCockAlert 0x1470, cCockMess 0x1520, cCockGetPoint 0x15C0, cCockItem 0x1910, cCockTutorial 0x1A20, cCockPrintData 0x1AE0, cCockScroll 0x1CB0,
   cCockBossBar 0x1DC0, cCockLastBossBar 0x2220 */
/* GUESS: the name of this class; the game has none for it */
class cCockpit {
public:
    u8 field_0x0000[0x1E90];      /* 0x0000 */
    cCockMiddleBoss m_MiddleBoss; /* 0x1E90 */
};

extern cCockpit *Cockpit;

#endif
