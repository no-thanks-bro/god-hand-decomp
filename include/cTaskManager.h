/* Tasks: functions that run beside each other, each in a thread with a stack of its own. */
#ifndef CTASKMANAGER_H
#define CTASKMANAGER_H

#include "types.h"

class cTaskManager;

enum eTaskState {
    TASK_FREE = 0,
    TASK_SLEEP = 1, /* until m_Sleep is 0 */
    TASK_START = 2,
    TASK_RESTART = 4, /* GUESS */
    TASK_RUN = 0x7F
};

class cTaskWork {
public:
    virtual ~cTaskWork();

    void kill();
    void exit(); /* ends the task that calls it */
    void sleep(u16 frames);

    cTaskManager *m_pManager; /* 0x00 */
    int m_ThreadId;           /* 0x04 */
    int m_StackSize;          /* 0x08 */
    u16 m_State;              /* 0x0C eTaskState */
    u16 m_Sleep;              /* 0x0E frames */
    void *m_pStack;           /* 0x10 */
    void *m_pFunc;            /* 0x14 */
    void *m_pArg;             /* 0x18 GUESS */
    u16 m_Priority;           /* 0x1C */
    u16 field_0x1e;           /* 0x1E */
    u8 m_ThreadParam[0x30];   /* 0x20 what CreateThread gets */
    u8 m_StopMask;            /* 0x50 GUESS: bits of cTaskManager::m_StopFlag that do not stop this task */
};

class cTaskManager {
public:
    cTaskManager();
    virtual ~cTaskManager();
    virtual int getFreeNo(int no); /* -1: any task that is free */

    int execute(void (&func)(), int no);
    int execute(void (&func)(void *), void *arg, int no);

    cTaskWork *m_pWork;  /* 0x00 all tasks */
    cTaskWork *m_pTask;  /* 0x04 the one that runs */
    int m_TaskNo;        /* 0x08 its number, else -1 */
    u16 m_Num;           /* 0x0C */
    u16 field_0x0e;      /* 0x0E */
    u8 field_0x10[0x18]; /* 0x10 */
    int m_SemaId;        /* 0x28 */
    u32 m_StopFlag;      /* 0x2C */
};

/* the tasks of a room */
class cSceTaskManager : public cTaskManager {
public:
    virtual ~cSceTaskManager();
    virtual int getFreeNo(int no); /* tasks 0 and 1 are only given by number */

    u16 m_Wait; /* 0x34 GUESS: frames that the running task shall sleep */
};

extern cTaskManager GlobalTask;

#endif
