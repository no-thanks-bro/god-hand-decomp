/* Tasks: functions that run beside each other, each in a thread with a stack of its own. */
#ifndef CTASKMANAGER_H
#define CTASKMANAGER_H

#include "types.h"
#include "bit.h"
#include "eekernel.h"

class cTaskManager;

enum eTaskState {
    TASK_FREE = 0,
    TASK_SLEEP = 1,  /* until m_Sleep is 0 */
    TASK_START = 2,
    TASK_RESUME = 4, /* GUESS: runs on */
    TASK_RUN = 0x7F
};

class cTaskWork {
public:
    virtual ~cTaskWork();

    void init(int stackSize, u16 priority, cTaskManager *pManager);
    void setStackSize(int size);
    void allocStack();
    void move(); /* lets it run until it sleeps or ends */
    void resume();
    void execute(void (&func)());
    void execute(void (&func)(void *), void *arg);
    void execute(void *func, void *arg);
    void start();
    void change(void (&func)()); /* the running task ends and begins again with another function */
    void restart();
    void kill();
    void exit(); /* ends the task that calls it */
    void sleep(u16 frames);

    cTaskManager *m_pManager;  /* 0x00 */
    int m_ThreadId;            /* 0x04 -1: none */
    int m_StackSize;           /* 0x08 */
    u16 m_State;               /* 0x0C eTaskState */
    u16 m_Sleep;               /* 0x0E frames */
    void *m_pStack;            /* 0x10 */
    void *m_pFunc;             /* 0x14 */
    void *m_pArg;              /* 0x18 */
    u16 m_Priority;            /* 0x1C */
    u16 m_HasArg;              /* 0x1E 1: the function gets m_pArg */
    ThreadParam m_ThreadParam; /* 0x20 */
    u8 m_StopMask;             /* 0x50 the bits of cTaskManager::m_StopFlag that do not stop this task */
};

class cTaskManager {
public:
    cTaskManager();
    virtual ~cTaskManager() {}
    virtual int getFreeNo(int no); /* no if it is free, -1: any task that is free; returns -1 when there is none */

    void init(int num, int stackSize, u16 priority);
    void setStackSize(int no, int size);
    void allocStack();
    void move();
    void copyStopMask(int no); /* a new task stops when the one that starts it does */
    int execute(void (&func)(), int no);
    int execute(void (&func)(void *), void *arg, int no);
    int execute(void *func, void *arg, int no);
    void killAll();
    void sleep(u16 frames) { m_pTask->sleep(frames); } /* the task that runs */
    /* GUESS: the names of the next two */
    void onStopMask(int no, int bit) {
        if (no >= 0) {
            m_pWork[no].m_StopMask |= 1 << bit;
        }
    }
    void offStopMask(int no, int bit) {
        if (no >= 0) {
            m_pWork[no].m_StopMask &= ~(1 << bit);
        }
    }

    cTaskWork *m_pWork; /* 0x00 all tasks */
    cTaskWork *m_pTask; /* 0x04 the one that runs */
    int m_TaskNo;       /* 0x08 its number, else -1 */
    u16 m_Num;          /* 0x0C */
    u16 m_Priority;     /* 0x0E of the first task, each further one has the next number */
    SemaParam m_Sema;   /* 0x10 */
    int m_SemaId;       /* 0x28 the running task gives it back when it sleeps or ends */
    u32 m_StopFlag;     /* 0x2C */
};

/* the tasks of a room */
class cSceTaskManager : public cTaskManager {
public:
    virtual int getFreeNo(int no); /* tasks 0 and 1 are only given by number */

    void move();

    u16 m_Wait; /* 0x34 taskSleep: frames that all tasks shall wait */
};

extern cTaskManager GlobalTask;

/* The task that runs sleeps. In a task of a room everything behind it waits too. */
void taskSleep(u16 frames);

#endif
