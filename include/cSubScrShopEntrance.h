/* The sub screen in front of the shop: which of the two sides, or out again. */
#ifndef CSUBSCRSHOPENTRANCE_H
#define CSUBSCRSHOPENTRANCE_H

#include "cSubScrBase.h"

class cSubScrShopEntrance : public cSubScrBase {
public:
    enum {
        MODE_RETURN = 1 /* m_Mode: back from another screen; the picture is there at once. GUESS: the name */
    };
    /* m_Cursor: what the screen does */
    enum {
        STATE_IN = 0,
        STATE_SELECT = 1,
        STATE_OUT = 2
    };
    /* m_Select */
    enum {
        SELECT_EXIT = -1,
        SELECT_LEFT = 0,
        SELECT_RIGHT = 1
    };
    enum {
        ALPHA_MAX = 0x80,
        WORK_NUM = 4
    };
    /* places in m_pWork */
    enum {
        WORK_BACK = 0,   /* GUESS: the picture that fades in and out */
        WORK_EXIT = 1,
        WORK_SELECT = 2, /* lies over the side that is chosen */
        WORK_3 = 3       /* shown when the shop was open before */
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    cIDWork *m_pWork[WORK_NUM]; /* 0x80 */
    u8 m_Alpha;                 /* 0x90 */
    s8 m_Select;                /* 0x91 */
    /* size 0xA0 */
};

#endif
