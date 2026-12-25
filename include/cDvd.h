/* Reading files from the disc. */
#ifndef CDVD_H
#define CDVD_H

#include "adxf.h"
#include "types.h"

class cHeap;

enum eDvdId {
    DVD_ID_NONE = 0 /* ReadAlloc() makes a new number */
};

class cDvd {
public:
    enum eStep {
        STEP_IDLE = 0,
        STEP_START = 1, /* the next request is started */
        STEP_READ = 2
    };

    enum eCheck {
        CHECK_DONE = 0,
        CHECK_WAITING = 1,
        CHECK_READING = 2
    };

    enum {
        REQUEST_NUM = 32
    };

    /* a file that is to be read */
    struct REQUEST {
        int used;            /* 0x00 */
        eDvdId id;           /* 0x04 */
        int fileNo;          /* 0x08 in data.afs */
        char path[0x60];     /* 0x0C GUESS: only its address is used */
        u32 priority;        /* 0x6C the highest is read first */
        int offset;          /* 0x70 where to begin, in sectors */
        u32 sectors;         /* 0x74 how much to read */
        u32 fileSize;        /* 0x78 in bytes */
        cHeap *pHeap;        /* 0x7C 0: the caller gave the memory */
        void *pData;         /* 0x80 */
        ADXF adxf;           /* 0x84 */
    };

    cDvd();
    void Init();
    void Move();
    eDvdId Read(const char *path, void *buf, eDvdId id, unsigned int size, unsigned int offset, unsigned int priority);
    /* size 0: the whole file */
    eDvdId ReadAlloc(const char *path, void **data, cHeap &heap, eDvdId id, unsigned int size, unsigned int offset, unsigned int priority);
    /* the whole file; *pSize: the size of its memory */
    eDvdId ReadAllocSize(const char *path, void **data, cHeap &heap, eDvdId id, unsigned int *pSize, unsigned int offset, unsigned int priority);
    int Cancel(eDvdId id);
    void CancelAll();
    int Check(eDvdId id); /* eCheck */
    void CheckSleep(eDvdId id); /* like CheckWait(), but other tasks run meanwhile */
    void CheckWait(eDvdId id);
    void WaitReading();
    bool FileExist(const char *path);
    u8 CheckDisc(); /* every frame */
    u8 IsDiscError();

private:
    void Clear(REQUEST *p);
    void Idle();
    void Start(); /* the request with the highest priority */
    void Reading();
    eDvdId NewId();
    REQUEST *GetFree();
    void Open(REQUEST *p);
    int GetStat();
    void End();
    int IsWrongDisc();
    int IsDriveReady();

    /* GUESS: that this is a function of its own */
    static int IsUsed(REQUEST *pReq, int no) {
        REQUEST *p = &pReq[no];
        return p->used;
    }

    REQUEST *m_pReading;            /* 0x0000 */
    REQUEST m_Request[REQUEST_NUM]; /* 0x0004 */
    int m_LastId;                   /* 0x1104 */
    u32 m_Step;                     /* 0x1108 eStep */
    u8 m_DiscError;                 /* 0x110C the disc cannot be read */
    int m_ErrorTime;                /* 0x1110 frames until the error ends, once the disc is there again */
};

extern cDvd Dvd;

#endif
