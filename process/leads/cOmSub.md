# cOmSub (0x1c5f40 to 0x1c7d98, in src/cOmThrow.cpp)

- Not begun but for reading. Moves an object or a part along a way; `include/cOmSub.h` has the members. The rest of `cOmThrow.cpp` is done.
- 0x1c5f48 (type 1), 0x1c6cb8, 0x1c7138, 0x1c7310 are the ways to move; `m_Step` 0 begins, 1 speeds up, 2 goes on, 3 is the end. They return 1 while it moves.
- 0x1c5f48 has the same block four times: `m_pPos` plus the way of this frame, then a loop over `m_pChild[8]`: the same way for each child, and `setPos(*m_pPos)` (virtual, slot 0x70)
  when the id of the child is in one of four ranges (0x100 to 0x1FF, 0x200 to 0x300, 0x300 to 0x500, 0x500 to 0x600; `isIdInRange()` of `objId.h`). So one inline function for the block.
- 0xF0 is the speed, 0x50 the way so far; `m_Reverse` turns the speed round (`* -1.0f`) at the start. 0x1c6968 and 0x1c6a60 call 0x1c6a90 with a flag (1 in the first).
