/* The dog race of the casino. */
#ifndef DOGRACE_H
#define DOGRACE_H

#include "cSceAtManager.h"
#include "types.h"
#include "DogRaceDog.h"
#include "DogRaceId.h"
#include "slot_id.h"
#include "vec.h"

class cCamera;
class objScroll;

/* GUESS: the names of all but Initialize and SetActBtn */
class DogRace : public SlotParts {
public:
    enum {
        DOG_NUM = 5,
        DOG_KIND_NUM = 5, /* so many dogs can stand in each lane */
        SE_NUM = 3,
        BET_UNIT = 500,
        BET_MAX = 1000,
        BET_MAX_CLEAR = 2000, /* when CLEAR_STAGE was played through */
        CLEAR_STAGE = 5,
        PAY_GOLD = 10,       /* so much is paid out in each frame */
        TEST_GOLD = 1000,    /* KEY_TEST_GOLD */
        LAYER_RACE = 1       /* the scroll layer of the track, only shown in the game */
    };

    /* m_Step */
    enum {
        STEP_BET,
        STEP_RACE,
        STEP_RESULT,
        STEP_END,
        STEP_NUM
    };

    /* m_SubStep of STEP_BET */
    enum {
        BET_INIT,
        BET_FADE,
        BET_SELECT,
        BET_CANCEL,
        BET_GOLD,
        BET_END
    };

    /* m_SubStep of STEP_RACE */
    enum {
        RACE_INIT,
        RACE_FADE,
        RACE_COUNT,
        RACE_RUN,
        RACE_FIRST, /* the first dog is in the goal */
        RACE_LAST,  /* until all of them are */
        RACE_END
    };

    /* m_SubStep of STEP_RESULT */
    enum {
        RESULT_INIT,
        RESULT_FADE,
        RESULT_WAIT,
        RESULT_GOLD,
        RESULT_KEY,
        RESULT_END
    };

    /* m_Flag: numbers of the bits */
    enum {
        FLAG_END = 0,
        FLAG_DOOR_OPEN = 1, /* DOG_NUM of them */
        FLAG_DOOR_MOVE = 6, /* DOG_NUM of them */
        FLAG_SPURT_SE = 11,
        FLAG_NUM = 32
    };

    /* m_Se */
    enum {
        SE_NOISE,
        SE_START,
        SE_SPURT
    };

    /* the sounds, of SE_BLK_ROOM */
    enum {
        SE_NO_DOOR = 0,
        SE_NO_NOISE = 1,
        SE_NO_START = 2,
        SE_NO_SPURT = 3
    };

    DogRace();
    void Initialize();
    void init();
    void release();
    /* GUESS: the name */
    bool isInFront() { return g_SceAt.isHit(m_AtNo, SCE_HIT_IN); }
    void SetActBtn();
    static int startTask(DogRace *pRace);
    static void mainTask(DogRace *pRace);
    void move();
    void moveBet();
    void moveRace();
    void moveResult();
    void moveEnd();
    void setCamera(cVec pos, cVec target);
    void moveCamera();
    void resetCamera();
    void moveSpurt();
    void moveStart();
    void moveFall();
    void openDoor(u16 no, bool isMove);
    void closeDoor(u16 no, bool isMove);
    void moveDoor();
    DogRaceDog *getRank(u8 rank); /* 0: the first one at this moment */
    void checkGoal();
    void checkSpurtSe();
    void moveTestKey();

    bool ckFlag(u32 no) {
        if (no >= FLAG_NUM) {
            return false;
        }
        return ((s64)m_Flag >> no) & 1;
    }
    void setFlag(u32 no) {
        if (no < FLAG_NUM) {
            m_Flag |= 1UL << no;
        }
    }
    void clearFlag(u32 no) {
        if (no < FLAG_NUM) {
            m_Flag &= ~(1UL << no);
        }
    }

    u32 m_Flag;                      /* 0x0054 */
    int m_PayNum;                    /* 0x0058 so often PAY_GOLD is still paid out */
    DogRaceDog m_Dog[DOG_NUM];       /* 0x005C */
    DogRaceDog *m_pGoal[DOG_NUM];    /* 0x019C in the order in which they came in */
    u16 m_AtNo;                      /* 0x01B0 the place in front of the machine */
    int m_Select;                    /* 0x01B4 the dog of the player */
    int m_Bet;                       /* 0x01B8 */
    int m_BetMax;                    /* 0x01BC */
    int m_WinGold;                   /* 0x01C0 */
    objScroll *m_pDoor[DOG_NUM * 2]; /* 0x01C4 for each lane the right one and the left one */
    objScroll *m_pStart[DOG_NUM];    /* 0x01EC here the dogs start */
    cCamera *m_pCamera;              /* 0x0200 */
    DogRaceBetId m_BetId;            /* 0x0210 */
    DogRaceStartId m_StartId;        /* 0x1840 */
    DogRaceResultId m_ResultId;      /* 0x1B90 */
    int m_Se[SE_NUM];                /* 0x2A00 */
    u32 *m_pData;                    /* 0x2A0C */
    /* size 0x2A10 */
};

#endif
