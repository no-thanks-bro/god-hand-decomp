#include <new>
#include "cHeap.h"
#include "Sys.h"

static inline u32 alignUp(u32 n, u32 align) {
    return (n + (align - 1)) & ~(align - 1);
}

void cHeap::init(void *pTop, u32 size, int unknown) {
    if (pTop == 0 || size == 0) {
        m_pTop = 0;
        m_Size = 0;
    } else {
        m_pTop = (HEADER *)pTop;
        m_Size = size;
        clear();
    }
    m_Unknown8 = unknown;
}

void cHeap::clear() {
    m_pTop->pNext = 0;
    m_pTop->pPrev = 0;
    m_pTop->size = sizeof(HEADER);
    m_pTop->free = m_Size - sizeof(HEADER);
    m_pTop->pHeap = this;
}

void cHeap::release() {
    m_pTop = 0;
    m_Size = 0;
}

void *cHeap::alloc(u32 size, u32 align) {
    if (Sys.m_Flag58c[2] & cSys::FLAG594_NO_ALLOC) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    u32 blockSize = size + sizeof(HEADER);
    for (HEADER *pPrev = m_pTop; pPrev; pPrev = pPrev->pNext) {
        if (pPrev->free >= blockSize) {
            char *pEnd = (char *)pPrev + pPrev->size;
            void *p = (void *)alignUp((u32)pEnd + sizeof(HEADER), align);
            HEADER *pNew = header(p);
            u32 gap = (char *)pNew - pEnd;
            u32 need = blockSize + gap;
            if (pPrev->free >= need) {
                link(pNew, pPrev);
                pNew->size = blockSize;
                pNew->free = pPrev->free - need;
                pPrev->free = gap;
                return p;
            }
        }
    }
    return 0;
}

void cHeap::link(HEADER *p, HEADER *pPrev) {
    p->pNext = pPrev->pNext;
    p->pPrev = pPrev;
    p->pHeap = this;
    if (pPrev->pNext) {
        pPrev->pNext->pPrev = p;
    }
    pPrev->pNext = p;
}

void *cHeap::shrink(void *p, u32 size, u32) {
    HEADER *pHeader = header(p);
    size += sizeof(HEADER);
    if (pHeader->size >= size) {
        pHeader->free += pHeader->size - size;
        pHeader->size = size;
        return p;
    }
    return 0;
}

void cHeap::free(void *p) {
    if (p) {
        HEADER *pHeader = header(p);
        HEADER *pPrev = pHeader->pPrev;
        pPrev->pNext = pHeader->pNext;
        pPrev->free += pHeader->size + pHeader->free;
        if (pHeader->pNext) {
            pHeader->pNext->pPrev = pPrev;
        }
    }
}

u32 cPool::getSize(u32 size, u32 num, u32 align) {
    return alignUp(size + sizeof(LINK), align) * num;
}

void cPool::init(void *pTop, u32 size, u32 num, u32 align) {
    m_pTop = (char *)pTop;
    m_Size = size;
    m_Num = num;
    m_Align = align;
    clear();
}

void cPool::clear() {
    u32 step = (m_Size + sizeof(LINK) + (m_Align - 1)) & ~(m_Align - 1);
    char *p = m_pTop;
    for (u32 i = m_Num; i; i--) {
        LINK *pLink = (LINK *)(p + m_Size);
        pLink->pPrev = (LINK *)((char *)pLink - step);
        pLink->pNext = (LINK *)((char *)pLink + step);
        p += step;
    }
    LINK *pFirst = (LINK *)(m_pTop + m_Size);
    pFirst->pPrev = 0;
    LINK *pLast = (LINK *)(m_pTop + step * (m_Num - 1) + m_Size);
    pLast->pNext = 0;
    m_pFree = pFirst;
    m_pUsed = 0;
}

void cPool::release() {
    m_pTop = 0;
    m_pFree = 0;
    m_pUsed = 0;
}

void *cPool::alloc() {
    if (Sys.m_Flag58c[2] & cSys::FLAG594_NO_ALLOC) {
        return 0;
    }
    LINK *pLink = m_pFree;
    if (pLink == 0) {
        return 0;
    }
    m_pFree = pLink->pNext;
    if (pLink->pNext) {
        pLink->pNext->pPrev = 0;
    }
    pLink->pPrev = 0;
    LINK *pUsed = m_pUsed;
    pLink->pNext = pUsed;
    if (pUsed) {
        pUsed->pPrev = pLink;
    }
    m_pUsed = pLink;
    return (char *)pLink - m_Size;
}

void cPool::free(void *p) {
    if (p) {
        LINK *pLink = (LINK *)((char *)p + m_Size);
        if (pLink->pPrev) {
            pLink->pPrev->pNext = pLink->pNext;
        } else {
            m_pUsed = pLink->pNext;
        }
        if (pLink->pNext) {
            pLink->pNext->pPrev = pLink->pPrev;
        }
        pLink->pPrev = 0;
        LINK *pFree = m_pFree;
        pLink->pNext = pFree;
        if (pFree) {
            pFree->pPrev = pLink;
        }
        m_pFree = pLink;
    }
}

void *cPool::next(void *p) {
    if (p) {
        LINK *pLink = (LINK *)((char *)p + m_Size);
        if (pLink->pNext == 0) {
            return 0;
        }
        return (char *)pLink->pNext - m_Size;
    }
    if (m_pUsed == 0) {
        return 0;
    }
    return (char *)m_pUsed - m_Size;
}
