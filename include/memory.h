/* Memory from the game's heaps. Every loadable module has its own operator new and delete, which take from the default heap. */
#ifndef MEMORY_H
#define MEMORY_H

#include "cHeap.h"

extern cHeap SystemHeap; /* GUESS: the name */
extern cHeap SoundHeap;
extern cHeap RoomHeap;
extern cHeap SubScrHeap;
extern cHeap EspHeap; /* GUESS: the name; for the effects of a room */

extern cHeap ObjHeap; /* GUESS: the name; for the objects of a room */
extern cHeap ScrHeap; /* GUESS: the name; for the pieces of a room's scenery */

extern cHeap *MemDefalutHeapPtr;
inline cHeap *&DefalutHeap() { return MemDefalutHeapPtr; }

void MemoryInit(int keepSystem);
void *_MemoryAlloc(unsigned int size, unsigned int align, cHeap &heap);

#endif
