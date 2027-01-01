/* The sub screen that START opens: from here to the others. */
#ifndef CSUBSCRMENU_H
#define CSUBSCRMENU_H

#include "cSubScrBase.h"

class cSubScrMenu : public cSubScrBase {
public:
    /* the texts of the file */
    enum {
        TEXT_HELP = 0x2000, /* for each item */
        TEXT_PHOTO = 0x2005 /* the title without a picture, behind it the titles of the pictures */
    };
    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void moveParts();
    void transParts();
    void loadPhoto(const char *name);

    enum {
        ID_DATA_NO = 4, /* eIdData of the file */
        WORK_NUM = 31,
        PL_WORK_NUM = 10,
        GOD_ITEM_WORK_NUM = 19,
        LEVEL_WORK_NUM = 6,
        GOD_ITEM_NUM = 6,
        LEVEL_POINT_NUM = 33, /* the corners of the ring of the level */
        PHOTO_NUM = 24,
        PHOTO_WAIT = 10 /* frames before the next photo is loaded */
    };

    /* m_Cursor */
    enum {
        ITEM_WAZA,
        ITEM_GOD_REEL,
        ITEM_MAP,
        ITEM_OPTION,
        ITEM_BACK, /* to the game */
        ITEM_NUM
    };

    /* m_Cursor2: how the photo changes */
    enum {
        STEP_START,
        STEP_FADE_OUT,
        STEP_WAIT,
        STEP_LOAD,
        STEP_FADE_IN,
        STEP_END
    };

    /* m_PhotoFlag */
    enum {
        PHOTO_CHANGE = 1,
        PHOTO_LOAD = 2
    };

    /* m_pWork */
    enum {
        WORK_CURSOR = 5, /* the first five: the light behind each line */
        WORK_GOLD = 6,
        WORK_KILL_RATE = 7,
        WORK_SKILL_NUM = 9,
        WORK_SKILL_MAX = 10,
        WORK_COMMAND_NUM = 11,
        WORK_COMMAND_MAX = 12,
        WORK_HOUR = 13,
        WORK_MINUTE = 14,
        WORK_SECOND = 15,
        WORK_HELP = 16, /* and its shadow */
        WORK_PHOTO = 18,
        WORK_PHOTO_NO = 19,
        WORK_PHOTO_DIAL = 20,
        WORK_PHOTO_GROUP = 21, /* GUESS */
        WORK_PHOTO_NAME = 22,
        WORK_PHOTO_FADE = 23,
        WORK_KILL_NUM = 25, /* four: level 1, 2, 3 and the last one */
        WORK_PHOTO_FADE2 = 29,
        WORK_PHOTO_NEW = 30 /* one was not looked at */
    };

    /* m_pPlWork */
    enum {
        PL_WORK_FRAME = 0,
        PL_WORK_LEVEL = 1, /* one for each level */
        PL_WORK_VITAL_FRAME = 5,
        PL_WORK_VITAL = 6,
        PL_WORK_HEAT = 7,
        PL_WORK_HEAT_FULL = 8,
        PL_WORK_HEAT_FRAME = 9
    };

    /* m_pGodItemWork */
    enum {
        GOD_ITEM_WORK_FRAME = 6,
        GOD_ITEM_WORK_PLACE = 7 /* one for each that can be used */
    };

    /* m_pLevelWork */
    enum {
        LEVEL_WORK_FRAME = 0,
        LEVEL_WORK_MAX = 1,   /* shown at the highest level, with one of the next three */
        LEVEL_WORK_VITAL_80 = 2, /* the vital is below 80, 50 and 25 percent */
        LEVEL_WORK_VITAL_50 = 3,
        LEVEL_WORK_VITAL_25 = 4,
        LEVEL_WORK_NO = 5
    };

    cIDWork *m_pWork[WORK_NUM];                 /* 0x080 */
    cIDBase m_PlId;                             /* 0x100 the bars of the player */
    u8 field_0x150[8];                          /* 0x150 */
    cIDWork *m_pPlWork[PL_WORK_NUM];            /* 0x158 */
    cIDBase m_GodItemId;                        /* 0x180 */
    cIDWork *m_pGodItemWork[GOD_ITEM_WORK_NUM]; /* 0x1D0 */
    u8 field_0x21c[4];                          /* 0x21C */
    f32 m_LevelRate;                            /* 0x220 the way to the next level, 0 to 1 */
    cIDBase m_LevelId;                          /* 0x230 */
    cIDWork *m_pLevelWork[LEVEL_WORK_NUM];      /* 0x280 */
    u32 *m_pPhoto;                              /* 0x298 */
    eDvdId m_PhotoDvdId;                        /* 0x29C */
    s8 m_PhotoNo;                               /* 0x2A0 the one that is chosen, 0: none */
    s8 m_PhotoShown;                            /* 0x2A1 the one that is there */
    u8 m_PhotoFlag;                             /* 0x2A2 */
    s8 m_PhotoWait;                             /* 0x2A3 */
    s8 m_PhotoNum;                              /* 0x2A4 those that the player has */
    /* size 0x2B0 */
};

#endif
