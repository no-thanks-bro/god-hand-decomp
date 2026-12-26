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
#include "cCockRader.h"
#include "cCockScroll.h"
#include "cCockTutorial.h"
#include "cIDBase.h"

/* the bars and the gold of the player */
class cCockPlBar : public cCockBase {
public:
    virtual ~cCockPlBar();
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void initData();

    u32 m_Flag;           /* 0x090 0x1000000: the heat gauge got much at once */
    u8 field_0x94[0x1EC]; /* 0x094 */
    /* size 0x280 */
};

/* the wheel that begins to turn now and then */
class cCockRoulette : public cCockBase {
public:
    virtual ~cCockRoulette();
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();

    u8 field_0x90[0x450]; /* 0x090 */
    /* size 0x4E0 */
};

/* GUESS: the use */
class cCockPrintData : public cCockBase {
public:
    virtual ~cCockPrintData();
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();

    void setFlag2() { m_Flag |= 2; } /* GUESS: the name */

    u8 field_0x090[0x130]; /* 0x090 */
    u8 m_Flag;             /* 0x1C0 */
    /* size 0x1D0 */
};

/* GUESS: the name of this class; the game has none for it */
class cCockpit {
public:
    enum {
        ENTRY_NUM = 17
    };
    enum {
        STEP_GAME_OVER = 0, /* values of m_Step */
        STEP_WAIT = 1,
        STEP_CONTINUE = 2,    /* back into the room */
        STEP_EXTRA_GAME = 10, /* the end of a game inside of the game */
        STEP_KUROHUKU = 20    /* the end of a battle with the men in black */
    };

    /* a part that is moved and drawn with the others. GUESS: the names of the type and its members */
    struct ENTRY {
        int no;           /* 0x0 */
        cCockBase *pPart; /* 0x4 */
        int field_0x8;    /* 0x8 */
    };

    /* GUESS: the names of all functions */
    int entry(cCockBase *pPart, int no); /* 0: there is no room for it */
    int getFreeEntry();                  /* -1: there is none */
    void systemInit();
    void roomInit();
    void move();
    void trans();                        /* and the steps after a lost game */
    void startSlide(int isOut);          /* of all parts */
    void roomExit();
    bool isBossBar() const {
        if (m_BossBar.getEm() && (m_BossBar.m_Flag & cCockBossBar::FLAG_SHOW)) {
            return true;
        }
        return false;
    }
    bool isMiddleBoss() const {
        if (m_MiddleBoss.m_EmNum && (m_MiddleBoss.m_Flag & cCockMiddleBoss::FLAG_SHOW)) {
            return true;
        }
        return false;
    }
    bool isLastBossBar() const {
        if (m_LastBossBar.m_pEm && (m_LastBossBar.m_Flag & cCockLastBossBar::FLAG_SHOW)) {
            return true;
        }
        return false;
    }

    cCockGameOver m_GameOver;       /* 0x0000 */
    cCockLoading m_Loading;         /* 0x03A0 */
    cCockPlBar m_PlBar;             /* 0x0460 */
    cCockRader m_Rader;             /* 0x06E0 */
    cCockEmBar m_EmBar;             /* 0x0CC0 */
    cCockRoulette m_Roulette;       /* 0x0EA0 */
    cCockActButton m_ActButton;     /* 0x1380 */
    cCockAlert m_Alert;             /* 0x1470 */
    cCockMess m_Mess;               /* 0x1520 */
    cCockGetPoint m_GetPoint;       /* 0x15C0 */
    cCockItem m_Item;               /* 0x1910 */
    cCockTutorial m_Tutorial;       /* 0x1A20 */
    cCockPrintData m_PrintData;     /* 0x1AE0 */
    cCockScroll m_Scroll;           /* 0x1CB0 */
    cCockBossBar m_BossBar;         /* 0x1DC0 */
    cCockMiddleBoss m_MiddleBoss;   /* 0x1E90 */
    cCockLastBossBar m_LastBossBar; /* 0x2220 */
    ENTRY m_Entry[ENTRY_NUM];       /* 0x22F0 */
    u8 m_Step;                      /* 0x23BC */
    s16 m_Timer;                    /* 0x23BE */
};

extern cCockpit *Cockpit;
inline cCockpit *&getCockpit() { return Cockpit; }

#endif
