# Effects (`esp..`, `espEmitter..`, `espSys`): how they work

- `SetEffect` looks up a file of effect data by type and id; it begins with "EST\0", its count is at 4, from 0x10 on stand `EST_DATA` of 0x2F0 bytes. 0x3066d0 makes one emitter for each (0x300458 by `m_EmitterId`,
  0x303a30 fills it in). An emitter makes its effects with `PullEsp`, 0x300ef8 fills one in (6,296 bytes: most members of `espBase` can be read there), then slot 3 of the effect. 0 from slot 3: it is removed.
- Pool: 0x400 effects of 0x400 bytes at 0x61b7c0; three bit fields of 0x80 bytes: 0x71b7c0 used, 0x71b840 to be removed, 0x71b8c0 removed in the next frame.
- What the slots do. `espWork`: 3 set up, with the `tagEFF_PARAM` of the emitter; 4 move if `FLAG_STOP` is not set, calls 2, the move itself; 5 draw if not hidden, calls 16, the drawing itself; 6 vanish after n frames;
  7 set the last frame. `espBase`, all called by 0x2fbfb0 in this order: 9 step the picture, 1 = ended; 11 to 14 not read (movement); 15 after the speed was added to the position; 10 leave the parent at `m_DetachFrame`.
  `espEmitter`: 3 set up; 4 move and make effects; 5 set the last frame; 6 fill in one effect; 7 turn; 8 move; 9 speed and gravity; 10 leave the parent.
- `cNode::getWorld...()` and `getLocal...()` return a `cVec` by value (hidden first argument); the classes copy a `cVec` in two ways: whole (`lqc2`) and x, y, z only, with a test for the same address (`operator=`).
- `espBase` 0x188 and 0x1f8 are set like a `cVec` of 1, but are not aligned to 16: a type of four floats without a name yet, `f32 [4]` in the header.
- `espStrip`: buffers from `_MemoryAlloc` in 0x2ebd10.
