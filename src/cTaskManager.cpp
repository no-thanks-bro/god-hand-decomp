#include <new>
#include "cTaskManager.h"
#include "cScenario.h"
#include "memory.h"
#include "string.h"

extern char _gp[]; /* the global pointer of the program */

static void taskMain(void *p);

cTaskManager::cTaskManager() {
    m_pWork = 0;
    m_pTask = 0;
    m_Num = 0;
    m_Priority = 0;
    m_StopFlag = 0;
}

void cTaskManager::init(int num, int stackSize, u16 priority) {
    m_Num = num;
    m_Priority = priority;
    m_pWork = (cTaskWork *)_MemoryAlloc(num * sizeof(cTaskWork), 16, SystemHeap);
    memset(m_pWork, 0, num * sizeof(cTaskWork));
    for (u32 i = 0; i < m_Num; i++) {
        m_pWork[i].init(stackSize, m_Priority + i, this);
    }
    m_Sema.maxCount = 1;
    m_Sema.initCount = 0;
    m_SemaId = CreateSema(&m_Sema);
}

void cTaskManager::setStackSize(int no, int size) {
    m_pWork[no].setStackSize(size);
}

void cTaskManager::allocStack() {
    for (u32 i = 0; i < m_Num; i++) {
        m_pWork[i].allocStack();
    }
}

void taskSleep(u16 frames) {
    cSceTaskManager *pTask = &g_Sce->m_Task;
    if (pTask->m_pTask) {
        pTask->m_Wait = frames;
        pTask->m_pTask->sleep(1);
    } else {
        GlobalTask.m_pTask->sleep(frames);
    }
}

void cTaskManager::move() {
    for (u32 i = 0; i < m_Num; i++) {
        m_TaskNo = i;
        m_pTask = &m_pWork[i];
        if (bitTest(m_StopFlag, 0) && !bitTest(m_pTask->m_StopMask, 0)) {
            continue;
        }
        if (bitTest(m_StopFlag, 1) && !bitTest(m_pTask->m_StopMask, 1)) {
            continue;
        }
        m_pTask->move();
    }
    m_TaskNo = -1;
    m_pTask = 0;
}

void cSceTaskManager::move() {
    m_Wait = 0;
    for (u32 i = 0; i < m_Num; i++) {
        m_TaskNo = i;
        m_pTask = &m_pWork[i];
        if (bitTest(m_StopFlag, 0) && !bitTest(m_pTask->m_StopMask, 0)) {
            continue;
        }
        if (bitTest(m_StopFlag, 1) && !bitTest(m_pTask->m_StopMask, 1)) {
            continue;
        }
        m_Wait = 0;
        m_pTask->move();
        if (m_Wait) {
            GlobalTask.m_pTask->sleep(m_Wait);
            i--;
        }
    }
    m_TaskNo = -1;
    m_pTask = 0;
}

void cTaskManager::copyStopMask(int no) {
    if (m_pTask && no != -1) {
        m_pWork[no].m_StopMask = m_pTask->m_StopMask;
    }
}

int cTaskManager::execute(void (&func)(), int no) {
    no = getFreeNo(no);
    if (no != -1) {
        m_pWork[no].execute(func);
    }
    copyStopMask(no);
    return no;
}

int cTaskManager::execute(void (&func)(void *), void *arg, int no) {
    no = getFreeNo(no);
    if (no != -1) {
        m_pWork[no].execute(func, arg);
    }
    copyStopMask(no);
    return no;
}

int cTaskManager::execute(void *func, void *arg, int no) {
    no = getFreeNo(no);
    if (no != -1) {
        m_pWork[no].execute(func, arg);
    }
    copyStopMask(no);
    return no;
}

int cTaskManager::getFreeNo(int no) {
    if (no < 0) {
        for (no = 0; no < m_Num; no++) {
            if (m_pWork[no].m_State == TASK_FREE) {
                return no;
            }
        }
        return -1;
    }
    if (no < m_Num) {
        return m_pWork[no].m_State == TASK_FREE ? no : -1;
    }
    return -1;
}

void cTaskManager::killAll() {
    for (int i = 0; i < m_Num; i++) {
        m_pWork[i].kill();
    }
}

