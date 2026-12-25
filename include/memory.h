/* Memory from the game's heaps. Every loadable module has its own operator new and delete, which take from the default heap. */
#ifndef MEMORY_H
#define MEMORY_H

#include "cHeap.h"

extern cHeap *MemDefalutHeapPtr;

void *_MemoryAlloc(unsigned int size, unsigned int align, cHeap &heap);

#endif
