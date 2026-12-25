/* Objects of one class that are made in advance, all in one block of memory. */
#ifndef CCLASSPOOL_H
#define CCLASSPOOL_H

#include <new>
#include <string.h>

#include "types.h"
#include "cHeap.h"
#include "memory.h"

/* GUESS: the name of this class and of its members */
template <class T>
class cClassPool : public cPool {
public:
    cClassPool() { cPool::release(); }

    void release();
    void init(u32 num);
    T *create(); /* 0: none is left */
    void destroy(T *p);

    u32 m_Max;     /* 0x18 */
    u32 m_FreeNum; /* 0x1C */
    u32 m_MemSize; /* 0x20 */
    u32 m_FreeMin; /* 0x24 the lowest m_FreeNum there was */
};

template <class T>
void cClassPool<T>::release() {
    T *pNext;
    for (T *p = (T *)next(NULL); p; p = pNext) {
        pNext = (T *)next(p);
        p->~T();
    }
    void *pTop = m_pTop;
    cPool::release();
    if (pTop) {
        cHeap::owner(pTop)->free(pTop);
    }
}

template <class T>
void cClassPool<T>::init(u32 num) {
    release();
    u32 size = getSize(sizeof(T), num, __alignof__(T));
    cPool::init(_MemoryAlloc(size, __alignof__(T), *MemDefalutHeapPtr), sizeof(T), num, __alignof__(T));
    m_Max = num;
    m_FreeNum = num;
    m_FreeMin = num;
    m_MemSize = size;
}

template <class T>
T *cClassPool<T>::create() {
    void *p = alloc();
    if (!p) {
        return NULL;
    }
    m_FreeNum--;
    if (m_FreeNum < m_FreeMin) {
        m_FreeMin = m_FreeNum;
    }
    memset(p, 0, sizeof(T));
    return new (p) T;
}

template <class T>
void cClassPool<T>::destroy(T *p) {
    if (p) {
        m_FreeNum++;
        p->~T();
        free(p);
    }
}

#endif
