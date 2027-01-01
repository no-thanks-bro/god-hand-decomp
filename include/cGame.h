/* One frame of the game after the other. */
#ifndef CGAME_H
#define CGAME_H

#include "types.h"
#include "objId.h"
#include "PathFinding.h"

/* GUESS: the name of the type; its use is not known */
struct GAME_WORK {
    u32 field_0x0; /* 0x0 0xFFFF: free */
    int field_0x4; /* 0x4 */
    int field_0x8; /* 0x8 */
};

class cGame {
public:
    /* m_Step */
    enum {
        STEP_GAME_INIT = 0,
        STEP_SYSTEM_INIT = 1,
        STEP_STAGE_INIT = 2,
        STEP_ROOM_INIT = 3,
        STEP_LOOP = 4,
        STEP_ROOM_EXIT = 5
    };
    enum { WORK_NUM = 32 };
    enum { PATH_CHECK_NUM = 2 }; /* lines in a frame */

    cGame();
    void init();
    void setStep(u8 step) { /* GUESS: the name */
        m_Step = step;
        m_ExitStep = 0;
        field_0x002 = 0;
        field_0x003 = 0;
    }
    void gameInit();
    void systemInit();
    void stageInit();
    void allocObj(u16 roomNo); /* the memory for the objects of the room */
    void roomInit();
    void gameLoop();
    void roomExit();
    void setReleaseActiveHeap(int);
    int isReleaseActiveHeap();
    void clearWork();
    void waitDisc(); /* as long as the disc cannot be read */
    void waitPad();  /* as long as the controller is not connected */
    void checkPath(); /* closes the ways that something stands in */
    u16 getContinueNum() const { return m_ContinueNum; } /* GUESS: the name */
    bool canOpenSubScr() const { return m_NoSubScrTime == 0; } /* GUESS: the name */
    PathFinding *getPath() { return &m_Path; } /* GUESS: the name */

    u8 m_Step;                  /* 0x000 STEP_... */
    u8 m_ExitStep;              /* 0x001 of roomExit */
    u8 field_0x002;             /* 0x002 */
    u8 field_0x003;             /* 0x003 */
    int m_ContinueNum;          /* 0x004 GUESS: the name; the continues of this stage: from 2 on the points for the level of the game count less, from 4 on the player gets better items (not when it is hard) */
    int field_0x008;            /* 0x008 */
    GAME_WORK m_Work[WORK_NUM]; /* 0x00C */
    PathFinding m_Path;         /* 0x18C the ways of the room */
    int m_PathNo;               /* 0x1A8 the line that checkPath looks at next */
    f32 m_PathHeight;           /* 0x1AC GUESS: the ways are looked for at this height above the ground */
    s16 m_NoSubScrTime;         /* 0x1B0 frames in which the button does not open the sub screen */
    s16 m_ReleaseWait;          /* 0x1B2 frames until isReleaseActiveHeap() says yes */
    /* size 0x1B4 or more */
};

extern cGame Game;

void gameTask(); /* the game itself, one turn for each frame */

#endif
