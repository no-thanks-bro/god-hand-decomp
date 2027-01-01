# The places marked FAKE: what was tried

## Ninth round, 1 January 2027: the places that nobody had touched

No mark went; one got smaller. Numbers are from `tools/try.py`, where "small" is said from single functions compiled without the headers of the game.

- **`esp18::Trans`, half solved:** `th` is a plain variable that each arm sets (9 and 8, like the sizes of its two pictures), no mark needed. Left is one 1 that is in a register in front of `setAlphaReg()`. Any one of these as an `int` variable matches: `cld` in both arms
  (now in the source), `eop`, `pre` or `nreg` of the GIF tag, `COPY_BEFORE` in the test of `m_DrawType`, `psm` or `tcc` of the small picture alone. Not: `zte` 99.79%, `psm` in both arms 99.57% (98.83% with `th`), `tcc` in both 98.94%,
  `tw` and `th` as variables 98.83%, no variable 90.97%, inline functions for TEX0, TEST or the GIF tag with numbers as arguments 89.4 to 91.0% (the number is put in, no register). About 75 forms.
- **`R1_arenaStand`, `checkPlCamera`:** no store is needed. Small, about 470 statements, the same list for both: what matches is a question about a member of the object whose answer does nothing, if it has **two parts** (`a || b`, `f > 0.0f && f < 1.0f`, a range) or is a comparison of
  floats in an inline function; in `checkPlCamera` also as `if (..) return;` at the end. Also a bit that a `u8` cannot have (`bitTest(m_Byte, 8)`), and `m_F *= 1.0f`. A question with one part is gone too early. Plain 94.05% and 33.33%. So a question stood there whose
  body is gone; which one the game does not show. The marks stay.
- **`moveBet`:** 10 forms. Any question for a bit of `Sys.m_Flag58c` behind `moveTestKey()` matches, one part is enough (`bool isTest = bitCk(..)`, an empty `if`, a key read only in the test mode into a local nobody reads); the address or the first word in a local 97.24%,
  in front of `moveTestKey()` 95.23%. Same kind as the two above.
- **`isValid`:** 13,800 small forms (8 types of the member, 12 of the result, about 70 bodies) and 30 more. Only a second question about `m_Magic` with the answer 0 on both ways matches: another value (1, 5, 0x8000, 0xABABABAB ..), a half of it, `< 0`, `> 0xCDCDCDCD`; not the
  value 0, not another member, not a question without a `return`. So probably a second known value stood there. Nothing in the game sets or asks for one.
- **`getTrackKey16`** (21 forms): nested with everything inside 14.18%; only `between` inside the second loop 22.7%; the exit test inside the loop (`do`, `while (1)`, `for (;;)`) 9.9 to 58.9%; `break` and a test behind the loop 30 to 32%;
  `if (i < num) { while (1) { .. if (++i < num) { continue; } return last; } }` for the second loop 72.5%. Why a jump is left: `loop.c` moves only pieces without a jump or a loop of their own out of a loop, to the last barrier of the function. The game has
  `return last`, second loop, `return no`, the two equal keys, `between`: so `between` is the last text of the source, and the second loop stands behind `return last`, out of the first loop.
  **`getTrackKey8`** has the same two jumps, only 3 forms: `break` and a test 66.84%, `between` inside the second loop 63.78%, nested 41.62%.
- **`goto next`** (`cMcLoad::fileCheck`, compiled now; the other five not by themselves): a call of itself 95.54% (the call stays, the function has no result), a loop inside `case 0` that the other steps enter 76.47%, a flag and the block again behind the `switch` 72.5%, the block as an
  inline function with a result 71.6%, `while` in place of `if` at `CheckCommand` 62.9%, the step in a local with a loop around the `switch` 27.3%, `do .. while (isNext)` 24.1%. The `goto` is the only form that matches.

## Eighth round, 1 January 2027

