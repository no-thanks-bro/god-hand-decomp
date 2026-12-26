/* The sub screen with the films that can be seen once the game is finished. */
#ifndef CSUBSCRBONUS_H
#define CSUBSCRBONUS_H

#include "cSubScrBase.h"

class cSubScrBonus : public cSubScrBase {
public:
    enum {
        MOVIE_NUM = 4,
        WORK_NUM = 15
    };
    /* places in m_pWork */
    enum {
        WORK_CURSOR = 0,  /* one for each film */
        WORK_PICTURE = 4, /* GUESS: of each film */
        WORK_NAME = 8,    /* GUESS: of each film */
        WORK_LOCKED = 12  /* GUESS: three, over the films that cannot be seen */
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void back();

    cIDWork *m_pWork[WORK_NUM]; /* 0x80 */
    s8 m_MovieNo;               /* 0xBC */
    /* size 0xC0 */
};

#endif
