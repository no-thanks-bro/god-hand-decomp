/* The sub screen with the options, called from the title. */
#ifndef CSUBSCROPTIONT_H
#define CSUBSCROPTIONT_H

#include "cSubScrBase.h"

class cSubScrOptionT : public cSubScrBase {
public:
    /* the steps on the way to the picture of the buttons and back */
    enum {
        KEY_STEP_FADE_OUT = 0,
        KEY_STEP_WAIT_OUT = 1,
        KEY_STEP_FADE_IN = 2,
        KEY_STEP_WAIT_IN = 3
    };
    /* the texts of the file, in the order of the items */
    enum {
        TEXT_HELP_KEY = 0x2000,
        TEXT_HELP_BOSS_BAR = 0x2001,
        TEXT_HELP_SOUND = 0x2002,
        TEXT_HELP_VIB = 0x2003,
        TEXT_HELP_DEFAULT = 0x2006,
        TEXT_HELP_BACK = 0x2007
    };
    /* m_Cursor: what the screen does */
    enum {
        STATE_SELECT = 0,
        STATE_KEY_IN = 1, /* fades to the picture of the buttons */
        STATE_KEY = 2,
        STATE_KEY_OUT = 3
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void setDefault();
    void hideAll();

    /* m_ItemNo */
    enum {
        ITEM_KEY = 0,
        ITEM_BOSS_BAR = 1,
        ITEM_SOUND = 2,
        ITEM_VIB = 3,
        ITEM_DEFAULT = 4,
        ITEM_BACK = 5,
        ITEM_NUM = 6
    };

    /* places in m_pWork */
    enum {
        WORK_ITEM = 0,           /* one for each item */
        WORK_BOSS_BAR_OFF = 6,
        WORK_BOSS_BAR_ON = 7,
        WORK_SOUND_MONO = 8,
        WORK_SOUND_STEREO = 9,
        WORK_SOUND_SURROUND = 10,
        WORK_VIB_ON = 11,
        WORK_VIB_OFF = 12,
        WORK_CURSOR = 13,
        WORK_HELP = 14,          /* two: the text at the bottom and its shadow */
        WORK_NUM = 16
    };

    cIDWork *m_pWork[WORK_NUM]; /* 0x80 */
    cIDBase m_Key;              /* 0xC0 the picture of the buttons */
    s8 m_ItemNo;                /* 0x110 */
    s8 field_0x111;             /* 0x111 */
    /* size 0x120 */
};

#endif