- **Solved: `createBomb`, `moveGodReel`, and the helpers `isSameId`, `isNotSame`.** `range.h` has two general comparisons: `isFrom(const int &, const int &)` (`createBomb`, `cEventActor`, `setScrollFlagScrollLayer`) and
  `isSame(int, const int &)` (`moveGodReel`, r300, r501, r607). All four pairs of by value and by reference were compiled for each file: "first by value, second by reference" is the only one that fits all users of `isSame()`.
  In `createBomb` the first has to be a reference too. `isIdFrom(int, int)` is left for `cEmManage`, by value. `isInRange()` cannot be built on `isFrom()` (`moveEm22Swell` 97.5%, `movePlayPendulum` 90.5%).
- **Solved: `esp07::Trans`, the variable with the 1:** it is the place in the order table, `int z = 1;` with `addOt(z, ..)` at the end, as in `esp18::Trans`. Every constant of a mark is worth this question: what else in the function has this value?
- `esp07::Trans`, the limit for `rate`: what it does: behind it `s_CenterQ = 1.0f` no longer shares the register of `rate`, but that of the 1.0f of the corners, which leaves the loop. A plain `if` that is never true does not do it (one test, two tests, a `return`,
  a test of `z`: 93.9%), only an `if` with an `else if` behind it. About 70 forms. Nothing in the game shows which question it was.
- `esp18::Trans`: the 1 (`tcc`) is set in front of `setAlphaReg()` and lives in $s0 over the call, also as the 1 of `m_DrawType != 1`; for `z` no register is left. So it was a variable or an argument, not a number. `th` is the last variable in the word of the whole screen:
  the constants up to it and behind it are joined apart.
- r501 `leave` (the empty loop): **proven to be a loop that is gone**: the game has a `nop` in front of the label at 0x544, the place behind the `if` of `exec()`. Tried at 14 places (constructor, `exec()`, `leave()`, the two setters): only between `setStartPos()` and `goToPlayer()` it matches;
  at the earlier places everything but this `nop` is right (98.6%). Without it 91.9%, whichever rule of the compiler is off. Same kind as `UpdateLevel`. Nine forms of `isLost()` and `exec()`: at most 96.5%.
- `cScenario::execUpCut`: the cause: the compiler (`cse`) keeps the variable and not the register of the result only if the variable is named again **behind** the block, in front of the next label. `upCutTask(); no = -1;` in the other arm matches, as `no = 0;` in front of the call does; nobody reads it: not taken.
  20 more forms (`switch`, `? :`, `return`s, a function that starts the task, sets the mask and returns the number): at most 90%.
- `pl00::kickBomb`: `pBomb` loaded a second time from the list (`*pNow`, `p[-1]`, 9 forms): at most 92.1%; set once, the compiler replaces it by `pObj` in every later block.
- `cVram::sendImage`: a size that is set twice lands in `lo`, set once in a register (75.2%). The related `setTransImage` counts the lines, `(all + line - 1) / line`, and does not use the number, but in two arms. Here about 290 forms: this count with one arm and with two, `lines++` for a rest, the size in each `case`, inline functions.
  Only the size written again behind a test of the remainder matches, with or without a variable for the remainder.
- `goto next` (`cMcLoad`, `cMcSave`, `cMcBoot`): only thought through. The jumps go from one `case` into another and `m_SubStep` is not set again, so neither a loop around the `switch` nor a call of itself can give them; in `fileLoad` they come from two different `case`s.
- `checkNotMotion`: the four searches with `break` and a test of `cut` behind each (nested, or in `do { .. break; .. } while (0)`): 24 to 44.7%, the best without `goto` so far. `getTrackKeyFloat` in the same way 49.2%.
- `cEm00::Move` (`isCollision`): plain 99.71%, whichever of the two rules of the compiler is off.

## Seventh round, 1 January 2027: the marks by cause (start here)

Solved places are not listed any more. With `tools/late_loads.py` two rules of the compiler can be switched off; "plain" is the form without the mark.

