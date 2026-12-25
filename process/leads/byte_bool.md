# `-fbyte-bool`: `bool` has one byte in the game

An option of the compiler build itself (its help: "byte sized bool type"); without it `bool` has four bytes. No changed compiler is needed.
**Live since 25 December 2026** for all C++ files (`config/compiler.json`).

- **Symptom**: `r = 0; slti v0,x,LO; bnez; slti v0,x,HI; r = v0; andi v0,r,0xff`: 576 places in main and the rooms (three instructions `slti`, copy, `andi` close together; counted by a script).
- **Why**: `a && b` as the value of a `bool` function sets its result to 0, tests, sets it to 1. With one byte the result is a byte register that is set in two blocks. The copy stays because `slt` has no form that writes a byte,
  the `andi` because the pass "combine" cannot join it with a set in another block. With four bytes, and also with a `u8` result (the front end widens it to `int`), the value is a word and both are gone.
- **Proof**: `cObj::setId` (54 instructions, five tests, no loop, no call), `getEmNum` of r043, r04f, r803 to r805, r6xx, `chekcEmNum` of r402, `checkDevil`: complete with plain source, none with the four-byte `bool`.
  `cOl12` and `cOl13` (17 of 17 each) keep matching with `inline bool isInRange(const int &no, const int &min, const int &max) { return no >= min && no < max; }`, so the FAKE `toFlag` in `range.h` can go.
- **The whole build** with the patch: 82 of 82 files identical (`tools/verify.sh`).
- **Against it**: nothing found. All functions finished on 25 December 2026 were compiled with both: one differed, `stickValue` in `pad.cpp`; with `int isOut` it matches with both.
- The limits must be parameters: with constants in the test itself the compiler makes one subtraction and one `sltiu` of it. Object numbers go by value (`isIdInRange`, `objId.h`: no store to the stack), `getParts` by reference (`range.h`).
- `em->checkDeadFlag() != true` gives `xori v0,1; movn`; `!em->checkDeadFlag()` gives `movz` or a branch (r6xx has the branch).
- After the switch: members that are `u8` and hold only 0 or 1 can be `bool`; drafts with `u8` results, casts or `? 1 : 0` around a test are worth another look (`tools/retry_parked.py`).
- `bitTest` and `flagTest` (`bit.h`) return `bool` too: with `s64` the 1 of `bitTest(..) == true` was another constant than the one of a `bool` function, and one register over the calls was missing
  (`cOmBase::canTarget`, `dropItem`, `cOmDoor::setOpen`). All files that use them compare as before.
