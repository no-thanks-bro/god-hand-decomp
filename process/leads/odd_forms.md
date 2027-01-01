# The places marked FAKE: what was tried on 31 December 2026 (with -mvu0-use-vf0-vf15)

The marks that are not named here were not tried in this round (`DogRace`, `IK`, `dbObj`, the filters, the `goto vol` of the sde files).

- `cEma6::dispHands` (`one`, two places): the 1 has to be set in a block in front of the test, else `combine` makes `sltu` of `li 1; movz`. No difference: `no = 1` in front, `|=`, `++`, `? :`, a `switch`,
  an inline function for the test or for the whole piece, `int`, 1 minus the opposite.
  no more natural. No difference: a new variable, the value as argument, `const int &`, the tests written out.
- `cModel::addOtMeshScr`: the pointer has to be set in two statements; `PACKET_TAG *last = (PACKET_TAG *)&pMesh->m_Gs[..]; last += 10;` matches too. One expression (any cast, `offsetof`) or an inline function: 74%.
- `MessScript::beginPage`: also with -1 and 0xFFFF in the two arms; `? :` gives 83%.
- `cEm00::R1_arenaStand`, `pl00::checkPlCamera`: the address is kept in a register for something that is removed only after the registers are given; only a store to itself was found to do that.
- `cSndTransferList::Move`: the outer loop has no alignment `nop`, so it is no loop for the compiler; `for (;;)` around a `do` with the exit inside is the nearest (93%).
- `getTrackKey8`, `getTrackKey16`, `getTrackKeyFloat`: second loop inside the first, `for (;;)` with the exit first, `while (1)`: 10 to 85%.
- r205 `taskOpenDoor`: with the lines behind the loop in front of its `break` all instructions are right (89.5%); `g_Sce` and `Sys` have each other's register, and `li a1,1` stands one place too early.
  One more use of `g_Sce` turns the registers round.
- `cBgm::UpdateLevel`: without the empty loop only the `nop` in front of the last label is missing.
- `cEm00::Move` (`isCollision`): without it, or with `if (1)`, six instructions in front of the collision stand in another order (99.71%); `do { } while (0)` 99.42%.
- `stl_alloc.h` `_S_chunk_alloc`: the form of the library, `((_Obj *)_S_start_free)->_M_free_list_link = *list`, also with `_Obj *volatile *list`, does not load `_S_start_free` again (95.33%).

## Second round, 31 December 2026: solved

- `cModel::addOtMeshScr`: the inline `addOtPacket()` with `&m_Gs[frame]` and `&m_Gs[frame].last` as arguments.
- **Taken back by the main session** (they only steer the compiler, under another name; the marks stand again): an unused `switch` with invented cases (`cEm00::func_00249960`, `pl00::checkPlCamera`), an invented empty macro `DEBUG_CODE()`
  (`ChkLine`, `UpdateLevel`, `execUpCut`), an `if` with an empty body (`DogRace::moveBet`). A form is natural only when a programmer would have written it for what the function does.
- Both arms equal, or a result thrown away, while the game still has the test or the load (`makeMeshVertexPacketSkin`, `beginPage`, the three depth filters): left over by the programmers, no FAKE.
- `classFADE::move`: the file is not optimised, so the `goto` into the other branch is proven.

## Second round: not solved

- `ESP_CONTROL::isValid`: `inline bool isOk(u32 m) { if (m != X) return false; return true; }` with `return isOk(m_Magic);` has all instructions, but m_Magic gets $v1, needs $a0 (77.8%). For $a0 the value has to be used in a second block
  (then the register allocator gives it the register of `this`), as by the second test. Not enough: a `switch`, a reference, a pointer, `bool` as result, an empty loop.
- `cActionButton::move`: with `g_Sce->` only `li a3` and `lw a0` are exchanged (99.32%): the load has to depend on the store into `m_Push`. A store through a `u32 &` does that, but then other registers change (95%); `Sce()` lets the address
  leave the loop (life 3 in place of 1). About 120 forms with inline functions for `stopKey` and `m_Push`.
