/* The sub screen with the options, during the game. */
#ifndef CSUBSCROPTION_H
#define CSUBSCROPTION_H

#include "cSubScrBase.h"

class cSubScrOption : public cSubScrBase {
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
        TEXT_HELP = 0x2000,
        TEXT_HELP_QUIT = 0x2008 /* "Would you really like to reset?" */
    };
    /* m_Cursor: what the screen does */
    enum {
        STATE_SELECT = 0,
        STATE_KEY_IN = 1, /* fades to the picture of the buttons */
        STATE_KEY = 2,
        STATE_KEY_OUT = 3,
        STATE_QUIT = 4 /* the question whether the game shall end */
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
        ITEM_LOAD = 4,
        ITEM_QUIT = 5,
        ITEM_DEFAULT = 6,
        ITEM_BACK = 7,
        ITEM_NUM = 8
    };

    /* places in m_pWork */
    enum {
        WORK_ITEM = 0,           /* one for each item */
        WORK_BOSS_BAR_OFF = 8,
        WORK_BOSS_BAR_ON = 9,
        WORK_SOUND_STEREO = 10,
        WORK_SOUND_MONO = 11,
        WORK_SOUND_SURROUND = 12,
        WORK_VIB_ON = 13,
        WORK_VIB_OFF = 14,
        WORK_CURSOR = 15,
        WORK_HELP = 16,          /* two: the text at the bottom and its shadow */
        WORK_QUIT = 18,          /* the question */
        WORK_QUIT_SHADOW = 19,
        WORK_BACK = 20,          /* GUESS: two: the name of the button that leads back */
        WORK_ANSWER_YES = 22,
        WORK_ANSWER_NO = 23,
        WORK_NUM = 24
    };
    /* m_AnswerNo */
    enum {
        ANSWER_YES = 0,
        ANSWER_NO = 1
    };

    cIDWork *m_pWork[WORK_NUM]; /* 0x80 */
    cIDBase m_Key;              /* 0xE0 the picture of the buttons */
    s8 m_ItemNo;                /* 0x130 */
    s8 m_AnswerNo;              /* 0x131 */
    /* size 0x140 */
};

#endif
