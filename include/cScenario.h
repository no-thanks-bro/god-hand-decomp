/* What happens in a room: its tasks, scenes, cameras and messages, and the way to the next room. */
#ifndef CSCENARIO_H
#define CSCENARIO_H

#include "types.h"
#include "cObj.h"
#include "cTaskManager.h"
#include "vec.h"

class cGameObj;
class cOmBase;

/* what stands still during a scene; the names are not known yet */
enum eSoftEventType {
    SOFT_EVENT_0,
    SOFT_EVENT_1,
    SOFT_EVENT_2,
    SOFT_EVENT_3,
    SOFT_EVENT_PLAY, /* cEvent::playStartWait */
    SOFT_EVENT_5     /* only the hidden models are shown again */
};

/* one room in the table SceRoomTable; the room 0xFFFF ends it */
struct SCE_ROOM_DATA {
    u16 room;          /* 0x00 the stage in the upper byte */
    u16 saveNo;        /* 0x02 the number of its ROOM_SAVE, 0xFFFF: it is not remembered */
    /* functions of the room, 0: none */
    void (*pLoadFunc)(); /* 0x04 GUESS: the name; before the enemies are placed */
    void (*pInitFunc)(); /* 0x08 RxxxInit */
    void (*pMoveFunc)(); /* 0x0C RxxxMove */
    u8 hasModule;      /* 0x10 */
    u8 field_0x11[3];  /* 0x11 */
};

extern SCE_ROOM_DATA SceRoomTable[];

class cScenario {
public:
    void debugPrint(const char *format, ...) {}
    void systemInit();
    void init();
    void setRoom();  /* looks for the room that is played */
    void roomLoad(); /* GUESS: the name */
    void roomInit();
    void moveBegin();
    void move();
    void trans(); /* GUESS: the name; it is empty */
    void execRoomExitFunc();
    void roomExit();

    /* no: the task to use, -1 any that is free; returns its number */
    int taskExec(void (&func)(), int no);
    int taskExec(void (&func)(void *), void *arg, int no);
    int taskExec(void *func, void *arg, int no);
    void clearTaskWork(int no);
    /* for the task that runs */
    void sleep(u16 frames) { m_Task.m_pTask->sleep(frames); }
    void exit() { m_Task.m_pTask->exit(); }
    /* GUESS: the name. The task no runs on while bit 0 of m_Task.m_StopFlag stops the others */
    void setTaskNoStop(int no) {
        if (no >= 0) {
            m_Task.m_pWork[no].m_StopMask |= 1;
        }
    }

    cVec getPos() const { return m_BackPos; } /* GUESS: the name */

    void startSoftEvent(eSoftEventType type);
    void endSoftEvent();
    int isEventStartOk();
    void waitEventStartOk();
    int setCam(const char *name);
    int setCam(u32 *data); /* 0: there is no such camera */
    void resetCam();
    int isCamEnd();
    void waitCam();
    /* a message (0xFFFF: none) and a camera (0: none), while the rest stands still.
       asTask: in a task of its own, no; noWait: it is over at once */
    void execUpCut(u16 mess, const char *cam, bool asTask, u8 noWait, int no);
    void execUpCut(u16 mess, u32 *cam, bool asTask, u8 noWait, int no);
    bool isUpCutWait() { return (m_UpCutNoWait & 1) == 0; } /* GUESS: the name */
    void setMess(u32 no);
    bool isMess();
    void endMess();
    void waitMess();
    void moveObjPos(cGameObj *obj, f32 a, f32 b, f32 c, f32 d);
    void beginRoomJump(u8 no, u8 kind, u32 flag, u8 isNoMap); /* as those of cDoor */
    void beginRoomJump(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap);
    void beginRoomJumpForce(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap);
    void beginExtraGame(u16 room, const cVec &pos, f32 angY); /* a room inside this one; the player comes back */
    void endExtraGame();
    void beginCasinoBattle();
    void endCasinoBattle();
    void beginKurohukuBattle();
    void endKurohukuBattle();
    int getObjIdFromStr(const char *name);
    int getStrFromObjId(char *name, eObjId id); /* returns the length */
    void SetRoomExitFunc(void *func, void *arg);
    void SetDoorExitFunc(void *func, void *arg); /* GUESS: the name; for the door that the player takes */
    void execDoorExitFunc();
    int checkSkip(); /* GUESS: the name; the player ends a scene of the room with a button */
    SCE_ROOM_DATA *getRoomData(u16 room); /* 0 when the table does not have it */
    void setOmSuspend(bool on);
    int isOmBreak(cOmBase *om);
    int isOmBreak(const char *name);
    int isOmBreak(u64 name);
    int isOmBreak(u16 room, const char *name);
    int isOmBreak(u16 room, u64 name);
    void setOmBreak(const char *name);
    void setOmBreak(u64 name);

    cVec m_BackPos;         /* 0x000 where the player goes on after an extra game or a battle */
    f32 m_BackAngY;         /* 0x010 */
    u8 m_IsExtraGame;       /* 0x014 */
    u16 m_BackRoomNo;       /* 0x016 */
    u8 field_0x18[0x2];     /* 0x018 */
    u8 m_IsKeepState;       /* 0x01A GUESS: the name; after an extra game the player keeps the gold, the vital and the gauge from it */
    cSceTaskManager m_Task; /* 0x01C */
    int m_TaskWork[16][2];  /* 0x054 two for each task, 0 when it starts */
    SCE_ROOM_DATA *m_pRoom; /* 0x0D4 */
    u16 m_UpCutMess;        /* 0x0D8 execUpCut */
    u32 *m_pUpCutCam;       /* 0x0DC */
    int m_SoftEventType;    /* 0x0E0 eSoftEventType */
    bool m_UpCutTask;       /* 0x0E4 */
    u8 m_UpCutNoWait;       /* 0x0E5 */
    u8 field_0xe6[0x2];     /* 0x0E6 */
    s16 m_SoftEventNum;     /* 0x0E8 startSoftEvent calls that are not ended */
    void *m_pExitFunc;      /* 0x0EC called when the room is left */
    void *m_pExitArg;       /* 0x0F0 */
    void *m_pDoorExitFunc;  /* 0x0F4 SetDoorExitFunc */
    void *m_pDoorExitArg;   /* 0x0F8 */
    void *m_pSkipFunc;      /* 0x0FC started as a task when the scene is skipped */
    void *m_pSkipArg;       /* 0x100 */
    void (*m_pMoveFunc)();  /* 0x104: called in each frame, may be 0 */
    bool m_SkipOk;          /* 0x108 the scene can be skipped */
    s8 m_SkipFlagNo;        /* 0x109 GUESS: the bit of Sys.m_RoomWorkFlag that is set then, -1: none */
    int m_SkipTaskNo;       /* 0x10C the task of the scene */
    u8 m_SkipFadeIn;        /* 0x110 */
    u8 m_CamSet;            /* 0x111 a camera of the room is on */
    u16 m_MessNo;           /* 0x112 0xFFFF: none */
};

extern cScenario *g_Sce;
inline cScenario *&Sce() { return g_Sce; }

#endif
