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
    u8 field_0x04[12]; /* 0x04 */
    u8 hasModule;      /* 0x10 */
    u8 field_0x11[3];  /* 0x11 */
};

extern SCE_ROOM_DATA SceRoomTable[];

class cScenario {
public:
    void debugPrint(const char *format, ...) {}
    void move();

    /* no: the task to use, -1 any that is free; returns its number */
    int taskExec(void (&func)(), int no);
    int taskExec(void *func, void *arg, int no);
    /* for the task that runs */
    void sleep(u16 frames) { m_Task.m_pTask->sleep(frames); }
    void exit() { m_Task.m_pTask->exit(); }

    cVec getPos() const { return m_Pos; } /* GUESS: the name */

    void startSoftEvent(eSoftEventType type);
    void endSoftEvent();
    int isEventStartOk();
    void waitEventStartOk();
    int setCam(const char *name);
    void resetCam();
    int isCamEnd();
    void waitCam();
    void execUpCut(u16 a, const char *cam, bool b, u8 c, int d);
    void setMess(u32 no);
    void endMess();
    void waitMess();
    void moveObjPos(cGameObj *obj, f32 a, f32 b, f32 c, f32 d);
    void beginRoomJump(u8 a, u8 b, u32 c, u8 d);
    void beginRoomJump(u16 room, const cVec &pos, f32 angY, u8 a, u32 b, u8 c);
    void beginRoomJumpForce(u16 room, const cVec &pos, f32 angY, u8 a, u32 b, u8 c);
    void endExtraGame();
    void beginCasinoBattle();
    void endCasinoBattle();
    void beginKurohukuBattle();
    void endKurohukuBattle();
    int getObjIdFromStr(const char *name);
    void getStrFromObjId(char *name, eObjId id);
    void SetRoomExitFunc(void *func, void *arg);
    SCE_ROOM_DATA *getRoomData(u16 room); /* 0 when the table does not have it */
    void setOmSuspend(bool on);
    int isOmBreak(cOmBase *om);
    int isOmBreak(const char *name);
    int isOmBreak(u16 room, const char *name);
    int isOmBreak(u16 room, u64 name);
    void setOmBreak(const char *name);
    void setOmBreak(u64 name);

    cVec m_Pos;             /* 0x000 GUESS: where the player came into the room; r007 begins the room there again */
    f32 m_AngY;             /* 0x010 */
    u16 field_0x14;         /* 0x014 */
    u16 m_Room;             /* 0x016 the number of the room */
    u8 field_0x18[0x4];     /* 0x018 */
    cSceTaskManager m_Task; /* 0x01C */
    int field_0x54[16][2];  /* 0x054 two for each task, 0 when it starts */
    void *field_0xd4;       /* 0x0D4 the functions of the room */
    u16 field_0xd8;         /* 0x0D8 */
    void *field_0xdc;       /* 0x0DC */
    int m_SoftEventType;    /* 0x0E0 eSoftEventType */
    u8 field_0xe4;          /* 0x0E4 */
    u8 field_0xe5;          /* 0x0E5 */
    u8 field_0xe6[0x2];     /* 0x0E6 */
    s16 m_SoftEventNum;     /* 0x0E8 startSoftEvent calls that are not ended */
    void *m_pExitFunc;      /* 0x0EC called when the room is left */
    void *m_pExitArg;       /* 0x0F0 */
    void *field_0xf4;       /* 0x0F4 another such function */
    void *field_0xf8;       /* 0x0F8 */
    void *field_0xfc;       /* 0x0FC */
    void *field_0x100;      /* 0x100 */
    int field_0x104;        /* 0x104 */
    u8 field_0x108;         /* 0x108 */
    s8 field_0x109;         /* 0x109 */
    int field_0x10c;        /* 0x10C a task number */
    u8 field_0x110;         /* 0x110 */
    u8 m_CamSet;            /* 0x111 a camera of the room is on */
    u16 m_MessNo;           /* 0x112 0xFFFF: none */
};

extern cScenario *g_Sce;
inline cScenario *&Sce() { return g_Sce; }

#endif