1. **A rule of the compiler, not the source: six marks.** Each rule was switched off alone, with the flags of the build; the plain form was compiled, nothing else was changed.

   | mark | plain, build 1.36 | rule 1 off (late loads) | rule 2 off (one constant of two widths) |
   | --- | --- | --- | --- |
   | `cSubScr::moveMovie` (`movieWait = 5;`) | 99.40% | MATCH | 99.40% |
   | `cActionButton::move` (`g_Sce->taskExec(..)`) | 99.32% | MATCH | 99.32% |
   | `stl_alloc.h` `_S_chunk_alloc` (the text of the library) | 95.33% | MATCH (`late_loads.md`) | not compared |
   | r505 `ElectricTask` (`m_IsEnd == true`) | 87.94% | 87.94% | MATCH |
   | `checkLineSolid` (`m_IsHit = true;`) | 97.79% | 97.79% | MATCH |
   | `cMcBoot::fileLoad` (`m_IsEnd = 1;`) | 91.28% | 91.28% | MATCH |

   More forms of these six for build 1.36 are of no use; before this round each had 30 to 120. With build 1.36 `movieWait` as the only member of a `static struct`, or as an array, matches too: the same as the reference under another name.
   Plain and with both rules off still no match: `UpdateLevel`, `ChkLine`, `esp07::Trans`, `esp18::Trans`, `isValid`, `moveBet`, `R1_arenaStand`, `checkPlCamera`, `main`.
2. **Solved: r205 `taskOpenDoor`.** The first step of the door stood in front of the loop and once more at the end of its body: `z += speed; do { sleep(1); if (!(way < 10.0f)) { break; } way += speed; z += speed; } while (1);`. The compiler joins the two
   (`idioms/loops.md`). `while (1)` and `for (;;)` give 74%, because the compiler turns these round; the same loop in an inline function with `return` in place of `break` matches as well.
   Tried with the same thought: `main` (`gameInit()` again behind `softReset()`): 72 to 81%. The game has a label in front of `gameInit()` before the instructions are put in order, so it was a jump.
3. **Marks that looked too strict to this reader.** Decided: a mark goes only when a natural form matches.
   - `main` (`goto restart`): the label is proven (2), and every loop takes other constants out. A jump back to the start after a soft reset is what a programmer writes.
   - `getTrackKey8`, `16`, `Float` (`goto found`, `between`), `checkNotMotion` (`goto found`): the way out of a search to the piece that uses what was found, with a `return` or the next search between. C has no other way that does not ask again, and the
     game does not ask again. About 12,000 forms of `Float`.
   - `SdeCurveVolGet`, `SdeCurvePitchGet` (`goto end`): one common end of a C function.
   Not too strict: `goto vol`, `goto next` (the block is the same in several states, but nobody would jump into a `case`), all empty loops, the stores without effect.
4. **Still without a cause:**
   - `goto vol` (four sde files): 37 more forms. The call written twice loses because the two stores in front of it are joined; they are not joined when something stands between the `if` / `else` and the call: with the left arm in
     `do { } while (0)` 98.78%, one `nop` in front of a label too many. One `if` for both keys 69 to 78%, `? :` 88.9%, inline functions with `return` 86.4%.
   - `cBgm::UpdateLevel`: searched in the whole game: only two functions without a loop jump have such a `nop` in front of a label, this one and `cCockMiddleBoss::setObj`, whose source is a `for` that ends with `break` in its first turn. So a loop that runs once
     stood around `m_Level = m_pLevel->m_Level;` alone, behind the `return`. With the test inside the loop 37 to 60%, `for (p = m_pLevel; p; p++)` 92.5%.
   - r003, r105 `MoveFlag`: a static member, an array, a structure, a plain variable or one declared `extern` in place of `FLAG_NUM` 96.4% (the address is not made in two steps); `const int &` parameters of eight small functions 69 to 93.7%; the reference
     declared inside the loop 96.4%. The address was taken in front of the loop.
   - `ESP_CONTROL::isValid`: 11 more forms, at most 40%.
   - `ChkLine`: 12 more forms, at most 97.10%. `esp07::Trans`, `esp18::Trans`: only compared with the two rules off.

## The older rounds: what is excluded

- `MessScript::beginPage`: also with -1 and 0xFFFF in the two arms; `? :` gives 83%.
- `cEm00::R1_arenaStand`, `pl00::checkPlCamera`: the address is kept in a register for something that is removed only after the registers are given; only a store to itself was found to do that.
- `getTrackKey8`, `getTrackKey16`, `getTrackKeyFloat`: second loop inside the first, `for (;;)` with the exit first, `while (1)`: 10 to 85%.
- `cBgm::UpdateLevel`: without the empty loop only the `nop` in front of the last label is missing.
- `cEm00::Move` (`isCollision`): without it, or with `if (1)`, six instructions in front of the collision stand in another order (99.71%); `do { } while (0)` 99.42%.

