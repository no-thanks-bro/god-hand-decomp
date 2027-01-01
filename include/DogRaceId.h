/* What the dog race of the casino shows on the screen. */
#ifndef DOGRACEID_H
#define DOGRACEID_H

#include "types.h"
#include "cIDBase.h"
#include "bit.h"
#include "CustomIDWork.h"
#include "vec.h"

/* GUESS: the names of the classes and functions of this file; the game has none for them */

enum {
    ID_DATA_DOG_RACE = 20 /* eIdData of the file */
};

/* eIdNo in the file */
enum {
    ID_DOG_RACE_BET,
    ID_DOG_RACE_RESULT,
    ID_DOG_RACE_START
};

/* the choice of a dog and of the money */
class DogRaceBetId {
public:
    enum {
        DOG_NUM = 5,
        ODDS_MAX = 999
    };

    /* m_Work */
    enum {
        WORK_CURSOR_LINE = 0,
        WORK_NEVER = 8, /* never shown */
        WORK_NAME = 9,  /* DOG_NUM of them */
        WORK_ODDS = 14, /* two for each dog, a picture lies between the pairs */
        WORK_SELECT_HELP = 29,
        WORK_BET_HELP = 30,
        WORK_BET_BACK = 31,
        WORK_BET = 32,
        WORK_BET_UNIT = 33,
        WORK_BET_UP = 34, /* the arrows */
        WORK_BET_DOWN = 35,
        WORK_CURSOR = 36,
        WORK_GOLD = 37,
        WORK_NAME_LIGHT = 38, /* DOG_NUM of them */
        WORK_SELECT_HELP_LIGHT = 43,
        WORK_BET_HELP_LIGHT = 44,
        WORK_NUM = 45
    };

    /* texts of the room */
    enum {
        MESS_SELECT = 0x101A, /* "select a chihuahua" */
        MESS_BET = 0x101B     /* "place your bet" */
    };

    /* setPage */
    enum {
        PAGE_SELECT,
        PAGE_BET,
        PAGE_NONE
    };

    DogRaceBetId();
    void initialize();
    void release();
    void move();
    void trans();
    void setDisp(int no, bool isDisp); /* WORK_NUM: all */
    void setSelect(u16 no);
    void setName(u16 no, int mess);
    void setOdds(u16 no, int odds); /* in tenths */
    void setPage(u8 page);
    void setBet(int gold);
    void setBetMax(int gold);
    void setGold(int gold);
    void setCursorMove(bool isMove);
    void setArrowMove(bool isMove);

    int field_0x00;                /* 0x0000 */
    cIDBase m_Id;                  /* 0x0010 */
    CustomIDWork m_Work[WORK_NUM]; /* 0x0060 */
    int m_BetMax;                  /* 0x162C */
    /* size 0x1630 */
};

/* the start, and the mark above the dog of the player */
class DogRaceStartId {
public:
    /* m_Work */
    enum {
        WORK_3,
        WORK_2,
        WORK_1,
        WORK_GO,
        WORK_GOAL,
        WORK_MARK,
        WORK_NUM
    };

    /* number of the bit of m_Flag */
    enum {
        FLAG_COUNT = 0
    };

    /* setGoal */
    enum {
        GOAL_OFF,
        GOAL_ON,
        GOAL_IN,
        GOAL_OUT
    };

    DogRaceStartId();
    void initialize();
    void release();
    void move();
    void trans();
    void setDisp(int no, bool isDisp); /* WORK_NUM: all */
    void startCount();
    void resetCount();
    void moveCount();
    void setGoal(u8 type);
    void setMark(const cVec &pos, bool isDisp);

    bool isCountEnd() { return !bitTest(m_Flag, FLAG_COUNT); }

    u32 m_Flag;                    /* 0x000 */
    cIDBase m_Id;                  /* 0x010 */
    CustomIDWork m_Work[WORK_NUM]; /* 0x060 */
    int m_Step;                    /* 0x348 */
    int m_Timer;                   /* 0x34C */
    /* size 0x350 */
};

/* the result */
class DogRaceResultId {
public:
    enum {
        DOG_NUM = 5
    };

    /* m_Work */
    enum {
        WORK_NEVER = 0, /* never shown */
        WORK_DOG = 6,   /* DOG_NUM of them, moved to the place of each dog */
        WORK_NAME = 12, /* DOG_NUM of them */
        WORK_WIN_GOLD = 18,
        WORK_GOLD = 20,
        WORK_WIN = 21,
        WORK_LOSE = 22,
        WORK_NAME_LIGHT = 23, /* DOG_NUM of them */
        WORK_CURSOR = 28,
        WORK_NUM = 29
    };

    DogRaceResultId();
    void initialize();
    void release();
    void move();
    void trans();
    void setDisp(int no, bool isDisp); /* WORK_NUM: all */
    void setWinGold(int gold);
    void setGold(int gold);
    void setResult(bool isDisp, bool isWin);
    void setRank(u8 rank, u8 no, int mess);
    void setCursor(u16 rank);
    void setCursorMove(bool isMove);

    int field_0x00;                /* 0x000 */
    cIDBase m_Id;                  /* 0x010 */
    CustomIDWork m_Work[WORK_NUM]; /* 0x060 */
    /* size 0xE70 */
};

#endif