- `main`: every outer loop (13 forms, also the inside as an inline function) takes `lui Movie` and others out of it (83%); it was a `goto`, or something that is no loop for the compiler.
- `taskOpenDoor` of r205: `while (1) { sleep(1); break; }` matches too. The address of `g_Sce` counts as used in an inner loop. 60 forms of the outer loop: at most 90.7%.
- `getTrackKeyFloat`: search functions, a flag for "found", `break` with a test behind it, nested `if`s: 11 to 51%.
- `cEventSeqPlayerCommon::checkNotMotion`: not tried; four searches with one way out.
- `cEm00::Move` (`isCollision`): an empty loop at each of 52 places changes nothing; the address of `hit` is taken in front of `ChkHit`, so the compiler saw a test in front of it.

## Fourth reader, 31 December 2026: `cSndTransferList::Move`, `ElectricTask`

- `cSndTransferList::Move`: a search function `next()` that is inlined (result `int`, `bool` or the pointer, the 0 stored inside or outside; `do`, `for (;;)`, `continue`): 81 to 83%, the result is tested again behind the loop. `return Move();`
  83%: the compiler keeps a call, a function without a value is not turned into a jump. `i` in front of the outer loop with `break` 80%, a flag 50%, the restart by `i = 0` in one loop 78%. The mark stays.
- r505 `ElectricTask`: the test as the condition of the loop (`while`, `for`, 5 forms) 61%, the loop's own flag `isLoop` 81 to 89%, inline functions for the test (value, `const bool &`, `int`, `bool`) 88 to 89.6%, `== false`, `!= true`, the
  tests exchanged, two `if`s 86 to 88%. Only a variable with 1 in front of the loop, compared in the first test and nowhere else, matches. The mark stays.
## Third round, 31 December 2026

- **Solved: a `goto` to a piece behind several branches = an inline function with early `return`s.** `cTaskWork::move`: `resume()` with the `switch`, `default: return;`, the two common lines behind the `switch`, and `move()` asks `m_State` afterwards.
  `newObjData`: `pObj = setObjData(pObj, id, id2); return pObj;`, the inline returns `pObj` or NULL. `return setObjData(..)`, `return`s in the function itself (99.4%) or `pObj = NULL; return pObj;` inside are not the same.
- r205 `taskOpenDoor`: `if (way < 10.0f) { pos = ..; way += speed; } else { break; }` is not turned round either and needs no loop (89.5%, all instructions): left are `g_Sce` / `Sys` exchanged and `li a1,1` one place too early.
  A macro `do { Sce()->sleep(n); } while (0)` for all tasks is refuted: put into 12 rooms it changes 62 of 76 functions.
- `getTrackKeyFloat`: the interpolation inside the second loop (35%), the second search as a function (28%), one search function used twice (19%), nested (11%). The game has the two early `return`s behind the last `return` in front of `between`,
  so `between` is the end of the function and both loops leave towards it.
- `checkNotMotion`: the four searches as an inline function with references or a struct for the place: the values stay on the stack (5%). Next: an inline that returns a number, the places in members or globals.
- Not reached: `cEma6`, `cActionButton::move`, `main`, `isValid` (for `isValid` see `cEspVecPool::joinFree` in `idioms/regs.md`: a use that is gone after the registers are given can be a store of the same value).

## The search for odd forms without a mark, 31 December 2026

Two searches by script over `src/` and `include/`: one by patterns, one with the warnings of clang-tidy. "Hits" are what the scripts printed, wrong hits included; the other columns count the places that were changed in this round.
Tested means: the plainer form was compiled and every function of the file compared with the present code. Left out: `cOmBase`, `cMcBoot`, `dbObj`, `Quaternion*`, `main`, `texture`, r501, `cSnd`.

| kind | hits | made plainer | marked FAKE | comment "in the game too" |
| --- | --- | --- | --- | --- |
| `goto` | 34 | 0 | 0 | 0 |
| `do { } while (0)` | 7 | 0 | 0 | 0 |
| loop that runs once | 2 | 0 | 0 | 1 |
| empty body of `if`, `while` | 20 | 0 | 0 | 0 |
| `if` and `else` alike (75 with the texts blanked; 58 real ones tested, none can be joined) | 75 | 0 | 0 | 55 |
| store to itself | 2 | 0 | 0 | 0 |
| set twice in neighbouring lines | 9 | 0 | 0 | 3 |
| label that nobody uses | 1 | 1 | 0 | 0 |
| comma as a condition | 1 | 0 | 1 | 0 |
| constant as a variable | 94 | 1 | 7 | 0 |
| local reference | 8 | 0 | 3 | 0 |
| `const int &`, `const f32 &` and the like | 105 | 3 | 8 | 0 |
| inline function that can go or has a double | not counted by a script | 8 | 0 | 0 |

