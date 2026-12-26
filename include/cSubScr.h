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
void Draw_Line2(const cVec *pPos, u32 num, u32 color, bool);
void Circle_line2(const f32 *pPos, f32 radius, u32 color, bool, int);

/* Opens and closes the screens, one after the other. */
class cSubScr {
public:
    struct SCREEN {
        eSubScrId id;      /* 0x0 */
        cSubScrBase *pScr; /* 0x4 */
    };

    void init();
    void clearHistory();
    void SubScrOn(eSubScrId id, u8 a, u8 b);
    void finish();

    bool isFirst() { /* GUESS: the name; the menu was opened, not another screen by itself */
        if (m_History[0] == SUB_SCR_MENU) {
            return true;
        }
        return false;
    }

    SCREEN m_Screen[SUB_SCR_NUM];      /* 0x000 */
    eSubScrId m_Id;                    /* 0x048 the one that is open */
    eSubScrId m_NextId;                /* 0x04C */
    s16 m_Step;                        /* 0x050 */
    s16 m_SubStep;                     /* 0x052 */
    u8 field_0x054[0xC];               /* 0x054 */
    cSubScrMenu m_Menu;                /* 0x060 */
    cSubScrWaza m_Waza;                /* 0x310 */
    cSubScrGodReel m_GodReel;          /* 0x620 */
    cSubScrMap m_Map;                  /* 0x730 */
    cSubScrOption m_Option;            /* 0x880 */
    cSubScrOptionT m_OptionT;          /* 0x9C0 */
    cSubScrBonus m_Bonus;              /* 0xAE0 */
    cSubScrShopEntrance m_ShopEntrance; /* 0xBA0 */
    cSubScrShopMain m_ShopMain;        /* 0xC40 */
    classFADE::COLOR m_FadeColor;      /* 0xED0 */
    u8 m_FadeStep;                     /* 0xED4 */
    int m_FadeCount;                   /* 0xED8 */
    u8 m_Flag;                         /* 0xEDC */
    u8 m_ShopNo;                       /* 0xEDD cSubScrShopEntrance::SELECT_...: which side of the shop */
    u32 m_StopFlag;                    /* 0xEE0 what Sys had before the first screen */
    u32 m_StopFlag2;                   /* 0xEE4 */
    eSubScrId m_History[SUB_SCR_NUM];  /* 0xEE8 the screens that were left to open the next one */
    u8 m_HistoryMode[SUB_SCR_NUM];     /* 0xF0C the m_Mode of each */
    u8 m_HistoryNum;                   /* 0xF15 */
    classFADE::COLOR m_BgColor;        /* 0xF18 GUESS: what Sys had before the film */
    /* size 0xF20 */
};

extern cSubScr *SubScr;

inline cSubScr *&getSubScr() { return SubScr; } /* GUESS: the name */


#endif
