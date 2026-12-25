/* Threads and semaphores of the console's operating system. */
#ifndef EEKERNEL_H
#define EEKERNEL_H

struct ThreadParam {
    int status;            /* 0x00 */
    void (*entry)(void *); /* 0x04 */
    void *stack;           /* 0x08 */
    int stackSize;         /* 0x0C */
    void *gpReg;           /* 0x10 */
    int initPriority;      /* 0x14 */
    int currentPriority;   /* 0x18 */
    unsigned int attr;     /* 0x1C */
    unsigned int option;   /* 0x20 */
    int waitType;          /* 0x24 */
    int waitId;            /* 0x28 */
    int wakeupCount;       /* 0x2C */
};

struct SemaParam {
    int currentCount;    /* 0x00 */
    int maxCount;        /* 0x04 */
    int initCount;       /* 0x08 */
    int numWaitThreads;  /* 0x0C */
    unsigned int attr;   /* 0x10 */
    unsigned int option; /* 0x14 */
};

enum {
    WRITEBACK_DCACHE = 0
};

#define T1_COUNT ((volatile unsigned int *)0x10000800)

extern "C" {

int CreateThread(ThreadParam *param);
int DeleteThread(int thread);
int StartThread(int thread, void *arg);
void ExitDeleteThread();
int TerminateThread(int thread);
int ChangeThreadPriority(int thread, int priority);
int SleepThread();
int WakeupThread(int thread);

void SyncDCache(void *begin, void *end); /* writes this part of the data cache back and takes it out */

long GetTimerSystemTime(); /* in clocks of the bus */
void TimerBusClock2USec(unsigned long clock, int *sec, int *usec);

int CreateSema(SemaParam *param);
int SignalSema(int sema);
int WaitSema(int sema);

void FlushCache(int operation);  /* 0: write the data cache back to memory */
void iFlushCache(int operation); /* the same, inside of an interrupt */

void FlushCache(int operation);
void iFlushCache(int operation);

}

#endif
