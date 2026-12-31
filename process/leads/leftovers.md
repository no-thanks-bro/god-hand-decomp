# Wrong leftovers that are still there
- `ColiseumBattle` and `Quaternion_2` (`27bd0010`, `cVec::magnitude`, called by `cVec::normalize`): 30 other files that call it have the word, the game has none here. Both stand directly in front of a file
  that has only its text `bad_alloc` left (`literals_42bf20`, `literals_41f080`), the others do not. So the end of these two files is the place to look at, not the functions. Nothing to add or take away.
- Done: the seven sound files. They are compiled without `-g`, so their inline functions have sections of their own; `tools/cc.py` and `inline()` in `tools/deadstrip.py` treat them so. The game's are compared
  word by word, the others are named (`deadstrip.py --notes`: "taken out"), and one that is used is an error.
- Done: `PathFinding`, `cCollisionScroll`, `cMovie`, `cOtTag` (they came when these files were completed: a file that is not whole is not compared). A removed function leaves a word only with an odd number of instructions,
  so a wrong one is often one instruction off: a member that is read again in ours into a local (`int num = m_PointNum;`), a parameter with the value in place of the pointer to it.
- `literals_41f080` was no leftover file: `src/trans.cpp` (our name, 0x15ef10 to 0x15fcb8: lines, circles, `Trans`, `execFilter`) begins there; its `.bss` is 0x566e30, `cSubScr` has 0x566e40. Two small files show in the gap of 12 bytes behind `PathWait`.
- Done 31 December 2026: all others, only the two files above are left. What helped: a removed function with an even number of instructions leaves nothing, so change its form by one natural line (`if (!model) return 0;`);
  a getter `return m_Flag & flag;` leaves a word, `bool` with `!= 0` none; a removed function of a file with "bad_alloc" in front of the allocator: a `vector` of the library gives the game's order of the static members (`file_31d6e8`).
  `espBase` in the game has more small inline functions behind `setRotSpeed` (`deadstrip.py -v`): two getters with two results, three more setters of `m_Flag`, seven `bool` getters.
- Looked at again 31 December 2026, `ColiseumBattle` and `Quaternion_2`: both call `cVec::normalize` from functions that stay, so its copy and that of `magnitude` were in the original object; ours stand last and `magnitude` ends the section.
  Excluded: the borders of the files (no word `27bd0010` in the next file either, up to its end), the place of the end of the section (4 modulo 16: `obb` and `cCockTutorial` have the same and keep the word), an odd last function in front.
  The word itself is harmless: `deadstrip.py` puts what the game has.
