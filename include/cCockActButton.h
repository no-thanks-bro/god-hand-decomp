/* The sign that shows which button does something here, as the one for an item on the ground. */
#ifndef CCOCKACTBUTTON_H
#define CCOCKACTBUTTON_H

#include "types.h"
#include "cCockBase.h"
#include "vec.h"

class cCockActButton : public cCockBase {
public:
    /* values of m_Type */
    enum {
        TYPE_BUTTON_NUM = 4, /* the ones below it are a button each */
        TYPE_TURN = 4,       /* GUESS: a stick that is turned to both sides */
        TYPE_DOWN = 5,       /* an arrow that runs down */
        TYPE_LEFT = 6        /* an arrow that runs to the left */
    };
    /* the parts of the picture */
    enum {
        WORK_ALL = 0,
        WORK_BUTTON = 1, /* one for each button */
        WORK_BUTTON_BACK0 = 5,
        WORK_BUTTON_BACK1 = 6,
        WORK_TEXT0 = 7,
        WORK_TEXT1 = 8,
        WORK_TURN_BACK = 9,
        WORK_TURN = 10,
        WORK_DOWN = 11,
        WORK_LEFT = 12,
        WORK_NUM = 13
    };
    /* bits of m_Flag */
    enum {
        FLAG_ON = 0x1
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();

    int field_0x90;             /* 0x90 */
    u8 m_Flag;                  /* 0x94 */
    u8 m_Type;                  /* 0x95 */
    cVec m_Pos;                 /* 0xA0 the place of WORK_ALL */
    cIDWork *m_pWork[WORK_NUM]; /* 0xB0 */
    int m_MessNo;               /* 0xE4 -1: no text */
    /* size 0xF0 */
};

#endif
