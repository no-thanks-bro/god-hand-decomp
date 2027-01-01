/* The sub screen with the map of the stage; also where the player goes on after a room is lost. */
#ifndef CSUBSCRMAP_H
#define CSUBSCRMAP_H

#include "cSubScrBase.h"
#include "cRoomSave.h"

class cSubScrMap : public cSubScrBase {
public:
    /* m_Mode */
    enum {
        MODE_MENU = 0,   /* only to look at */
        MODE_CLEAR = 1,  /* a stage is over */
        MODE_CASINO = 2, /* a door out of the casino or into it */
        MODE_CASINO_SAVE = 3 /* the same again, after the game was saved */
    };
    /* m_Cursor2 with MODE_CLEAR */
    enum {
        STEP_START = 0,
        STEP_CLEAR = 1, /* the stage that is over is crossed out */
        STEP_PL = 2,    /* the player goes on to the next one */
        STEP_PL_END = 3,
        STEP_END = 4
    };
    /* m_Cursor3 with STEP_CLEAR */
    enum {
        CLEAR_START = 0,
        CLEAR_LINE = 1,
        CLEAR_LINE2 = 2,
        CLEAR_SHOW = 3,
        CLEAR_END = 4
    };
    /* m_Cursor3 with STEP_PL */
    enum {
        PL_START = 0,
        PL_MOVE = 1,
        PL_SELECT = 2,
        PL_SELECT_END = 3,
        PL_END = 4
    };
    /* m_Select */
    enum {
        SELECT_SAVE = 0,
        SELECT_NEXT = 1, /* to the next stage, or back where the player came from */
        SELECT_CASINO2 = 2,
        SELECT_CASINO = 3,
        SELECT_NUM = 4
    };
    enum {
        STAGE_NUM = 8,
        ROOM_CASINO = 0
    };
    /* places in m_pWork */
    enum {
        WORK_PL = 0,         /* where the player is */
        WORK_ROUTE = 1,      /* the ways to stages 1 to 4; stage 5 has two */
        WORK_STAGE = 9,      /* a mark on each stage */
        WORK_SELECT = 17,    /* the choice */
        WORK_SELECT_CURSOR = 18,
        WORK_SELECT_HELP = 19, /* for each line of the choice */
        WORK_BACK = 23,      /* it moves on and on */
        WORK_GOLD = 24,
        WORK_MESS = 25,      /* the name of the place, and its shadow */
        WORK_KEY_HELP = 27,
        WORK_NUM = 28
    };
    enum { ROOM_NO_NONE = 0xFFFF }; /* m_RoomNo: not chosen */
    /* the pictures in the file of the screen */
    enum {
        TEX_LINE = 4,
        TEX_LINE2 = 5
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void openMenu();
    void openClear();
    void openCasino();
    void moveMenu();
    void moveClear();
    void moveClearStage();
    void moveClearPl();
    void transClear();
    void moveCasino();
    void controlMenu();
    void controlClear();
    void controlCasino();
    void setNextStage(); /* m_RoomNo becomes the first room of the first stage that is not over */

    cIDWork *m_pWork[WORK_NUM]; /* 0x080 */
    s8 m_Stage;                 /* 0x0F0 the last one that is over */
    cVec m_Line;                /* 0x100 x, y: where the line begins; z: how much of it is seen, 0 to 1 */
    cVec m_Line2;               /* 0x110 */
    f32 m_RateFrom;             /* 0x120 places on the way of the player: where he is */
    f32 m_RateTo;               /* 0x124 and where he goes */
    f32 m_PlX;                  /* 0x128 */
    f32 m_PlY;                  /* 0x12C */
    s16 m_Select;               /* 0x130 */
    u8 m_IsCasino;              /* 0x132 the player is shown at the casino */
    u16 m_RoomNo;               /* 0x134 where the player goes */
    u16 m_CasinoPos;            /* 0x136 the place in the casino */
    cRoomJump m_RoomJump;       /* 0x138 */
    u8 field_0x13c[0x14];       /* 0x13C */
    /* size 0x150 */
};

#endif
