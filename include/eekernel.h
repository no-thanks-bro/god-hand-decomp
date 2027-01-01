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

/* the timers */
#define T0_COUNT ((volatile unsigned int *)0x10000000)
#define T0_MODE ((volatile unsigned int *)0x10000010)
#define T0_COMP ((volatile unsigned int *)0x10000020)
#define T1_COUNT ((volatile unsigned int *)0x10000800)
#define T1_MODE ((volatile unsigned int *)0x10000810)

enum {
    INTC_TIM0 = 9 /* the interrupt of timer 0 */
};

/* the end of an interrupt handler: the stores of the handler are done, interrupts are allowed again */
#define ExitHandler() __asm__ __volatile__("sync\n ei")

extern "C" {

int CreateThread(ThreadParam *pParam);
int DeleteThread(int thread);
int StartThread(int thread, void *arg);
void ExitDeleteThread();
int TerminateThread(int thread);
int ChangeThreadPriority(int thread, int priority);
int SleepThread();
int WakeupThread(int thread);

void SyncDCache(void *begin, void *end); /* writes this part of the data cache back and takes it out */
void InvalidDCache(void *begin, void *end); /* takes this part out of the data cache without writing it back */

long GetTimerSystemTime(); /* in clocks of the bus */
void TimerBusClock2USec(unsigned long clock, int *sec, int *usec);

int AddIntcHandler(int cause, int (*handler)(int), int next);
int EnableIntc(int cause);

int CreateSema(SemaParam *pParam);
int SignalSema(int sema);
int WaitSema(int sema);

void FlushCache(int operation);  /* 0: write the data cache back to memory */
void iFlushCache(int operation); /* the same, inside of an interrupt */

void scePrintf(const char *format, ...);

}

#endif
