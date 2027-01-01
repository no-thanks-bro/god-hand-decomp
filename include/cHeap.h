/* A region of memory that is given out in blocks, and an array of elements of one size that are given out one by one. */
#ifndef CHEAP_H
#define CHEAP_H

#include "types.h"

class cHeap {
public:
    /* It stands in front of every block. */
    struct HEADER {
        cHeap *pHeap;        /* 0x00 */
        HEADER *pPrev;       /* 0x04 */
        HEADER *pNext;       /* 0x08 */
        u32 free;            /* 0x0C bytes between the end of this block and the next one */
        u32 size;            /* 0x10 bytes of the block with its header */
        u32 pad[3];          /* 0x14 */
    };

    cHeap() { release(); }

    void init(void *pTop, u32 size, int unknown);
    void release();
    void clear(); /* one free block again */
    void *alloc(u32 size, u32 align);
    void *shrink(void *p, u32 size, u32 align = 16);                   /* 0 when the block is smaller than that */
    void free(void *p);

    static HEADER *header(void *p) { return (HEADER *)p - 1; }

    /* the heap that a block comes from */
    static cHeap *owner(void *p) { return header(p)->pHeap; }

private:
    void link(HEADER *p, HEADER *pPrev);

    HEADER *m_pTop;      /* 0x0 */
    u32 m_Size;           /* 0x4 */
    int m_Unknown8;      /* 0x8 */
};

/* GUESS: the name of this class; the game has none for it */
class cPool {
public:
    /* It stands behind every element. */
    struct LINK {
        LINK *pPrev; /* 0x0 */
        LINK *pNext; /* 0x4 */
    };

    static u32 getSize(u32 size, u32 num, u32 align);
    void init(void *pTop, u32 size, u32 num, u32 align);
    void clear();
    void release();
    void *alloc();
    void free(void *p);
    void *next(void *p); /* the next element in use; the first one for 0 */

protected:
    char *m_pTop;         /* 0x00 */
    u32 m_Size;           /* 0x04 of an element without its link */
    u32 m_Num;            /* 0x08 */
    u32 m_Align;          /* 0x0C */
    LINK *m_pFree;        /* 0x10 */
    LINK *m_pUsed;        /* 0x14 */
};

#endif
