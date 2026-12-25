/* A region of memory that is given out in blocks, and an array of elements of one size that are given out one by one. */
#ifndef CHEAP_H
#define CHEAP_H

class cHeap {
public:
    /* It stands in front of every block. */
    struct HEADER {
        cHeap *pHeap;        /* 0x00 */
        HEADER *pPrev;       /* 0x04 */
        HEADER *pNext;       /* 0x08 */
        unsigned int free;   /* 0x0C bytes between the end of this block and the next one */
        unsigned int size;   /* 0x10 bytes of the block with its header */
        unsigned int pad[3]; /* 0x14 */
    };

    cHeap() { release(); }

    void init(void *pTop, unsigned int size, int unknown);
    void release();
    void clear(); /* one free block again */
    void *alloc(unsigned int size, unsigned int align);
    void *shrink(void *p, unsigned int size, unsigned int align = 16); /* 0 when the block is smaller than that */
    void free(void *p);

    static HEADER *header(void *p) { return (HEADER *)p - 1; }

    /* the heap that a block comes from */
    static cHeap *owner(void *p) { return header(p)->pHeap; }

private:
    void link(HEADER *p, HEADER *pPrev);

    HEADER *m_pTop;      /* 0x0 */
    unsigned int m_Size; /* 0x4 */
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

    static unsigned int getSize(unsigned int size, unsigned int num, unsigned int align);
    void init(void *pTop, unsigned int size, unsigned int num, unsigned int align);
    void clear();
    void release();
    void *alloc();
    void free(void *p);
    void *next(void *p); /* the next element in use; the first one for 0 */

protected:
    char *m_pTop;         /* 0x00 */
    unsigned int m_Size;  /* 0x04 of an element without its link */
    unsigned int m_Num;   /* 0x08 */
    unsigned int m_Align; /* 0x0C */
    LINK *m_pFree;        /* 0x10 */
    LINK *m_pUsed;        /* 0x14 */
};

#endif
