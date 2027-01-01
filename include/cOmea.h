/* A treasure box of the casino: it costs a ticket, and what is in it is left to chance. */
#ifndef COMEA_H
#define COMEA_H

#include "types.h"
#include "cOmBase.h"

class cOmea : public cOmBase {
public:
    enum {
        R0_WAIT,
        R0_OPEN,
        R0_DAMAGE,
        R0_CLOSE,
        R0_DIE
    };
    /* values of m_Rno1 in R0_open */
    enum {
        OPEN_LID,
        OPEN_ITEM,
        OPEN_SCROLL, /* a scroll or a reel comes out */
        OPEN_GET,
        OPEN_WAIT,
        OPEN_END = 10
    };
    /* values of m_Rno1 in R0_close */
    enum {
        CLOSE_LID,
        CLOSE_END
    };
    enum { PARTS_LID = 1 };
    enum { BOX_OPEN = 0 }; /* number of the bit in m_BoxFlag: it cannot be opened now */
    enum {
        ITEM_REEL = 0x900, /* and the eCommandNo */
        ITEM_REEL_END = 0x940,
        ITEM_SKILL_END = 0xB00
    };

    cOmea();
    virtual ~cOmea();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_open();
    void R0_damage(); /* GUESS: the name, it does nothing */
    void R0_close();
    void R0_die();
    void ChkTreasureBox(); /* the player stands in front of it and has a ticket: he may open it */
    static void actOpen(cOmea *pObj);
    /* true: the time is over. GUESS: the name */
    bool stepTimer() {
        if (m_Timer) {
            m_Timer--;
            return false;
        }
        return true;
    }

    u32 m_BoxFlag;      /* 0x600 */
    int m_Item;         /* 0x604 eObjId of what is in it */
    cOmBase *m_pScroll; /* 0x608 what rises out of it */
    int m_Timer;        /* 0x60C */
    /* size 0x610 */
};

#endif
