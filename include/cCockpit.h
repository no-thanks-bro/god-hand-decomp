/* Everything that stands on the screen during the game. */
#ifndef CCOCKPIT_H
#define CCOCKPIT_H

#include "types.h"
#include "cCockActButton.h"
#include "cCockAlert.h"
#include "cCockBossBar.h"
#include "cCockEmBar.h"
#include "cCockGameOver.h"
#include "cCockGetPoint.h"
#include "cCockItem.h"
#include "cCockLastBossBar.h"
#include "cCockLoading.h"
#include "cCockMess.h"
#include "cCockMiddleBoss.h"
#include "cCockScroll.h"
#include "cCockTutorial.h"
#include "cIDBase.h"

/* the other parts: cCockRader 0x06E0, cCockRoulette 0x0EA0, cCockPrintData 0x1AE0 */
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

/* GUESS: the name of this class; the game has none for it */
class cCockpit {
public:
    void systemInit();
    void roomInit();
    void move();
    void trans();
    void roomExit();

    cCockGameOver m_GameOver;       /* 0x0000 */
    cCockLoading m_Loading;         /* 0x03A0 */
    cCockPlBar m_PlBar;             /* 0x0460 */
    u8 field_0x06e0[0x5E0];         /* 0x06E0 */
    cCockEmBar m_EmBar;             /* 0x0CC0 */
    u8 field_0x0ea0[0x4E0];         /* 0x0EA0 */
    cCockActButton m_ActButton;     /* 0x1380 */
    cCockAlert m_Alert;             /* 0x1470 */
    cCockMess m_Mess;               /* 0x1520 */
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
