#include <new>
#include "memory.h"

enum {
    MEM_TOP = 0x7C0000,
    MEM_SYSTEM = 0x8A0000,
    MEM_SOUND = 0xF50000,
    MEM_SUB_SCR = 0x1110000,
    MEM_ROOM = 0x11C0000,
    MEM_END = 0x1FFB000
};

cHeap SystemHeap;
cHeap SoundHeap;
cHeap RoomHeap;
cHeap SubScrHeap;
cHeap EspHeap;

cHeap *MemDefalutHeapPtr = 0;
static unsigned int s_Top = 0;
static unsigned int s_End = 0;
static unsigned char s_Initialized = 0;
static unsigned int s_Top2 = 0; /* never read */

void MemoryInit(int keepSystem) {
    s_Top = MEM_TOP;
    s_End = MEM_END;
    s_Top2 = MEM_TOP;
    if (keepSystem != 1) {
        SystemHeap.init((void *)MEM_SYSTEM, MEM_SOUND - MEM_SYSTEM, 0);
    }
    SoundHeap.init((void *)MEM_SOUND, MEM_SUB_SCR - MEM_SOUND, 0);
    SubScrHeap.init((void *)MEM_SUB_SCR, MEM_ROOM - MEM_SUB_SCR, 0);
    RoomHeap.init((void *)MEM_ROOM, MEM_END - MEM_ROOM, 0);
    EspHeap.init(0, 0, 0);
    ObjHeap.init(0, 0, 0);
    ScrHeap.init(0, 0, 0);
    MemDefalutHeapPtr = &RoomHeap;
    s_Initialized = 1;
}

void *_MemoryAlloc(unsigned int size, unsigned int align, cHeap &heap) {
    if (!s_Initialized) {
        MemoryInit(0);
    }
    return heap.alloc(size, align);
}
