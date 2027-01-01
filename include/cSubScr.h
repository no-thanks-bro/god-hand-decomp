/* The sub screens: menu, map, shop and the others that stop the game. */
#ifndef CSUBSCR_H
#define CSUBSCR_H

#include "types.h"
#include "vec.h"

#include "types.h"
#include "classFADE.h"
#include "cSubScrBase.h"
#include "cSubScrBonus.h"
#include "cSubScrGodReel.h"
#include "cSubScrMap.h"
#include "cSubScrMenu.h"
#include "cSubScrOption.h"
#include "cSubScrOptionT.h"
#include "cSubScrShopEntrance.h"
#include "cSubScrShopMain.h"
#include "cSubScrWaza.h"

/* lines in the world, for tests; color: RGBA */
void Draw_Line2(const cVec *pos, u32 num, u32 color, bool zTest);
void Circle_line2(const f32 *pos, f32 radius, u32 color, bool, int);
/* GUESS: the names; the game keeps nothing of the last two */
void drawLocator(const cMatrix &mtx, f32 size);
void drawArrow(const cVec &, const cVec &, u32);
void drawArrow3D(const cVec &, const cVec &, f32, u32);
/* a line through num + 1 points and an area of four on the screen; color: 0xAABBGGRR */
void Draw_Line_sc(f32 (*pos)[4], u32 num, u32 color, bool zTest);
void Draw_Poly_sc(const f32 (*pos)[4], u32 color);
void drawCircleLine(const cVec *pStart, const cVec *pEnd, f32 radius, u32 color); /* a cylinder of lines */

/* Opens and closes the screens, one after the other. */
class cSubScr {
public:
    /* m_Step */
    enum {
        STEP_NONE = 0,
        STEP_START = 1,          /* the picture of the game gets dark */
        STEP_OPEN = 2,
        STEP_OPEN_WAIT = 3,
        STEP_FADE_IN = 4,
        STEP_MAIN = 5,
        STEP_CHANGE = 6,         /* the screen gets dark, m_NextId follows */
        STEP_CHANGE_CLOSE = 7,
        STEP_END = 8,            /* the screen gets dark, the game follows */
        STEP_END_CLOSE = 9,
        STEP_SAVE = 10,          /* SUB_SCR_SAVE */
        STEP_SAVE_MAIN = 12,
        STEP_SAVE_END = 13,
        STEP_LOAD = 14,          /* SUB_SCR_LOAD */
        STEP_LOAD_MAIN = 15,
        STEP_LOAD_END = 16,
        STEP_MOVIE = 17,         /* SUB_SCR_BONUS_MOVIE */
        STEP_MOVIE_MAIN = 18,
        STEP_MOVIE_END = 19,
        STEP_CHANGE_PL_WAIT = 20, /* until the player has left his screen */
        STEP_END_FADE_IN = 21
    };

    /* m_Flag */
    enum {
        FLAG_START_NO_FADE = 0x01,
        FLAG_OPEN_NO_FADE = 0x02, /* only for the first screen */
        FLAG_END_NO_FADE_IN = 0x10,
        FLAG_END_NO_FADE = 0x20,
        FLAG_CHANGE = 0x80        /* the next screen opens behind another one */
    };

    /* m_FadeStep of m_FadeColor */
    enum {
        FADE_STEP_CLEAR = 0,
        FADE_STEP_DARK = 1,
        FADE_STEP_IN = 2,
        FADE_STEP_OUT = 3
    };

    enum {
        FADE_FRAME = 15,
        FADE_COLOR_FRAME = 4
    };

    struct SCREEN {
        eSubScrId id;      /* 0x0 */
        cSubScrBase *pScr; /* 0x4 */
    };

    cSubScr();
    bool entry(cSubScrBase *pScr, eSubScrId id); /* false: there is no free place */
    cSubScrBase *search(eSubScrId id);
    int getFreeNo(); /* -1: none */
    void init();
    void clearHistory();
    void forceClose(); /* at once, without the fades */
    /* mode: m_Mode of the screen, flag: FLAG_... */
    void SubScrOn(eSubScrId id, u8 mode, u8 flag);
    void move();
    void trans();
    void moveFade();
    void transFade();
    /* these three: true: it is over */
    bool moveSave();
    bool moveLoad();
    bool moveMovie();
    cSubScrBase *getScreen();
    void finish();

    bool isFirst() { /* GUESS: the name; the menu was opened, not another screen by itself */
        if (m_History[0] == SUB_SCR_MENU) {
            return true;
        }
        return false;
    }

    void resetHistory() { /* GUESS: the name; the same as clearHistory */
        for (int i = 0; i < SUB_SCR_NUM; i++) {
            m_History[i] = SUB_SCR_NONE;
        }
        m_HistoryNum = 0;
    }

    SCREEN m_Screen[SUB_SCR_NUM];       /* 0x000 */
    eSubScrId m_Id;                     /* 0x048 the one that is open */
    eSubScrId m_NextId;                 /* 0x04C */
    s16 m_Step;                         /* 0x050 */
    s16 m_SubStep;                      /* 0x052 */
    u8 field_0x054[0xC];                /* 0x054 */
    cSubScrMenu m_Menu;                 /* 0x060 */
    cSubScrWaza m_Waza;                 /* 0x310 */
    cSubScrGodReel m_GodReel;           /* 0x620 */
    cSubScrMap m_Map;                   /* 0x730 */
    cSubScrOption m_Option;             /* 0x880 */
    cSubScrOptionT m_OptionT;           /* 0x9C0 */
    cSubScrBonus m_Bonus;               /* 0xAE0 */
    cSubScrShopEntrance m_ShopEntrance; /* 0xBA0 */
    cSubScrShopMain m_ShopMain;         /* 0xC40 */
    classFADE::COLOR m_FadeColor;       /* 0xED0 */
    u8 m_FadeStep;                      /* 0xED4 */
    int m_FadeCount;                    /* 0xED8 */
    u8 m_Flag;                          /* 0xEDC */
    s8 m_ShopNo;                        /* 0xEDD cSubScrShopEntrance::SELECT_...: which side of the shop */
    u32 m_StopFlag;                     /* 0xEE0 what Sys had before the first screen */
    u32 m_StopFlag2;                    /* 0xEE4 */
    eSubScrId m_History[SUB_SCR_NUM];   /* 0xEE8 the screens that were left to open the next one */
    u8 m_HistoryMode[SUB_SCR_NUM];      /* 0xF0C the m_Mode of each */
    u8 m_HistoryNum;                    /* 0xF15 */
    classFADE::COLOR m_BgColor;         /* 0xF18 GUESS: what Sys had before the film */
    /* size 0xF20 */
};

extern cSubScr *SubScr;

inline cSubScr *&getSubScr() { return SubScr; } /* GUESS: the name */

void Trans(); /* draws everything */
void execFilter(); /* the filters of the finished picture. GUESS: the name */

#endif
