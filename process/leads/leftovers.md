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
- `dbObj`: `.data` 0x3c3d18 is `ObjNo` (`= 0`, so not in `.bss`); behind it a `cIDPoint` {0, 150} and two `cIDColor` of a removed function (`drawObjNum`), whose last word is the `27bd0030` behind `addObj`.
  The one behind `init_genrand` is `init_by_array`, as published by the authors of the Mersenne Twister. Open: `27bd0030` behind `MoveEffect` and behind `makeObj`, no text or number is left of them.
- **`dbObj` is two files.** `mt` stands in front of the lists in `.bss` (0x754250); within one file it always comes behind them, whether static, global or with a value, because objects with a constructor go first.
  The second "bad_alloc" (0x450b08, `literals_450b08`) is the first text of the file in front: `mt19937` (0x30f2b0 to 0x30f5ef: the random numbers, `operator new` and `delete`; `.data` 0x3c3d08, `.bss` 0x754250).
  `dbObj` begins at 0x30f5f0 with `releaseObjAll`; `MoveEffect` goes to `file_30eee8`, whose header has it. GUESS: that `operator new` and `delete` belong to the first (they need `<new>`, the random numbers do not).
  Tested as a whole: 82 of 82 files identical, 6316 of 6329 functions. Ready as `process/parked/dbObj/split_mt19937.diff` (`git apply -p1`). Not landed: it moves `randToFloat` to `src/mt19937.cpp`, and its
  place stands in the list of allowed assembly (`tools/check_rules.py`) and in `README.md`; both lines are for the main session. Until then `INCLUDE_DATA` stays in `src/dbObj.cpp`.
- **Tried in the source, 31 December 2026** (11 changed texts for each of the two: the place of `<new>`, `<string>` in its place, the vector through an inline function by reference and by value, a named copy, unused functions
  behind and in front, even, odd, inline, static): the word stays in every one that keeps the functions of the game right. It has to: `normalize` is called, so its copy is written, and that needs `magnitude` (7 instructions).
- **What the two have in common**: `magnitude` ends the section, and nothing is left of the next file. For `ColiseumBattle` that is `literals_42bf20`. For `Quaternion_2` it was hidden: `trans.cpp` had `#include <new>` only for the text `bad_alloc`
  at 0x41f080, it uses nothing of it, and its own first literal `TRANS` stands at 0x41f090, a multiple of 16. So 0x41f080 is a file of its own again (`literals_41f080`, landed; still a guess, nothing else in the game shows this file).
  In all 14 other files that end with a removed function of odd length the next file has functions, and the word is there. So it is probably the linker, not the source: the padding behind the last function belongs to no function, and with nothing
  behind it both are cut in one piece. Two cases are few for a rule.
- `leftovers.patch` (beside this file; `git apply process/leads/leftovers.patch`) teaches `tools/deadstrip.py` this rule. With it the steps of `ColiseumBattle`, `Quaternion_2`, `obb`, `cArea`, `cCockTutorial` report nothing wrong; the whole build was not run with it.
  It changes only the note, never the bytes. The main session decides: land it, or leave the two notes.
