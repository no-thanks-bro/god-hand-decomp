#ifndef CHEAP_H
#define CHEAP_H

class cHeap {
public:
    void free(void *p);
    void clear(); /* one free block again */

    /* the heap that a block comes from; its address stands in front of the block */
    static cHeap *owner(void *p) { return *(cHeap **)((char *)p - 0x20); }
};

extern cHeap SubScrHeap;

#endif