## Second round, 31 December 2026: solved

- `cModel::addOtMeshScr`: the inline `addOtPacket()` with `&m_Gs[frame]` and `&m_Gs[frame].last` as arguments.
- **Taken back by the main session** (they only steer the compiler, under another name; the marks stand again): an unused `switch` with invented cases (`cEm00::func_00249960`, `pl00::checkPlCamera`), an invented empty macro `DEBUG_CODE()`
  (`ChkLine`, `UpdateLevel`, `execUpCut`), an `if` with an empty body (`DogRace::moveBet`). A form is natural only when a programmer would have written it for what the function does.
- Both arms equal, or a result thrown away, while the game still has the test or the load (`makeMeshVertexPacketSkin`, `beginPage`, the three depth filters): left over by the programmers, no FAKE.
- `classFADE::move`: the file is not optimised, so the `goto` into the other branch is proven.

## Second round: not solved

- `ESP_CONTROL::isValid`: `inline bool isOk(u32 m) { if (m != X) return false; return true; }` with `return isOk(m_Magic);` has all instructions, but m_Magic gets $v1, needs $a0 (77.8%). For $a0 the value has to be used in a second block
  (then the register allocator gives it the register of `this`), as by the second test. Not enough: a `switch`, a reference, a pointer, `bool` as result, an empty loop.
- `main`: every outer loop (13 forms, also the inside as an inline function) takes `lui Movie` and others out of it (83%); it was a `goto`, or something that is no loop for the compiler.
- `getTrackKeyFloat`: search functions, a flag for "found", `break` with a test behind it, nested `if`s: 11 to 51%.
- `cEm00::Move` (`isCollision`): an empty loop at each of 52 places changes nothing; the address of `hit` is taken in front of `ChkHit`, so the compiler saw a test in front of it.

## Third round, 31 December 2026

- **Solved: a `goto` to a piece behind several branches = an inline function with early `return`s.** `cTaskWork::move`: `resume()` with the `switch`, `default: return;`, the two common lines behind the `switch`, and `move()` asks `m_State` afterwards.
  `newObjData`: `pObj = setObjData(pObj, id, id2); return pObj;`, the inline returns `pObj` or NULL. `return setObjData(..)`, `return`s in the function itself (99.4%) or `pObj = NULL; return pObj;` inside are not the same.
- `getTrackKeyFloat`: the interpolation inside the second loop (35%), the second search as a function (28%), one search function used twice (19%), nested (11%). The game has the two early `return`s behind the last `return` in front of `between`,
  so `between` is the end of the function and both loops leave towards it.
- `checkNotMotion`: the four searches as an inline function with references or a struct for the place: the values stay on the stack (5%). Next: an inline that returns a number, the places in members or globals.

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
- `checkNotMotion`: only read. Six values leave the four searches; in the game they are in registers or were moved to the stack by the compiler. A function would need references or a struct, and both put them on the stack.
## Second half of the audit, 31 December 2026: stopped early, what is done and what is left

Every change was compiled by itself and the whole object (code, data, references, symbols) compared with the one before.

- **Done: the includes.** Of the 619 that clang calls unused 255 are out. 4 more can go in the files that were left out (`Quaternion_2`, `texture`, `cSnd`, r501). The others change something:
  mostly `<new>` (its table and text are in the object) and `<stl_algobase.h>`, some give a compile error (`moji.h` in 10 files). Do not try them again.
- **Done: `goto disp`** of `sde_acx`, `sde_adxt`, `sde_afs`, `sde_aix`: the drawing and the `return` written out at the place of the jump give the same object.
- **Done: `goto next`** of `cMcLoad`, `cMcSave`, `cMcBoot` (`fileCheck`, `fileLoad`): marked FAKE. The game jumps straight to the block of step 0 and does not set or read `m_SubStep` again (only `cMcBoot::fileCheck` stores a 1),
  so nothing that goes through the `switch` again can be it. Compiled: a loop around the `switch` with and without `m_SubStep = 0` 17 to 37%, a call of itself 82 to 91%, the block written out at each jump 27 to 79%, a loop in step 1 that step 2 enters (`cMcBoot`) 58%.
