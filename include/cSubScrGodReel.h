/* The sub screen where the blows for the god reel are chosen. */
#ifndef CSUBSCRGODREEL_H
#define CSUBSCRGODREEL_H

#include "cSubScrBase.h"
#include "cCoreSave.h"

class cSubScrGodReel : public cSubScrBase {
public:
    /* m_Cursor: what the screen does */
    enum {
        STATE_PLACE = 0,  /* a place on the reel is chosen */
        STATE_COMMAND = 1 /* the blow for it is chosen */
    };
    enum {
        COLUMN_NUM = 2,
        ROW_NUM = 5, /* the places on the reel */
        PLACE_NUM = COLUMN_NUM * ROW_NUM,
        LINE_NUM = 6, /* the part of the list that is seen */
        COMMAND_NUM = 28,
        ROW_BACK = -1 /* the way out above the first row */
    };

    /* places in m_pWork */
    enum {
        WORK_PLACE_CURSOR = 0,
        WORK_LINE_CURSOR = 1,
        WORK_PLACE = 2,     /* the names on the reel */
        WORK_LINE = 12,     /* the names in the list */
        WORK_BACK = 20,     /* the cursor on the way out */
        WORK_21 = 21,
        WORK_KEY_HELP = 22, /* a text and its shadow */
        WORK_BAR = 24,      /* which part of the list is seen */
        WORK_HELP = 25,     /* the text about the blow, and its shadow */
        WORK_NUM = 27
    };
    /* m_TexNo behind a name */
    enum {
        TEX_COMMAND = 6,
        TEX_EMPTY = 7
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void back();

    cIDWork *m_pWork[WORK_NUM];  /* 0x80 */
    s8 m_Row;                    /* 0xEC */
    s8 m_Column;                 /* 0xED */
    s8 m_Line;                   /* 0xEE */
    s8 m_LineTop;                /* 0xEF */
    s8 m_CommandNum;             /* 0xF0 */
    s8 m_Command[COMMAND_NUM];   /* 0xF1 places in the table of all blows, those that the player has and does not use yet */
    /* size 0x110 */
};

#endif
