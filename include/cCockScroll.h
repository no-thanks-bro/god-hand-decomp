/* A line of text that runs over the screen. */
#ifndef CCOCKSCROLL_H
#define CCOCKSCROLL_H

#include "types.h"
#include "cCockBase.h"
#include "cIDBase.h"

struct cIDWork;

class cCockScroll : public cCockBase {
public:
    virtual void systemInit();
    virtual void roomInit();
    void OnScroll(u16 no, u16 type); /* one more line; four can wait */
    virtual void move();
    virtual void trans();
    /* GUESS: the names of both */
    void setFlag1() { m_Flag |= 1; }
    void setFlag2() { m_Flag |= 2; }

    cIDWork *m_pWork[4];   /* 0x090 the parts of the picture */
    cIDBase m_TextID;      /* 0x0A0 */
    u16 m_MessNo[4];       /* 0x0F0 the lines that wait */
    u8 field_0xf8[0x8];    /* 0x0F8 */
    s16 m_MessNum;         /* 0x100 */
    u8 field_0x102[0x2];   /* 0x102 */
    u8 m_Flag;             /* 0x104 */
    /* size 0x110 */
};

#endif
