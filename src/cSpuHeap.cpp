#include <new>
#include "cSpuHeap.h"
#include "string.h"

cSpuHeap SpuHeap;
cSpuHeap SpuHeapHigh;
cSpuHeap SpuHeapRoom;

void SpuHeapInit() {
    SpuHeap.Create(0x5080, 0xFAF80);
}

void cSpuHeap::Create(int adrs, int size) {
    m_pTop = m_Block;
    memset(m_Block, 0, sizeof(m_Block));
    m_Size = size;
    clearTop();
    m_pParent = this;
    m_Adrs = 0;
    m_pTop->m_EndAdrs = adrs;
}

void cSpuHeap::Create(cSpuHeap *pParent, int size) {
    m_pTop = m_Block;
    memset(m_Block, 0, sizeof(m_Block));
    m_Size = size;
    clearTop();
    m_pParent = pParent;
    m_Adrs = pParent->Alloc(size);
    m_pTop->m_EndAdrs = m_Adrs;
}

void cSpuHeap::clearTop() {
    m_pTop->m_pNext = 0;
    m_pTop->m_pPrev = 0;
    m_pTop->m_Size = 0;
    m_pTop->m_Room = m_Size;
    m_pTop->m_pHeap = this;
    m_pTop->m_EndAdrs = 0;
    m_pTop->m_Adrs = 0;
}

void cSpuHeap::Release() {
    if (m_pTop) {
        if (m_Adrs) {
            m_pParent->Free(m_Adrs);
        }
        m_pTop = 0;
    }
}

int cSpuHeap::Alloc(int size) {
    size = (size + 15) & 0xFFFFFFF0;
    BLOCK *pPrev = searchRoom(size);
    if (pPrev) {
        BLOCK *pBlock = getFreeBlock();
        if (!pBlock) {
            return 0;
        }
        pBlock->m_pNext = pPrev->m_pNext;
        pBlock->m_pPrev = pPrev;
        pBlock->m_Size = size;
        pBlock->m_Room = pPrev->m_Room - size;
        pBlock->m_pHeap = this;
        pBlock->m_EndAdrs = pPrev->m_EndAdrs + size;
        pBlock->m_Adrs = pPrev->m_EndAdrs;
        if (pPrev->m_pNext) {
            pPrev->m_pNext->m_pPrev = pBlock;
        }
        pPrev->m_pNext = pBlock;
        pPrev->m_Room = 0;
        return pBlock->m_Adrs;
    }
    return 0;
}

void cSpuHeap::Free(int adrs) {
    if (adrs != 0 && m_pTop != 0) {
        BLOCK *pBlock = searchBlock(adrs);
        BLOCK *pPrev = pBlock->m_pPrev;
        pPrev->m_pNext = pBlock->m_pNext;
        pPrev->m_Room += pBlock->m_Size + pBlock->m_Room;
        if (pBlock->m_pNext) {
            pBlock->m_pNext->m_pPrev = pPrev;
        }
        pBlock->m_Adrs = 0;
    }
}

cSpuHeap::BLOCK *cSpuHeap::searchBlock(int adrs) {
    BLOCK *pBlock = m_pTop + 1;
    for (int i = 1; i < BLOCK_MAX; i++, pBlock++) {
        if (pBlock->m_Adrs == adrs) {
            return pBlock;
        }
    }
    return 0;
}

cSpuHeap::BLOCK *cSpuHeap::getFreeBlock() {
    BLOCK *pBlock = m_pTop + 1;
    for (int i = 1; i < BLOCK_MAX; i++, pBlock++) {
        if (pBlock->m_Adrs == 0) {
            return pBlock;
        }
    }
    return 0;
}

cSpuHeap::BLOCK *cSpuHeap::searchRoom(int size) {
    for (BLOCK *pBlock = m_pTop; pBlock; pBlock = pBlock->m_pNext) {
        if (pBlock->m_Room >= (u32)size) {
            return pBlock;
        }
    }
    return 0;
}

