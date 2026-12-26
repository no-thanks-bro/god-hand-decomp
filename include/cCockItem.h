/* The things that the player carries, on the screen: keys, and the tickets of the casino. */
#ifndef CCOCKITEM_H
#define CCOCKITEM_H

#include "types.h"
#include "cCockBase.h"
#include "cDvd.h"

class cCockItem : public cCockBase {
public:
    /* the parts of the picture */
    enum {
        WORK_KEY_CARD = 0,
        WORK_KEY = 1,
        WORK_NUM = 2
    };
    /* the parts of m_TicketID */
    enum {
        TICKET_WORK_NUM = 0,
        TICKET_WORK_NUM2 = 1 /* the same number, while m_IsTicketNum2 is set */
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void roomExit();   /* GUESS: the name */
    void LoadTicket(); /* the pictures of the casino's tickets */
    void setTicketNum(s16 num) { m_TicketNum = num; } /* GUESS: the name */

    void *m_pTicketData;        /* 0x90 the file with the pictures of the tickets */
    eDvdId m_DvdId;             /* 0x94 */
    int field_0x98;             /* 0x98 */
    cIDWork *m_pWork[WORK_NUM]; /* 0x9C */
    cIDBase m_TicketID;         /* 0xB0 */
    int m_TicketNum;            /* 0x100 */
    u8 m_IsTicketNum2;          /* 0x104 */
    /* size 0x110 */
};

#endif
