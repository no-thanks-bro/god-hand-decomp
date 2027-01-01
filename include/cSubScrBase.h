/* What all sub screens have in common. */
#ifndef CSUBSCRBASE_H
#define CSUBSCRBASE_H

#include "cDvd.h"
#include "cIDBase.h"

/* The numbers of the screens; the first nine are the places in cSubScr, too. */
enum eSubScrId {
    SUB_SCR_NONE = -1, /* the game goes on */
    SUB_SCR_MENU = 0,
    SUB_SCR_WAZA = 1, /* the blows of the player */
    SUB_SCR_GOD_REEL = 2,
    SUB_SCR_MAP = 3,
    SUB_SCR_OPTION = 4,
    SUB_SCR_OPTION_T = 5, /* the options of the title */
    SUB_SCR_BONUS = 6,
    SUB_SCR_SHOP_MAIN = 7,
    SUB_SCR_SHOP_ENTRANCE = 8,
    SUB_SCR_NUM = 9,
    /* these are no screens of their own */
    SUB_SCR_BACK = 10,       /* the one that was open before */
    SUB_SCR_TITLE = 11,      /* GUESS: the game ends */
    SUB_SCR_SAVE = 12,
    SUB_SCR_LOAD = 13,
    SUB_SCR_BONUS_MOVIE = 14 /* the film that was chosen in cSubScrBonus */
};

class cSubScrBase {
public:
    /* m_Mode of cSubScrBonus and cSubScrGodReel. GUESS: the names */
    enum {
        MODE_HISTORY = 0, /* when it ends, the screen before it comes again */
        MODE_ALONE = 1    /* there was none before it */
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void *load(char *name);
    void release();

    /* GUESS: these two; the game has only the last instruction of each */
    bool isLocked() { return m_Locked; }
    bool isHidden() { return m_Hidden; }

    cIDBase m_IdBase;         /* 0x00 */
    void *m_pData;            /* 0x50 */
    eDvdId m_DvdId;           /* 0x54 */
    u8 m_Locked;              /* 0x58 GUESS: while it is set the sub screens do not go on */
    u8 m_Hidden;              /* 0x59 */
    signed char m_Cursor;     /* 0x5A */
    signed char m_Cursor2;    /* 0x5B */
    signed char m_Cursor3;    /* 0x5C */
    signed char m_Unknown5D;  /* 0x5D */
    eSubScrId m_NextId;       /* 0x60 the screen that follows; its own number: it stays open */
    u8 m_Mode;                /* 0x64 MODE_..., or what the screen itself has for it */
    u32 m_StopFlag;           /* 0x68 what Sys had before open() */
    u32 m_StopFlag2;          /* 0x6C */
};

/* how wide the names of the ten kinds of items are, for each language */
extern const f32 SubScrItemScale[7][10];

#endif
