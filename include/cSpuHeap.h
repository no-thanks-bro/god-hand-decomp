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
        u8 field_0x00[0x10]; /* 0x00 */
        int m_Adrs;          /* 0x10 */
        u8 field_0x14[0x8];  /* 0x14 */
    };

    void Create(int adrs, int size);
    void Create(cSpuHeap *pParent, int size); /* in a block of another one */
    void Release();

    BLOCK m_Block[BLOCK_MAX]; /* 0x000 */
    BLOCK *m_pTop;            /* 0x380: 0: not in use */
    int m_Size;               /* 0x384 */
    int m_Adrs;               /* 0x388: of its block in the other one */
    cSpuHeap *m_pParent;      /* 0x38C: itself when it has none */
};

/* GUESS: the names */
extern cSpuHeap SpuHeap;     /* the lower half, for what is always there */
extern cSpuHeap SpuHeapHigh; /* the upper half without the memory of the effects */
extern cSpuHeap SpuHeapRoom; /* in the upper half */

void SpuHeapInit();

#endif
