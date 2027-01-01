/* The words for a lost game, and the question whether to go on. */
#ifndef CCOCKGAMEOVER_H
#define CCOCKGAMEOVER_H

#include "types.h"
#include "cCockBase.h"
#include "CustomIDWork.h"

class cCockGameOver : public cCockBase {
public:
    /* the parts of the picture */
    enum {
        WORK_ALL = 0,
        WORK_BACK = 1,
        WORK_YES = 2,        /* the answer that is chosen */
        WORK_NO = 3,
        WORK_TITLE = 4,
        WORK_YES_DECIDE = 5,
        WORK_NO_DECIDE = 6,
        WORK_QUESTION = 7,
        WORK_BUTTON = 8,
        WORK_END = 9,
        WORK_10 = 10,
        WORK_NUM = 11
    };
    /* values of m_Step */
    enum {
        STEP_TITLE = 0,  /* the title grows */
        STEP_SELECT = 1,
        STEP_FADE = 2,
        STEP_END = 3
    };
    enum {
        COLISEUM_WORK_NUM = 5
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void moveTitle(); /* GUESS: the names of these four; one for each step */
    void moveSelect();
    void moveFade();
    void moveColiseum(); /* the words for a lost battle of the arena */

    bool isEnd() const { if (m_Step == STEP_END) { return true; } return false; } /* GUESS: the name */

    u8 m_IsYes;                                     /* 0x090 */
    u16 m_Step;                                     /* 0x092 */
    cIDWork *m_pWork[WORK_NUM];                     /* 0x094 */
    int field_0x0c0;                                /* 0x0C0 */
    cIDBase m_ColiseumID;                           /* 0x0D0 */
    CustomIDWork m_ColiseumWork[COLISEUM_WORK_NUM]; /* 0x120 */
    s8 m_ColiseumStep;                              /* 0x38C */
    int m_ColiseumTimer;                            /* 0x390 */
    /* size 0x3A0 */
};

#endif
