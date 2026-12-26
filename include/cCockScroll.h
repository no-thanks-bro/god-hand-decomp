/* A line of text that runs over the screen. */
#ifndef CCOCKSCROLL_H
#define CCOCKSCROLL_H

#include "types.h"
#include "cCockBase.h"
#include "cIDBase.h"

struct cIDWork;

class cCockScroll : public cCockBase {
public:
    enum {
        MESS_NUM = 4,
        WORK_NUM = 4
    };
    /* the parts of the picture */
    enum {
        WORK_ROOT = 0,
        WORK_BOARD = 1, /* unrolls to the right */
        WORK_TEXT = 2,
        WORK_TITLE = 3
    };
    /* m_Type; the kind of the line */
    enum {
        TYPE_0 = 0, /* its picture is m_ID */
        TYPE_1 = 1  /* m_OtherID */
    };
    /* bits of m_Flag */
    enum {
        FLAG_LOW = 1, /* GUESS: something else stands in its place: the line comes lower */
        FLAG_2 = 2
    };
    /* m_State */
    enum {
        STATE_WAIT = 0,
        STATE_IN = 1,
        STATE_BOARD_IN = 2,
        STATE_TEXT = 3,
        STATE_BOARD_OUT = 4,
        STATE_OUT = 5,
        STATE_NEXT = 6
    };
    enum {
        TEXT_TIME = 90
    };

    virtual void systemInit();
    virtual void roomInit();
    void reset(); /* GUESS: the name */
    void OnScroll(u16 no, u16 type); /* one more line; four can wait */
    virtual void move();
    virtual void trans();
    /* GUESS: the names of both */
    void setFlag1() { m_Flag |= FLAG_LOW; }
    void setFlag2() { m_Flag |= FLAG_2; }

    void clearState() { /* GUESS: the name */
        m_State = STATE_WAIT;
        field_0x7a = 0;
        field_0x7b = 0;
        field_0x7c = 0;
    }

    cIDWork *m_pWork[WORK_NUM]; /* 0x090 */
    cIDBase m_OtherID;          /* 0x0A0 */
    s16 m_MessNo[MESS_NUM];     /* 0x0F0 the lines that wait, the first one is shown */
    u16 m_Type[MESS_NUM];       /* 0x0F8 */
    s16 m_MessNum;              /* 0x100 */
    s16 m_Timer;                /* 0x102 */
    u8 m_Flag;                  /* 0x104 */
    /* size 0x110 */
};

#endif
