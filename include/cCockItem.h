/* The things that the player carries, on the screen; only what the rooms use so far. */
#ifndef CCOCKITEM_H
#define CCOCKITEM_H

#include "types.h"
#include "cCockBase.h"

class cCockItem : public cCockBase {
public:
    virtual ~cCockItem();
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void LoadTicket(); /* the pictures of the casino's tickets */
    void setTicketNum(s16 num) { m_TicketNum = num; } /* GUESS: the name */

    u8 field_0x90[0x70]; /* 0x090 */
    int m_TicketNum;     /* 0x100 */
    u8 field_0x104[0xC]; /* 0x104 */
    /* size 0x110: cCockTutorial follows in cCockpit */
};

#endif
