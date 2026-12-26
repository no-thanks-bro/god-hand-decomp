/* A fixed number of units of one class, those in use in a list. */
#ifndef CMANAGER_H
#define CMANAGER_H

#include <string.h>

#include "types.h"

class cUnit {
public:
    enum eFlag {
        FLAG_USED = 1,
        FLAG_ACTIVE = 2,
        FLAG_RELEASE = 0x200,    /* waits to be removed */
        FLAG_RELEASE_NEXT = 0x400 /* removed by the next cManager::update() */
    };

    cUnit() { m_Flag = FLAG_USED | FLAG_ACTIVE; }
    virtual ~cUnit() { m_Flag &= ~(FLAG_USED | FLAG_ACTIVE | FLAG_RELEASE | FLAG_RELEASE_NEXT); }
    virtual void vfunc_02() {}
    virtual void vfunc_03() {}

    bool isUsed() const { return (m_Flag & (FLAG_USED | FLAG_RELEASE)) == FLAG_USED; }
    bool isActive() const { return (m_Flag & (FLAG_USED | FLAG_ACTIVE | FLAG_RELEASE)) == (FLAG_USED | FLAG_ACTIVE); }

    void setActive(bool on) {
        if (on == true) {
            m_Flag |= FLAG_ACTIVE;
        } else {
            m_Flag &= ~FLAG_ACTIVE;
        }
    }

    /* the memory belongs to the manager */
    void *operator new(size_t, void *p) { return p; }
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
    /* as m_ReleaseMode says */
    virtual void release(T *pUnit) {
        if (!pUnit) {
            return;
        }
        if (pUnit->isUsed()) {
            unlink(pUnit);
        }
        switch (m_ReleaseMode) {
        case RELEASE_AT_ONCE:
            if (pUnit->isUsed()) {
                delete pUnit;
                pUnit->m_Flag = 0;
            }
            break;
        case RELEASE_NEXT:
            pUnit->m_Flag |= cUnit::FLAG_RELEASE | cUnit::FLAG_RELEASE_NEXT;
            break;
        case RELEASE_LATER:
            pUnit->m_Flag |= cUnit::FLAG_RELEASE;
            break;
        }
    }
    virtual int construct(T *pUnit, u32 id) = 0; /* 0: failed */

    int init();
    int alloc(u32 num);
    int free(); /* 0: there was no memory */
    void releaseAll();
    int update();      /* removes what waits for it */
    T *create(u32 id); /* 0: none is free */
    /* into and out of the list of those in use */
    void link(T *pUnit) {
        for (T *p = m_pTop; p; p = (T *)p->m_pNext) {
            if (p == pUnit) {
                return;
            }
        }
        pUnit->m_pNext = m_pTop;
        m_pTop = pUnit;
    }
    void unlink(T *pUnit) {
        T *p = m_pTop;
        if (p == pUnit) {
            m_pTop = (T *)pUnit->m_pNext;
            pUnit->m_pNext = 0;
            return;
        }
        for (; p->m_pNext; p = (T *)p->m_pNext) {
            if (p->m_pNext == pUnit) {
                p->m_pNext = pUnit->m_pNext;
                pUnit->m_pNext = 0;
                return;
            }
        }
    }

    u8 *m_pArray;     /* 0x00 */
    u32 m_Num;        /* 0x04 */
    u32 m_Size;       /* 0x08 of one unit, a multiple of 16 */
    u8 m_ReleaseMode; /* 0x0C eReleaseMode */
    T *m_pTop;        /* 0x10 the list of those in use */
    int field_0x14;   /* 0x14 */
    /* 0x18: virtual table */
    /* size 0x1C */
};

template <class T>
cManager<T>::cManager(u32 size, u32 mode) {
    m_Size = (size + 15) & ~15;
    m_ReleaseMode = mode;
    m_pArray = 0;
    m_Num = 0;
    m_pTop = 0;
}

template <class T>
int cManager<T>::init() {
    m_pArray = 0;
    m_Num = 0;
    m_pTop = 0;
    return 1;
}

template <class T>
int cManager<T>::alloc(u32 num) {
    free();
    m_pArray = (u8 *)allocWork(m_Size * num);
    m_Num = num;
    if (num != 0) {
        clearWork(m_pArray, m_Size * num);
    }
    return 1;
}

template <class T>
int cManager<T>::free() {
    if (!m_pArray) {
        return 0;
    }
    freeWork(m_pArray);
    m_pArray = 0;
    return 1;
}

template <class T>
void cManager<T>::releaseAll() {
    if (m_pArray) {
        for (u32 i = 0; i < m_Num; i++) {
            T *pUnit = (T *)(m_pArray + m_Size * i);
            if (pUnit->isUsed()) {
                release(pUnit);
            }
        }
    }
}

template <class T>
int cManager<T>::update() {
    for (u32 i = 0; i < m_Num; i++) {
        T *pUnit = (T *)(m_pArray + m_Size * i);
        if (pUnit->m_Flag & (cUnit::FLAG_USED | cUnit::FLAG_ACTIVE | cUnit::FLAG_RELEASE | cUnit::FLAG_RELEASE_NEXT)) {
            if (pUnit->m_Flag & cUnit::FLAG_RELEASE_NEXT) {
                delete pUnit;
                pUnit->m_Flag = 0;
            } else if (pUnit->m_Flag & cUnit::FLAG_RELEASE) {
                pUnit->m_Flag |= cUnit::FLAG_RELEASE_NEXT;
            }
        }
    }
    return 1;
}

template <class T>
T *cManager<T>::create(u32 id) {
    for (u32 i = 0; i < m_Num; i++) {
        T *pUnit = (T *)(m_pArray + m_Size * i);
        if (!(pUnit->m_Flag & (cUnit::FLAG_USED | cUnit::FLAG_ACTIVE | cUnit::FLAG_RELEASE | cUnit::FLAG_RELEASE_NEXT))) {
            clearWork(pUnit, m_Size);
            if (!construct(pUnit, id)) {
                return 0;
            }
            link(pUnit);
            return pUnit;
        }
    }
    return 0;
}

template <class T>
void cManager<T>::vfunc_05(T *pUnit, ...) {
}

#endif
