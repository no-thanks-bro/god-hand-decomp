/* The gold of the player. */
#ifndef CCOCKPRINTDATA_H
#define CCOCKPRINTDATA_H

#include "types.h"
#include "cCockBase.h"
#include "cIDBase.h"

class cCockPrintData : public cCockBase {
public:
    enum {
        ADD_NUM = 16
    };
    /* the parts of the picture */
    enum {
        WORK_GOLD = 0,
        WORK_ADD = 1,   /* played when gold is won */
        WORK_MESS = 2,
        WORK_MESS_2 = 3,
        WORK_NUM = 4
    };
    /* bits of m_Flag */
    enum {
        FLAG_MESS = 1, /* GUESS: the text WORK_MESS is asked for in this frame */
        FLAG_NO_MESS = 2
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void resetGold(); /* GUESS: the name. The gold is shown at once */

    void setFlag2() { m_Flag |= FLAG_NO_MESS; } /* GUESS: the name */

    u32 m_Gold;                 /* 0x090 without what m_AddID shows */
    cIDWork *m_pWork[WORK_NUM]; /* 0x094 */
    cIDBase m_AddID;            /* 0x0B0 one amount that was won */
    f32 m_AddY[ADD_NUM];        /* 0x100 */
    int m_AddGold[ADD_NUM];     /* 0x140 */
    s16 m_AddWait[ADD_NUM];     /* 0x180 frames until it goes to the others */
    u8 m_AddAlpha[ADD_NUM];     /* 0x1A0 */
    u8 m_IsAdd[ADD_NUM];        /* 0x1B0 */
    u8 m_Flag;                  /* 0x1C0 */
    /* size 0x1D0 */
};

#endif
