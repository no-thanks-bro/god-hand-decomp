/* The reels of the two slot machines. */
#ifndef SLOT_REEL_H
#define SLOT_REEL_H

#include "bit.h"
#include "slot_id.h"
#include "types.h"
#include "vec.h"

/* the buttons of both machines, in m_Push of KEY_INFO */
#define KEY_SLOT_STOP_L 0x0000000400000000UL
#define KEY_SLOT_STOP_S 0x0000000100000000UL
#define KEY_SLOT_STOP_R 0x0000000800000000UL
#define KEY_SLOT_BET 0x0000000400000000UL
#define KEY_SLOT_CANCEL 0x0000000200000000UL /* takes a coin back, or ends the game */
#define KEY_SLOT_START 0x0002200802000000UL
#define KEY_SLOT_HELP 0x0000010000000000UL /* shows what the pictures bring */
#define KEY_SLOT_HELP_CLOSE 0x0000033F00000000UL
#define KEY_SLOT_ANY 0x0000000F00000000UL

class SlotReelBase : public SlotParts {
public:
    enum {
        PATT_MAX = 21, /* pictures on a reel */
        ROW_NUM = 3
    };

    /* the pictures that can be seen; that in the middle is the one where the reel stands */
    enum {
        ROW_NEXT,
        ROW_NOW,
        ROW_LAST
    };

    /* the names stand in the test menu of Slot1; GUESS: the two of the chance, which that menu does not have */
    enum ePattId {
        PATT_777,
        PATT_BAR,
        PATT_BELZE,
        PATT_SHANNON,
        PATT_ELVIS,
        PATT_ZAKO,
        PATT_CHANCE,
        PATT_CHANCE_END,
        PATT_TREASURE,
        PATT_ANY /* GUESS: no picture is asked for */
    };

    /* m_Step of both reels */
    enum {
        STEP_INIT,
        STEP_WAIT,
        STEP_START,
        STEP_ROT,
        STEP_STOP,      /* looks for the picture where the reel stops */
        STEP_STOP_WAIT, /* until it is there */
        STEP_END
    };

    /* numbers of the bits of m_Flag of both reels */
    enum {
        FLAG_READY = 0,
        FLAG_ROT = 1,
        FLAG_STOP = 2,
        FLAG_FREE = 3 /* GUESS: the picture is not chosen */
    };

    /* GUESS: the names of all functions of these classes */
    SlotReelBase();
    void initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum);
    bool getPos(cVec &pos);
    void clearPatt();
    void updatePatt();
    void setSpeed(f32 speed);
    void addSpeed(f32 add, f32 max);
    f32 getAngle(); /* in degrees, 0 to 360 */

    /* the number of a picture further on, and back */
    static int addNo(int no, int add) {
        no += add;
        if (no >= PATT_MAX) {
            no -= PATT_MAX;
        }
        return no;
    }
    static int subNo(int no, int sub) {
        no -= sub;
        if (no < 0) {
            no += PATT_MAX;
        }
        return no;
    }
    f32 getAngleTo(const f32 &angle) {
        f32 now = getAngle();
        if (angle - now >= 0.0f) {
            return angle - now;
        }
        return angle + 360.0f - now;
    }

    ePattId m_Patt[PATT_MAX]; /* 0x54 */
    ePattId m_NextPatt;       /* 0xA8 */
    ePattId m_NowPatt;        /* 0xAC */
    ePattId m_LastPatt;       /* 0xB0 */
    u16 m_PattNum;            /* 0xB4 */
    f32 m_Speed;              /* 0xB8 for each frame */
    /* size 0xBC */
};

/* a reel of Slot1 */
class SlotReel1 : public SlotReelBase {
public:
    SlotReel1();
    void initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum);
    void move();

    bool isStopSet(int row) { return m_StopPatt[row] != PATT_ANY; }
    bool isStopPatt(int row) { return isStopSet(row) && !bitTest(m_Flag, FLAG_FREE); }
    /* the three pictures that are seen when the reel stops at no */
    void setResult(int no) {
        int line = no + 1;
        if (line >= PATT_MAX) {
            line -= PATT_MAX;
        }
        m_ResultPatt[ROW_NEXT] = m_Patt[line];
        m_ResultPatt[ROW_NOW] = m_Patt[no];
        line = no - 1;
        if (line < 0) {
            line += PATT_MAX;
        }
        m_ResultPatt[ROW_LAST] = m_Patt[line];
    }

    f32 m_SpeedMax;                       /* 0x0BC */
    u32 m_Flag;                           /* 0x0C0 */
    ePattId m_StopPatt[ROW_NUM];         /* 0x0C4 the picture that is to be seen in each row */
    ePattId m_NgPatt[ROW_NUM][ROW_NUM]; /* 0x0D0 those that must not be there, for each row */
    ePattId m_ResultPatt[ROW_NUM];       /* 0x0F4 */
    f32 m_StopAngle;                      /* 0x100 */
    u16 m_SlipNum;                        /* 0x104 so many pictures the reel can go on */
    /* size 0x108 */
};

