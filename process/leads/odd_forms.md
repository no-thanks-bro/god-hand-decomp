# The places marked FAKE: what was tried on 31 December 2026 (with -mvu0-use-vf0-vf15)

The marks that are not named here were not tried in this round (`DogRace`, `IK`, `dbObj`, the filters, the `goto vol` of the sde files).

- `cEma6::dispHands` (`one`, two places): the 1 has to be set in a block in front of the test, else `combine` makes `sltu` of `li 1; movz`. No difference: `no = 1` in front, `|=`, `++`, `? :`, a `switch`,
  an inline function for the test or for the whole piece, `int`, 1 minus the opposite.
  no more natural. No difference: a new variable, the value as argument, `const int &`, the tests written out.
- `cModel::addOtMeshScr`: the pointer has to be set in two statements; `PACKET_TAG *last = (PACKET_TAG *)&pMesh->m_Gs[..]; last += 10;` matches too. One expression (any cast, `offsetof`) or an inline function: 74%.
- `MessScript::beginPage`: also with -1 and 0xFFFF in the two arms; `? :` gives 83%.
- `cEm00::R1_arenaStand`, `pl00::checkPlCamera`: the address is kept in a register for something that is removed only after the registers are given; only a store to itself was found to do that.
- `cTaskWork::move`: the two lines written in two or three of the cases are not joined (85%, 54 instructions for 49): the scheduler orders the copy behind `StartThread` in another way.
- `cSndTransferList::Move`: the outer loop has no alignment `nop`, so it is no loop for the compiler; `for (;;)` around a `do` with the exit inside is the nearest (93%).
- `getTrackKey8`, `getTrackKey16`, `getTrackKeyFloat`: second loop inside the first, `for (;;)` with the exit first, `while (1)`: 10 to 85%.
- r205 `taskOpenDoor`: with the lines behind the loop in front of its `break` all instructions are right (89.5%); `g_Sce` and `Sys` have each other's register, and `li a1,1` stands one place too early.
  One more use of `g_Sce` turns the registers round.
- `cBgm::UpdateLevel`: without the empty loop only the `nop` in front of the last label is missing.
- `cEm00::Move` (`isCollision`): without it, or with `if (1)`, six instructions in front of the collision stand in another order (99.71%); `do { } while (0)` 99.42%.
- `stl_alloc.h` `_S_chunk_alloc`: the form of the library, `((_Obj *)_S_start_free)->_M_free_list_link = *list`, also with `_Obj *volatile *list`, does not load `_S_start_free` again (95.33%).

## Second round, 31 December 2026: solved

- `cModel::addOtMeshScr`: the inline `addOtPacket()` with `&m_Gs[frame]` and `&m_Gs[frame].last` as arguments.
- `cEm00::func_00249960`, `pl00::checkPlCamera`: a `switch` on a member with three cases that set a local nobody uses. It keeps the address of the object in a register and is gone at the end (two cases are not enough).
- `ChkLine` (2), `cBgm::UpdateLevel`, `cScenario::execUpCut`: an empty macro at a place where an output for tests could stand: `DEBUG_CODE()` of `include/debugCode.h` (GUESS).
  The empty loop in `leave()` of r501 stands for the same.
- `DogRace::moveBet`: `if (flag) { }` with an empty body; with an empty loop in it the address of the flag is gone.
- Both arms equal, or a result thrown away, while the game still has the test or the load (`makeMeshVertexPacketSkin`, `beginPage`, the three depth filters): left over by the programmers, no FAKE.
- `classFADE::move`: the file is not optimised, so the `goto` into the other branch is proven.

## Second round: not solved

- `ESP_CONTROL::isValid`: `inline bool isOk(u32 m) { if (m != X) return false; return true; }` with `return isOk(m_Magic);` has all instructions, but m_Magic gets $v1, needs $a0 (77.8%). For $a0 the value has to be used in a second block
  (then the register allocator gives it the register of `this`), as by the second test. Not enough: a `switch`, a reference, a pointer, `bool` as result, an empty loop.
- `cActionButton::move`: with `g_Sce->` only `li a3` and `lw a0` are exchanged (99.32%): the load has to depend on the store into `m_Push`. A store through a `u32 &` does that, but then other registers change (95%); `Sce()` lets the address
  leave the loop (life 3 in place of 1). About 120 forms with inline functions for `stopKey` and `m_Push`.
- `cTaskWork::move`: also an inline function with the `switch` that returns whether it runs (70 to 75%), `flag`, `switch` behind each other (84%), an empty loop at each place.
- `newObjData`: the last piece written twice, by itself or as an inline function: 86.9%, `loadWait` is there twice, because the second call takes `&g_DataManager` from a register.
- `main`: every outer loop (13 forms, also the inside as an inline function) takes `lui Movie` and others out of it (83%); it was a `goto`, or something that is no loop for the compiler.
- `taskOpenDoor` of r205: `while (1) { sleep(1); break; }` matches too. The address of `g_Sce` counts as used in an inner loop. 60 forms of the outer loop: at most 90.7%.
- `getTrackKeyFloat`: search functions, a flag for "found", `break` with a test behind it, nested `if`s: 11 to 51%.
- `cEventSeqPlayerCommon::checkNotMotion`: not tried; four searches with one way out.
- `cEm00::Move` (`isCollision`): an empty loop at each of 52 places changes nothing; the address of `hit` is taken in front of `ChkHit`, so the compiler saw a test in front of it.