- **Read, natural or marked before:** all hits of `goto`, `while (0)`, empty bodies, store to itself, `volatile` (8), `x + 0` (15), `x * 1` (14), casts of functions (8). The `goto next` of `cMcLoad` and `cMcSave` and the `goto disp` of the sde files were only listed, not tried.
- **Listed, not judged one by one:** 145 unused parameters, 619 includes that clang calls unused, 155 local copies of a variable (the numbers among them were tested), 294 `== true` and the like, 292 `switch` with equal neighbours.
- `getPrev()` / `getNext()` (4 files) and `getGroupEnd()` (11 files) need their `const int &` in most files; no mark, the same function stands in several files.
- The three `isIdFrom()` / `isFrom()` / `isObjId()` compare a number with a constant that the game has in a register; `isInRange()` of `range.h` and `isIdInRange()` of `objId.h` do not give their code. One common function is still to be found.
- Plainer forms that also match and were left as they are: `w2`, `h2` in `cScrSpriteDraw.cpp`, `time` in `cOmb3.cpp`, `val` in `sde_ssq.cpp`.
## Fourth round, 31 December 2026

- **Solved.** `cEma6::dispHands`, `cEm00::dispHands`: two lanes found the same independently (`isMirror()`; the variable `isDisp` for both hands). `getInitSeqPtr`: the `if (m_CutType == 0) { continue; } else { continue; }` of its sisters. `cBgm` `isLevelSet`: `inline bool f() { return a == b && c == d; }`
  makes `sltiu; daddu` (a copy without `andi 0xff`); 1,155 forms with a variable or two `return`s do not.
- `ESP_CONTROL::isValid`: `if (== 0xCDCDCDCD) return 1; else if (== 0xDDDDDDDD) return 0; else return 0;` matches too (any second constant with the bits set), but nothing in the game shows that number: not taken. 49 forms.
- `cScenario::execUpCut`: `no = 0;` in front of `upCutTask()` in the other branch matches too; nobody reads it: not taken. About 40 other forms with inline functions, `return`s and `setTaskNoStop()`: at most 90%.
- `cBgm::UpdateLevel` (the `nop`): a loop with `break` around the whole or around the other branch: at most 92.5%; a getter with a loop inside matches and is no better.
- `cEm00::Move`: `isCollision` is a real variable: it has to be set in front of the long `if` / `else` (so that only `gcse` finds out that it is 1); an inline function that returns 1, or the collision as an inline function (nested, early `return`): 98.3 to 99.7%.
- `pl00::kickBomb`: `pBomb` needs two assignments that both live. A function that gives the bomb or NULL (`getBomb(pObj)`) with `setThrow` through `pObj`: 97.4%, all registers right, but the test for NULL stays (`b` for `bnez`). About 75 forms.
- `getTrackKeyFloat`: about 11,000 forms with `process/tools/mini_variants.py`: 5 kinds of loop, 5 of the test, nested, second loop as a function, `break` with a test, exit first with `return` inside: at most 72% of the lines. `8` and `16` not tried by themselves.
- `checkNotMotion`: the tail written out at each success, or as an inline function: 11 to 21%, 165 instructions for 159.
- r205 `taskOpenDoor`: 36 plain loops (`way` from 0, `door->m_pPos->z +=`): at most 82.6%, the loop is turned round.
- Not reached: `ChkLine`, `checkLineSolid`, `DogRace::moveBet`, the statement without effect (`R1_arenaStand`, `checkPlCamera`: only read; a store that is removed after the registers are given).

## Fifth round, 31 December 2026

- **Solved: a jump back to the top that is no loop for the compiler = an inline function that ends with a call of itself** and has a result (`return moveNow();`): the compiler turns it into a jump, without the notes of a loop.
  `cSndTransferList::Move`. Without a result (`void`) it stays a call.
