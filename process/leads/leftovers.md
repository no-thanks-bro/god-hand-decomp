# Wrong leftovers that are still there

- `ColiseumBattle` and `Quaternion_2` (`27bd0010`, `cVec::magnitude`, called by `cVec::normalize`): 30 other files that call it have the word, the game has none here. Both stand directly in front of a file
  that has only its text `bad_alloc` left (`literals_42bf20`, `literals_41f080`), the others do not. So the end of these two files is the place to look at, not the functions. Nothing to add or take away.
- `espEmitter`, last word: `27bd0020` in the game, `magnitude` (`27bd0010`) in ours: a function of eight bytes more frame in its place, or another function that calls it.
- `espEmitter`, `espWork` after the type functions: the inline methods of `espBase` in the game's order are the list that the tool prints; ours has fewer (`0002102b` = `return x != 0;`, `ac82011c` = a setter of 0x11C).
- `file_31d6e8`: the game has no written out `allocate`, `deallocate`, `_S_round_up` of the two allocators, only one word `27bd0070` behind the initialiser.
- `cMoviePlayer` (`27bd0070 27bd0030`): `_S_chunk_alloc` and `_S_refill` of the allocator, which the game has in `file_31d6e8`; the sound files have the same two (below), because their inline functions have
  sections of their own (no `-g`, `tools/cc.py`). Not looked at: whether this file is without `-g` too, or takes `std::string` from another header.
- `cOmBase` after `__tf7cOmBase`: one setter (`sh` to 0x5F4) too many.
- Done: the seven sound files. They are compiled without `-g`, so their inline functions have sections of their own; `tools/cc.py` and `inline()` in `tools/deadstrip.py` treat them so. The game's are compared
  word by word, the others are named (`deadstrip.py --notes`: "taken out"), and one that is used is an error.
- Done: `PathFinding`, `cCollisionScroll`, `cMovie`, `cOtTag` (they came when these files were completed: a file that is not whole is not compared). A removed function leaves a word only with an odd number of instructions,
  so a wrong one is often one instruction off: a member that is read again in ours into a local (`int num = m_PointNum;`), a parameter with the value in place of the pointer to it.
- `literals_41f080` was no leftover file: `src/trans.cpp` (our name, 0x15ef10 to 0x15fcb8: lines, circles, `Trans`, `execFilter`) begins there; its `.bss` is 0x566e30, `cSubScr` has 0x566e40. Two small files show in the gap of 12 bytes behind `PathWait`.
