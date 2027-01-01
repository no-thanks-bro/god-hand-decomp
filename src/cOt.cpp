#include <new>
#include <string.h>
#include "cOtManager.h"
#include "memory.h"

/* GUESS: the names. A tag for the drawing hardware that goes on at another place */
enum {
    TAG_NEXT = 0x20000000,
    TAG_END = 0x70000000,
    TAG_ADDR_MASK = 0xFFFFFFF
};

#define MAKE_TAG(addr) (((u64)(addr) << 32) | TAG_NEXT)

void cOt::alloc(u32 num) {
    m_pTag = (u64 *)_MemoryAlloc(num * 16, 128, SystemHeap);
    memset(m_pTag, 0, num * 16);
    m_Num = num;
    clear();
}

void cOt::clear() {
    u64 *pTag = (u64 *)((u32)m_pTag | 0x20000000);
    for (u32 i = 0; i < m_Num - 1; i++) {
        pTag[0] = MAKE_TAG(((u32)pTag & TAG_ADDR_MASK) + 16);
        pTag[1] = 0;
        pTag += 2;
    }
    pTag[0] = MAKE_TAG(m_End);
    pTag[1] = 0;
    m_End[0] = TAG_END;
    m_End[1] = 0;
}

void cOt::add(u32 no, void *first, void *last) {
    u32 n = m_Num < no ? m_Num : no;
    u64 *pTag = &m_pTag[(m_Num - n) * 2];
    u64 next = ((u32 *)pTag)[1];
    pTag[0] = MAKE_TAG(first);
    u64 *pLast = (u64 *)last;
    u64 tag = (*pLast & TAG_ADDR_MASK) | TAG_NEXT;
    *pLast = tag | (next << 32);
}

void cOt::link(cOt *pNext) {
    m_End[0] = MAKE_TAG(pNext->m_pTag);
    m_End[1] = 0;
}