- `main`: matches in the same way: everything from `gameInit()` on as `inline int gameLoop()`, behind `softReset()` `return gameLoop();`, and `main` ends with `return gameLoop();`. Not taken: the `goto` says the same more plainly; for the main session.
- `getTrackKey8`, `16`, `Float`: 886 more forms of `Float` (a test behind the loop on the same condition as the `break`, which the compiler could have joined; the search as a function that gives the key, the number or `bool`; a `switch`): at most 53% of the lines.
  Cause: the end of the first loop runs into `return` of the last key and the found key goes past it. Without a jump only a test behind the loop can say which it was, and the compiler never follows a known value through the place where both ways meet.
- The statement without effect (`R1_arenaStand`, `checkPlCamera`): what keeps the address has to be alive until the registers are given. Refuted (76 forms), because all of it is gone before: a reference to the member that is not used, an argument that is
  not read, an empty debug function, a member read into a local, getters, `? :`, both arms equal (that leaves the test). Left are a store of the member to itself (also as setter with getter), and a result that nobody reads if it needs
  more than one branch: `if (m_Mode == 1 || m_ModeOld == 1) ret = 1;`. The game does not show which.
- `DogRace::moveBet`: any question for `m_Flag58c` behind `moveTestKey()` matches whose answer nobody uses: `bitCk`, `flagTest`, the line of the test keys of Slot1 and Slot2 (`if (bitCk(.., FLAG58C_TEST) && (Sys.m_Key.m_Onon & ..)) { }`) with nothing in it, a test switched off with `&& 0`. The game does not show which; without it 97.24%, the key asked through an inline function 96 to 97%.
- `ChkLine`: two of the three empty loops are enough: in front of the `if`, and at the end of its `else`. A clamp function with a result, `min()`, `? :`, one real `do { .. break; .. } while (0)` or `while (1)` around the piece: at most 97.10%.
- `checkLineSolid` (`isHit`): the search for the object as an inline function 88 to 89%, `(*pObjNum)++` for `= 1` 85%, setters 97.8%.
- `cActionButton::move`: 30 more forms (the call in a function of its own with `g_Sce` or `Sce()`, the key and `m_Push` in one function, the function as a pointer or reference in a local): `g_Sce` 99.32%, `Sce()` 81%, a reference to `m_Push` 77%.
- `checkNotMotion`: only read. Six values leave the four searches; in the game they are in registers or were moved to the stack by the compiler. A function would need references or a struct, and both put them on the stack.
- `dbObj` has no mark any more.
## Second half of the audit, 31 December 2026: stopped early, what is done and what is left

Every change was compiled by itself and the whole object (code, data, references, symbols) compared with the one before.

- **Done: the includes.** Of the 619 that clang calls unused 255 are out. 4 more can go in the files that were left out (`Quaternion_2`, `texture`, `cSnd`, r501). The others change something:
  mostly `<new>` (its table and text are in the object) and `<stl_algobase.h>`, some give a compile error (`moji.h` in 10 files). Do not try them again.
- **Done: `goto disp`** of `sde_acx`, `sde_adxt`, `sde_afs`, `sde_aix`: the drawing and the `return` written out at the place of the jump give the same object.
- **Done: `goto next`** of `cMcLoad`, `cMcSave`, `cMcBoot` (`fileCheck`, `fileLoad`): marked FAKE. The game jumps straight to the block of step 0 and does not set or read `m_SubStep` again (only `cMcBoot::fileCheck` stores a 1),
  so nothing that goes through the `switch` again can be it. Compiled: a loop around the `switch` with and without `m_SubStep = 0` 17 to 37%, a call of itself 82 to 91%, the block written out at each jump 27 to 79%, a loop in step 1 that step 2 enters (`cMcBoot`) 58%.
- **Done: one function for `isFrom`, `isIdFrom`, `isObjId`, `isSameKind`**: `isIdFrom(int, const int &)` and `isSameId(int, const int &)` in `objId.h` fit all five files; three FAKE marks are gone. Both parameters by reference fit three files only.
  `isIdInRange()` cannot be built on `isIdFrom()` (`cObj::setId` 49%), and `setScrollFlagScrollLayer.cpp` needs its own `isIdIn()`. `isNotSame` of r501 was not tried.
