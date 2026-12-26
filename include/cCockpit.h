/* Everything that stands on the screen during the game. */
#ifndef CCOCKPIT_H
#define CCOCKPIT_H

#include "types.h"
#include "cCockBossBar.h"
#include "cCockGetPoint.h"
#include "cCockItem.h"
#include "cCockLastBossBar.h"
#include "cCockMiddleBoss.h"
#include "cCockScroll.h"
#include "cCockTutorial.h"
#include "cIDBase.h"

/* the other parts: cCockGameOver 0x0000, cCockLoading 0x03A0, cCockRader 0x06E0, cCockRoulette 0x0EA0,
   cCockActButton 0x1380, cCockAlert 0x1470, cCockMess 0x1520, cCockPrintData 0x1AE0 */
/* the bars and the gold of the player */
class cCockPlBar : public cCockBase {
public:
    virtual ~cCockPlBar();
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void initData();

    u8 field_0x90[0x1F0]; /* 0x090 */
    /* size 0x280 */
};

/* the bars above the heads of the enemies */
class cCockEmBar {
public:
    enum {
        BAR_BOSS,      /* GUESS: the use, by the kinds that take it: 0x220 to 0x222 */
        BAR_1,
        BAR_EM23,      /* the kind 0x223 */
        BAR_EM09,      /* the kind 0x209 */
        BAR_NORMAL,
        BAR_DEVIL,     /* OBJ_ID_DEVIL and what follows it */
        BAR_NUM
    };

    cIDBase m_Bar[BAR_NUM]; /* 0x00 */
};

/* GUESS: the name of this class; the game has none for it */
class cCockpit {
public:
    u8 field_0x0000[0x460];         /* 0x0000 */
    cCockPlBar m_PlBar;             /* 0x0460 */
    u8 field_0x06e0[0x5E0];         /* 0x06E0 */
    cCockEmBar m_EmBar;             /* 0x0CC0 */
    u8 field_0x0ea0[0x720];         /* 0x0EA0 */
    cCockGetPoint m_GetPoint;       /* 0x15C0 */
    cCockItem m_Item;               /* 0x1910 */
    cCockTutorial m_Tutorial;       /* 0x1A20 */
    u8 field_0x1ae0[0x1D0];         /* 0x1AE0 */
    cCockScroll m_Scroll;           /* 0x1CB0 */
    cCockBossBar m_BossBar;         /* 0x1DC0 */
    cCockMiddleBoss m_MiddleBoss;   /* 0x1E90 */
    cCockLastBossBar m_LastBossBar; /* 0x2220 */
};

extern cCockpit *Cockpit;
inline cCockpit *&getCockpit() { return Cockpit; }

#endif
