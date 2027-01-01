/* The memory of the sound processor, in blocks. */
#ifndef CSPUHEAP_H
#define CSPUHEAP_H

#include "types.h"

/* GUESS: the names of the class and of all in it */
class cSpuHeap {
public:
    enum {
        BLOCK_MAX = 32
    };

    struct BLOCK {
        cSpuHeap *m_pHeap; /* 0x00 */
        BLOCK *m_pPrev;    /* 0x04 */
        BLOCK *m_pNext;    /* 0x08 */
        u32 m_Room;        /* 0x0C free bytes behind it */
        int m_EndAdrs;     /* 0x10 */
        int m_Adrs;        /* 0x14 0: the block is not in use */
        int m_Size;        /* 0x18 */
    };

    cSpuHeap() { Release(); }
    void Create(int adrs, int size);
    void Create(cSpuHeap *pParent, int size); /* in a block of another one */
    void Release();
    int Alloc(int size); /* returns the address, 0: no room */
    void Free(int adrs);

    void clearTop();
    BLOCK *searchBlock(int adrs);
    BLOCK *getFreeBlock();       /* one that is not in use */
    BLOCK *searchRoom(int size); /* the first one with so many free bytes behind it */

    BLOCK m_Block[BLOCK_MAX]; /* 0x000 */
    BLOCK *m_pTop;            /* 0x380 0: not in use */
    int m_Size;               /* 0x384 */
    int m_Adrs;               /* 0x388 of its block in the other one */
    cSpuHeap *m_pParent;      /* 0x38C itself when it has none */
};

/* GUESS: the names */
extern cSpuHeap SpuHeap;     /* the lower half, for what is always there */
extern cSpuHeap SpuHeapHigh; /* the upper half without the memory of the effects */
extern cSpuHeap SpuHeapRoom; /* in the upper half */

void SpuHeapInit();

#endif
