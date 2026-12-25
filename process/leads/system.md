# System files (memory, modules, pad): what they have in common

- `cHeap.cpp` (0x2a9498, `cHeap` and `cPool`) and `memory.cpp` (0x30ecf8, the heaps and `_MemoryAlloc`) are files of their own: each begins its literals with "bad_alloc", and both had a block of literals without a file in the table. The file at 0x31d2b8 is not `memory` but `scroll_set` (makes the scenery of a room; its last functions are templates of the C++ library).
- `cHeap` has an inline constructor that calls `release()`; the initialiser of `memory.cpp` therefore calls `release__5cHeap` five times. `ObjHeap` (0x754c10) and `ScrHeap` (0x754c20) are defined in another file (`dbObj`), but declared in `memory.h`.
- **.bss from 0x752780 on is in the order of the files**, not a heap of common variables: `main`, `memory` 0x754200, `dbObj` 0x754250, `classPAD_WORK` 0x755800, `stageData` 0x755880, `scroll_set` 0x7558a8. Look there first for the variables of a file behind `main`.
- `cPool` gives out elements of one size (0x149400: 0x480 bytes, `num` of them) and has its link behind each element. Users: 0x149378 to 0x149580, 0x150418 to 0x150608.
- `cRelSys.cpp` is complete. `CheckSleep` (0x201108) of `cDvd` and `getRoomData` (0x2c5028) of `cScenario`, with `SCE_ROOM_DATA` (0x14 bytes, 111 rooms), are declared for it; the files of these classes define them.
- Next: `scroll_set`: 0x31d1b0 (now in `rnd`) uses its variable 0x7558a8 too and calls 0x31d658, so the file begins at 0x31d1b0 or before. 0x31d6e8, 0x31d778, 0x31d928 are `oom_malloc`, `chunk_alloc` and `refill` of the allocator of the C++ library, with its variables at 0x3c4030 and 0x3c4070 to 0x3c407c.
- Then `pad` (0x31a088) and `classPAD_WORK` (0x31af40): not begun.
