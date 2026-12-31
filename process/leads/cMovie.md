# The films: `cMovie` (0x2b48a0), `cMoviePlayer` (0x2d36e8)

- `src/cMovie.cpp` is whole. `ALLOC::clear`, `Alloc` and `Free` are inline functions defined at the end of the file: they come behind the initialiser.
- `cMoviePlayer` (0xAC bytes, our name) has its own file since 27 December 2026, 0x2d36e8 to 0x2d4dc8; all match; `WaitDma` is one block (`asm_waitdma.md`). `InitPacket`: `int num = w / STRIP_W;` in front of the packets, as in `SetPicture`, not in the head of the loop.
- 0x2d3200 to 0x2d36e8 is `cSndTransfer` (our name, whole): one order of sound data to the I/O processor or the sound processor. Its users 0x2d2dc8 to 0x2d3190 (`cSnd_2`) are the queue:
  first the order that is running (0x0), 16 orders from 0x40 on, 0xC40 the next number. `include/cSndTransfer.h` is all they need. `cSpline` begins at 0x2d4dc8 and is whole.
- `mwply.h`: the library (`mwPly...`). 0x346848 gives the state, 0x345ec8 stops, 0x345f48 (handle, 0 or 1) pauses, 0x345b88 asks for the pause, 0x3443c8 destroys: by use only, not named yet.
- Leftovers not written: two behind `Start` (`27bd0130`, `27bd0010`), four behind `MoveEndCk` (`27bd0010` three times, `27bd0020`); the first with the big frame surely uses the text "MFS:%08x.%08x" (0x44b260), a film from memory.