/* a reel of Slot2 */
class SlotReel2 : public SlotReelBase {
public:
    SlotReel2();
    void initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum);
    void move();

    bool isStopPatt(int no) { return m_Patt[no] == m_StopPatt; }
    int isNgPatt(int no) {
        int ret = false;
        for (int i = 0; i < ROW_NUM; i++) {
            if (m_NgPatt[i] == m_Patt[no]) {
                ret = true;
                break;
            }
        }
        return ret;
    }

    void setStop(ePattId patt, u8 row) {
        m_StopRow = row;
        m_StopPatt = patt;
    }

    f32 m_SpeedMax;                 /* 0xBC */
    u32 m_Flag;                     /* 0xC0 */
    ePattId m_StopPatt;             /* 0xC4 */
    u8 m_StopRow;                  /* 0xC8 the row for m_StopPatt */
    ePattId m_NgPatt[ROW_NUM];     /* 0xCC those that must not be in any row */
    ePattId m_ResultPatt[ROW_NUM]; /* 0xD8 */
    f32 m_StopAngle;                /* 0xE4 */
    /* size 0xE8 */
};

/* What the two slot machines have in common. GUESS: the name */
class SlotMachine : public SlotParts {
public:
    enum {
        REEL_L, /* m_Reel, and the button of each reel */
        REEL_S,
        REEL_R,
        REEL_NUM
    };

    enum {
        PAYOUT_NUM = 14,
        BET_MAX = 3,  /* one coin: the line in the middle, two: the three rows, three: all lines */
        LINE_NUM = 5, /* the three rows and the two diagonals */
        PAY_GOLD_LARGE = 100, /* so much is paid out in each frame */
        PAY_GOLD_SMALL = 10,
        TICKET_MAX = 9, /* prize tickets that can be carried */
        TEST_GOLD = 1000, /* KEY_TEST_GOLD */
        TEST_PATT_NUM = 8 /* the lines "ATARI" of the test menu */
    };

    /* m_Step */
    enum {
        STEP_BET,
        STEP_START,
        STEP_ROT, /* Slot1: the reels turn until they are stopped; Slot2: they stop one after the other */
        STEP_PRIZE,
        STEP_END,
        STEP_NUM
    };

    /* m_SubStep of STEP_BET */
    enum {
        BET_INIT,
        BET_WAIT,
        BET_HELP_OPEN,
        BET_HELP,
        BET_HELP_CLOSE
    };

    /* m_SubStep of STEP_START */
    enum {
        START_INIT,
        START_REEL_L,
        START_REEL_S,
        START_REEL_R,
        START_WAIT /* until all of them turn */
    };

    /* m_SubStep of STEP_END */
    enum {
        END_INIT,
        END_WAIT
    };

    /* m_SubStep2 of STEP_PRIZE: gold */
    enum {
        PAY_INIT,
        PAY_START,
        PAY_MOVE,
        PAY_END
    };

    /* m_SubStep2 of STEP_PRIZE: PATT_TREASURE brings a prize ticket */
    enum {
        TICKET_INIT,
        TICKET_START,
        TICKET_ADD,
        TICKET_MESS, /* SlotId::MESS_TICKET, only for the first one */
        TICKET_CHECK_MAX,
        TICKET_MAX_MESS, /* SlotId::MESS_TICKET_MAX */
        TICKET_END
    };

    /* m_Payout: the price of a coin, what the pictures bring, how seldom they are drawn */
    enum {
        PAYOUT_PRICE = 0,
        PAYOUT_777 = 1,
        PAYOUT_BAR = 2,
        PAYOUT_BELZE = 3,
        PAYOUT_SHANNON = 4,
        PAYOUT_ELVIS = 5,
        PAYOUT_ZAKO = 6,
        PAYOUT_RATE_777 = 7,
        PAYOUT_RATE_TREASURE = 8,
        PAYOUT_RATE_BAR = 9,
        PAYOUT_RATE_OTHER = 10 /* for the four others together; nothing asks for the three numbers behind it */
    };

    /* the lights that blink: a counter with these bits */
    enum {
        BLINK_MOVE = 0x8000,
        BLINK_DISP = 0x4000,
        BLINK_COUNT = 0x3FFF,
        BLINK_NO_SHIFT = 11, /* those with several places: the number of the place */
        BLINK_NO = 7,
        BLINK_NO_COUNT = 0x3FF,
        BLINK_TIME = 8 /* frames until it changes */
    };

    /* the sounds, of SE_BLK_2; SE_BLK_2 0 is that of the stick */
    enum {
        SE_ROT = 1,
        SE_PRIZE = 2
    };

    /* eBgmReqNo */
    enum {
        BGM_PLAY = 49,
        BGM_BIG_PRIZE = 50, /* PATT_777 and PATT_TREASURE */
        BGM_PRIZE = 51      /* PATT_BAR */
    };
};

#endif