cTaskWork::~cTaskWork() {
    if (m_pStack) {
        cHeap::owner(m_pStack)->free(m_pStack);
    }
}

void cTaskWork::init(int stackSize, u16 priority, cTaskManager *pManager) {
    m_ThreadId = -1;
    m_StackSize = stackSize;
    m_Priority = priority;
    m_pManager = pManager;
    m_State = TASK_FREE;
    m_pStack = 0;
}

void cTaskWork::setStackSize(int size) {
    m_StackSize = size;
}

void cTaskWork::allocStack() {
    m_pStack = _MemoryAlloc(m_StackSize, 16, SystemHeap);
}

/* Starts it or wakes it up when it is its turn, and waits until it sleeps or ends */
inline void cTaskWork::resume() {
    switch (m_State) {
    case TASK_START:
        m_ThreadId = CreateThread(&m_ThreadParam);
        StartThread(m_ThreadId, this);
        break;
    case TASK_SLEEP:
        if (--m_Sleep != 0) {
            return;
        }
        WakeupThread(m_ThreadId);
        break;
    case TASK_RESUME:
        break;
    default:
        return;
    }
    m_State = TASK_RUN;
    WaitSema(m_pManager->m_SemaId);
}

void cTaskWork::move() {
    resume();
    if (m_State == TASK_RUN) {
        kill();
    }
}

void cTaskWork::execute(void (&func)()) {
    m_HasArg = 0;
    m_pFunc = (void *)&func;
    start();
}

void cTaskWork::execute(void (&func)(void *), void *arg) {
    m_HasArg = 1;
    m_pFunc = (void *)&func;
    m_pArg = arg;
    start();
}

void cTaskWork::execute(void *func, void *arg) {
    m_HasArg = 1;
    m_pFunc = func;
    m_pArg = arg;
    start();
}

void cTaskWork::start() {
    m_State = TASK_START;
    m_ThreadParam.entry = taskMain;
    m_ThreadParam.stack = m_pStack;
    m_ThreadParam.stackSize = m_StackSize;
    m_ThreadParam.initPriority = m_Priority;
    m_ThreadParam.gpReg = _gp;
}

void cTaskWork::change(void (&func)()) {
    m_HasArg = 0;
    m_pFunc = (void *)&func;
    restart();
}

void cTaskWork::restart() {
    m_State = TASK_START;
    if (m_ThreadId != -1) {
        ChangeThreadPriority(m_ThreadId, 1);
        SignalSema(m_pManager->m_SemaId);
        m_ThreadId = -1;
        ExitDeleteThread();
    }
}

void cTaskWork::kill() {
    if (m_State != TASK_FREE) {
        m_State = TASK_FREE;
        if (m_ThreadId != -1) {
            TerminateThread(m_ThreadId);
            DeleteThread(m_ThreadId);
            m_ThreadId = -1;
        }
    }
}

void cTaskWork::exit() {
    m_State = TASK_FREE;
    if (m_ThreadId != -1) {
        ChangeThreadPriority(m_ThreadId, 1);
        SignalSema(m_pManager->m_SemaId);
        m_ThreadId = -1;
        ExitDeleteThread();
    }
}

void cTaskWork::sleep(u16 frames) {
    m_Sleep = frames;
    m_State = TASK_SLEEP;
    SignalSema(m_pManager->m_SemaId);
    SleepThread();
}

static void taskMain(void *p) {
    cTaskWork *pTask = (cTaskWork *)p;
    switch (pTask->m_HasArg) {
    case 0:
    default:
        ((void (*)())pTask->m_pFunc)();
        break;
    case 1:
        ((void (*)(void *))pTask->m_pFunc)(pTask->m_pArg);
        break;
    }
    pTask->exit();
}

int cSceTaskManager::getFreeNo(int no) {
    if (no < 0) {
        for (no = 2; no < m_Num; no++) {
            if (m_pWork[no].m_State == TASK_FREE) {
                return no;
            }
        }
        return -1;
    }
    if (no < m_Num) {
        return m_pWork[no].m_State == TASK_FREE ? no : -1;
    }
    return -1;
}
