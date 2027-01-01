/* What a slot machine shows on the screen, and its stick. */
#ifndef SLOT_ID_H
#define SLOT_ID_H

#include "cIDBase.h"
#include "CustomIDWork.h"
#include "objScroll.h"
#include "string.h"

/* What the parts of the machine that move have in common. GUESS: the names of the types of this file; the game has none for them */
class SlotParts {
public:
    enum {
        FRAMES = 20
    };

    SlotParts() { memset(this, 0, sizeof(SlotParts)); }
    void init(objScroll *pObj) {
        memset(this, 0, sizeof(SlotParts));
        m_pObj = pObj;
    }
    void setStep(int step, int subStep = 0) {
        m_Step = step;
        m_SubStep = subStep;
        m_SubStep2 = 0;
    }
    /* true: the time is over */
    bool countDown() {
        if (m_Timer != 0) {
            m_Timer--;
            return false;
        }
        return true;
    }

    objScroll *m_pObj;       /* 0x00 */
    int m_Step;              /* 0x04 */
    int m_SubStep;           /* 0x08 GUESS */
    int m_SubStep2;          /* 0x0C */
    int m_Timer;             /* 0x10 */
    u8 field_0x14[0x14];     /* 0x14 */
    int m_AddGold;           /* 0x28 so much gold is paid out in each frame, */
    int m_AddNum;            /* 0x2C and so often */
    u8 field_0x30[0x24];     /* 0x30 */
    /* size 0x54 */
};

/* the stick that starts the reels */
class SlotStick : public SlotParts {
public:
    /* m_Step */
    enum {
        STEP_INIT,
        STEP_WAIT,
        STEP_DOWN,
        STEP_DOWN_MOVE,
        STEP_UP,
        STEP_UP_MOVE
    };

    /* its sound, of SE_BLK_ROOM */
    enum {
        SE_DOWN = 0
    };

    /* m_Flag */
    enum {
        FLAG_DOWN = 0 /* the number of a bit: it was pulled */
    };

    SlotStick();
    void initialize(objScroll *pObj);
    void move();

    u32 m_Flag; /* 0x54 */
    /* size 0x58 */
};

/* the numbers and texts */
class SlotId {
public:
    enum {
        ID_DATA_NO = 17, /* eIdData of the file */
        WORK_NUM = 10,
        MESS_WORK_NUM = 2
    };

    /* eIdNo in the file */
    enum {
        ID_SLOT1,
        ID_SLOT2,
        ID_MESS
    };

    /* the texts of the rooms 5 and 6 */
    enum {
        MESS_TICKET = 0x1001,          /* the first prize ticket: where it is exchanged */
        MESS_TICKET_MAX_R005 = 0x1002, /* no more of them can be carried; the same text has another number in each room */
        MESS_TICKET_MAX = 0x1003
    };

    /* m_MessWork */
    enum {
        MESS_WORK_BACK,
        MESS_WORK_TEXT
    };

    /* m_Work */
    enum {
        WORK_CHIP = 0, /* GUESS: this one and the back are always shown */
        WORK_LIGHT = 1,
        WORK_BONUS = 2, /* what the pictures bring; the gold for each of them: */
        WORK_PAYOUT_777 = 3,
        WORK_PAYOUT_BAR = 4,
        WORK_PAYOUT_BELZE = 5,
        WORK_PAYOUT_SHANNON = 6,
        WORK_PAYOUT_ELVIS = 7,
        WORK_PAYOUT_ZAKO = 8,
        WORK_BACK = 9,
        WORK_ALL = WORK_NUM
    };

    /* setLight */
    enum {
        LIGHT_OFF,
        LIGHT_ON,
        LIGHT_FADE
    };

    SlotId();
    void initialize(eIdNo no);
    void release();
    void move();
    void trans();
    void setDisp(int no, bool isDisp);     /* WORK_ALL: all */
    void setMessDisp(int no, bool isDisp); /* MESS_WORK_NUM: all */
    void reset();
    void setLight(u8 type);
    void setGold(int gold) { m_Work[WORK_CHIP].SetNumber(gold); }
    void setBonusDisp(bool isDisp);
    void setPayout777(int number);
    void setPayoutBar(int number);
    void setPayoutBelze(int number);
    void setPayoutShannon(int number);
    void setPayoutElvis(int number);
    void setPayoutZako(int number);
    void setMess(int no, bool isDisp);

    cIDBase m_Id;                           /* 0x000 */
    CustomIDWork m_Work[WORK_NUM];          /* 0x050 */
    cIDBase m_MessId;                       /* 0x530 */
    CustomIDWork m_MessWork[MESS_WORK_NUM]; /* 0x580 */
    u32 *m_pData;                           /* 0x678 */
    /* size 0x680 */
};

#endif
