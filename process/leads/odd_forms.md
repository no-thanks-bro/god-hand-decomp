# The places marked FAKE: what was tried on 31 December 2026 (with -mvu0-use-vf0-vf15)

The marks that are not named here were not tried in this round (`DogRace`, `IK`, `dbObj`, the filters, the `goto vol` of the sde files).

- `cEma6::dispHands` (`one`, two places): the 1 has to be set in a block in front of the test, else `combine` makes `sltu` of `li 1; movz`. No difference: `no = 1` in front, `|=`, `++`, `? :`, a `switch`,
  an inline function for the test or for the whole piece, `int`, 1 minus the opposite.
- `cScenario::execUpCut`: `no` has to have a use behind the block of the call (`cse` then keeps the variable, else the result of the call). `no = f(no)` with an inline function that returns `no` also matches,
  no more natural. No difference: a new variable, the value as argument, `const int &`, the tests written out.
- `cModel::addOtMeshScr`: the pointer has to be set in two statements; `PACKET_TAG *last = (PACKET_TAG *)&pMesh->m_Gs[..]; last += 10;` matches too. One expression (any cast, `offsetof`) or an inline function: 74%.
- `MessScript::beginPage`: also with -1 and 0xFFFF in the two arms; `? :` gives 83%.
- `cEm00::func_00249960`, `pl00::checkPlCamera`: the address is kept in a register for something that is removed only after the registers are given; only a store to itself was found to do that.
- `cTaskWork::move`: the two lines written in two or three of the cases are not joined (85%, 54 instructions for 49): the scheduler orders the copy behind `StartThread` in another way.
- `cSndTransferList::Move`: the outer loop has no alignment `nop`, so it is no loop for the compiler; `for (;;)` around a `do` with the exit inside is the nearest (93%).
- `getTrackKey8`, `getTrackKey16`, `getTrackKeyFloat`: second loop inside the first, `for (;;)` with the exit first, `while (1)`: 10 to 85%.
- r205 `taskOpenDoor`: with the lines behind the loop in front of its `break` all instructions are right (89.5%); `g_Sce` and `Sys` have each other's register, and `li a1,1` stands one place too early.
  One more use of `g_Sce` turns the registers round.
- `cBgm::UpdateLevel`: without the empty loop only the `nop` in front of the last label is missing.
- `cEm00::Move` (`isCollision`): without it, or with `if (1)`, six instructions in front of the collision stand in another order (99.71%); `do { } while (0)` 99.42%.
- `stl_alloc.h` `_S_chunk_alloc`: the form of the library, `((_Obj *)_S_start_free)->_M_free_list_link = *list`, also with `_Obj *volatile *list`, does not load `_S_start_free` again (95.33%).
