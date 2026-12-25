#include <new>
#include "memory.h"

void *operator new(unsigned int size) {
    return _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
}

void *operator new[](unsigned int size) {
    return _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
}

void operator delete(void *p) {
    if (p) {
        cHeap::owner(p)->free(p);
    }
}

void operator delete[](void *p) {
    if (p) {
        cHeap::owner(p)->free(p);
    }
}