- **Done: the plainer forms.** `w`, `h` used directly in `drawRectLine` and `drawTexRot`; `limitInt()` of `range.h` for `clampTime` of `cOmb3`; `SdeVolMul` and `SdeAngToPan` of `sde_ssq` without the second variable.
- **Done: the four lists**, by `process/tools/audit/sweep.py` (kinds `bool`, `ret`, `case`, `copy`; without cEm00, r501, `Quaternion_2`, and `dbObj` only in part). Nearly all stand in the game, do not try them again:
  - `== true` and the like: 241 of 249 give other code without it. The 8 others (`m_IsOpen == false` of cOl22 and cOl29 ...) stand beside ones that must stay, so they stay too.
  - `if (x) return true; return false;`: 68 of 81 must stay; 8 are now `return x;`, the others are the last of several guards.
  - `switch` with equal neighbours: 511 of 579 must stay. Merged only where the whole run of equal cases can go (`cCollisionScrollBoard::draw`, `cEma6::setup`, `cMcPort`, `cMcSave::WriteOpenCheck`, the waits of pl00); where only some of a run can, all stay written out.
  - Copies of a variable: of 296 only 6 can go; 3 are gone (`cCollisionSolidManage`, `sde_system`), 3 stand like their neighbours.
  - Unused parameters: functions of a table, callbacks, virtual functions, or the caller sets the register (tested: `deleteCutLight`, `isTextOff`). None is ours.
- **Not begun:** 155 local copies, 294 `== true`, 292 `switch` with equal neighbours, 145 unused parameters.

## Sixth round, 1 January 2027: the marks that nobody had tried

- **Solved.** `cOm27` to `cOm2c` (the number of the pieces): a setter of the base class for the list and its number, `setPieceList(m_Piece, PIECE_NUM)`; it matches in all 53 files of the family, also in those without a mark.
  `cOmWeapon::R1_parent`: `pRoot->setRot(..)`. `CreateCannonBall`: a getter with a result by reference, `getMove(cannon)`. `getJumpUpPoint`: one function for all numbers of the file, `toFloat(value, unit)`, so that the unit is an argument.
  `cActionButton::move`, the loop: nested `if`s in place of `continue`, and `next = ..; tag = next; } while (next);` at the end of the body.
  What they have in common: **a constant or an address in a register of its own = an argument or a result of a small inline function.**
- r003, r105 `MoveFlag`: the game **reads `FLAG_NUM` from memory** through an address that was taken in front of the loop (no register was left for it, so it is made anew). An inline function with `const int &` for the delay, for the rest of the body from five
  different places, or for the whole loop: at most 96.9%; by value the compiler works the product out.
- `esp18::Trans`: 90 forms. In `TEX0_1` of the whole screen only `th` may be a variable (also one declared in that arm); in the other arm one of `psm`, `tcc`, `cld`. All sizes as variables: 98.6 to 99.0%.
- `acxEditVol` (and its three sisters, `goto vol`): written twice 93.8%, in four places, with a setter, both keys in one `if`, an inline function that says whether a key was down: 78 to 90%. The game's two arms jump to the common piece each by itself.
- `SdeCurveVolGet` (`goto end`): `return 0` everywhere 65.7%, a shared inline function for both curves 80%, `break`, `else`, the test turned round: 45 to 61%.
- `cVram::sendImage`: `lines++` in the test, `rest` as a variable, the product written again, a last line: 45 to 72%.
- `pl00::kickBomb`: the game copies `pObj` into `pBomb` behind the test of the kind, asks `pBomb` for its parent and place, and throws `pObj`. 50 forms (the tests, the range of the place, the throw, the whole body as inline functions; the cast through a reference;
  `pBomb` outside of the loop): 36 to 81%. Only a `pBomb` with two values comes near, `cOm60 *pBomb = 0; if (pObj->isId(OBJ_ID_OM64)) { pBomb = (cOm60 *)pObj; } if (!pBomb) continue;` with the throw through `pObj`: 97.4%, the test for 0 stays.
