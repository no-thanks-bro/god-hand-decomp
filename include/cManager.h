/* A fixed number of units of one class, those in use in a list. */
#ifndef CMANAGER_H
#define CMANAGER_H

#include "types.h"

class cUnit {
public:
    enum eFlag {
        FLAG_USED = 1,
        FLAG_ACTIVE = 2,
        FLAG_RELEASE = 0x200,    /* waits to be removed */
        FLAG_RELEASE_NEXT = 0x400 /* removed by the next cManager::update() */
    };

    virtual ~cUnit() { m_Flag &= ~(FLAG_USED | FLAG_ACTIVE | FLAG_RELEASE | FLAG_RELEASE_NEXT); }
    virtual void vfunc_02() {}
    virtual void vfunc_03() {}

    /* the memory belongs to the manager */
    void operator delete(void *, unsigned int) {}

    u32 m_Flag;     /* 0x00 eFlag */
    cUnit *m_pNext; /* 0x04 */
    /* 0x08: virtual table */
    /* size 0xC */
};

template <class T>
class cManager {
public:
    enum eReleaseMode {
        RELEASE_AT_ONCE,
        RELEASE_NEXT, /* by the next update() */
        RELEASE_LATER /* by the one after it */
    };

    cManager(u32 size, u32 mode);
    virtual ~cManager() {}
    virtual void *allocWork(u32 size) = 0;
    virtual void freeWork(void *p) = 0;
    virtual void clearWork(void *p, u32 size) = 0;
    virtual void vfunc_05(T *pUnit, ...);       /* does nothing */
    virtual void release(T *pUnit);             /* as m_ReleaseMode says */
    virtual int construct(T *pUnit, u32 id) = 0; /* 0: failed */

    int init();
    int alloc(u32 num);
    int update();      /* removes what waits for it */
    T *create(u32 id); /* 0: none is free */

    u8 *m_pArray;     /* 0x00 */
    u32 m_Num;        /* 0x04 */
    u32 m_Size;       /* 0x08 of one unit, a multiple of 16 */
    u8 m_ReleaseMode; /* 0x0C eReleaseMode */
    T *m_pTop;        /* 0x10 the list of those in use */
    int field_0x14;   /* 0x14 */
    /* 0x18: virtual table */
    /* size 0x1C */
};

#endif