- **Done: the plainer forms.** `w`, `h` used directly in `drawRectLine` and `drawTexRot`; `limitInt()` of `range.h` for `clampTime` of `cOmb3`; `SdeVolMul` and `SdeAngToPan` of `sde_ssq` without the second variable.
- **Not begun:** 155 local copies, 294 `== true`, 292 `switch` with equal neighbours, 145 unused parameters.

## Sixth round, 1 January 2027: the marks that nobody had tried

- **Solved.** `cOm27` to `cOm2c` (the number of the pieces): a setter of the base class for the list and its number, `setPieceList(m_Piece, PIECE_NUM)`; it matches in all 53 files of the family, also in those without a mark.
  `cOmWeapon::R1_parent`: `pRoot->setRot(..)`. `CreateCannonBall`: a getter with a result by reference, `getMove(cannon)`. `getJumpUpPoint`: one function for all numbers of the file, `toFloat(value, unit)`, so that the unit is an argument.
  `cActionButton::move`, the loop: nested `if`s in place of `continue`, and `next = ..; tag = next; } while (next);` at the end of the body.
  What they have in common: **a constant or an address in a register of its own = an argument or a result of a small inline function.**
- `cSubScr::moveMovie`: only a function that gets `movieWait` by reference or pointer; that is the reference under another name. `callee_types.py --pairs` finds nothing here, nor for the two marks of `esp07::Trans`.
- r003, r105 `MoveFlag`: the game **reads `FLAG_NUM` from memory** through an address that was taken in front of the loop (no register was left for it, so it is made anew). An inline function with `const int &` for the delay, for the rest of the body from five
  different places, or for the whole loop: at most 96.9%; by value the compiler works the product out.
- `esp18::Trans`: 90 forms. In `TEX0_1` of the whole screen only `th` may be a variable (also one declared in that arm); in the other arm one of `psm`, `tcc`, `cld`. All sizes as variables: 98.6 to 99.0%.
- `acxEditVol` (and its three sisters, `goto vol`): written twice 93.8%, in four places, with a setter, both keys in one `if`, an inline function that says whether a key was down: 78 to 90%. The game's two arms jump to the common piece each by itself.
- `SdeCurveVolGet` (`goto end`): `return 0` everywhere 65.7%, a shared inline function for both curves 80%, `break`, `else`, the test turned round: 45 to 61%.
- `cVram::sendImage`: `lines++` in the test, `rest` as a variable, the product written again, a last line: 45 to 72%.
- `cMcBoot::fileLoad` (`setEnd`): setters by value of eleven types, by reference of four (`s64`, `long` match like `u64`), seven forms of the last line of `isFile()`: 71 to 91%. `loop.c` joins two constants that leave the loop unless one is 64 bits wide
  or both are used behind the loop.
- `pl00::moveGodReel` (`isCommand`): the address of `no` was taken. `no == COMMAND_DEAD_PAN` in a function by value, the call of `isReelCommand` in a function with `const int &`, without the copy `skill`, matches too; all by value 95.8%. 55 forms. Not taken.
- `cActionButton::move`, the load of `g_Sce`: again 99.32% with the nested `if`s (9 forms).
- `pl00::kickBomb`: the game copies `pObj` into `pBomb` behind the test of the kind, asks `pBomb` for its parent and place, and throws `pObj`. 50 forms (the tests, the range of the place, the throw, the whole body as inline functions; the cast through a reference;
  `pBomb` outside of the loop): 36 to 81%. Only a `pBomb` with two values comes near, `cOm60 *pBomb = 0; if (pObj->isId(OBJ_ID_OM64)) { pBomb = (cOm60 *)pObj; } if (!pBomb) continue;` with the throw through `pObj`: 97.4%, the test for 0 stays.
- r205 `taskOpenDoor`: the wait as an inline function with a loop of its own (`do`, `while`, `for`), the wait, test and step as one function with a result, a function that calls itself: 55 to 73%.
- Not reached in this round: `isValid`, `checkNotMotion`, `getTrackKey...`. `checkLineSolid` (`isHit`) only read: the same cause as `setEnd`, two constants 1 of one loop that the compiler would join.
