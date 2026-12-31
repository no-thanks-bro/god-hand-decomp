# `operator+=` of `cVec` should hold its instructions itself

**Decided by the main session on 31 December 2026, after the second review: `operator+=` with a vector holds its instructions itself; it is in, with `CannonGame::game`.** The other operators keep their helpers: the game shows nothing for or against moving them.

**For the main session to decide**, together with `cVec_copy.md`: the same cause, the same step, and `tools/check_rules.py` refuses it today ("asm in operator+=").
Nothing new is added: the statement of `vu0AddVectorXYZ` moves into the operator, as `operator-` has it already, and `vu0AddVectorXYZ` goes (its only other users are the two odd places below).

    cVec &operator+=(const cVec &o) {
        __asm__ __volatile__(
            "lqc2 $vf4, %0\n"
            "lqc2 $vf5, 0(%1)\n"
            "vadd.xyz $vf4, $vf4, $vf5\n"
            "sqc2 $vf4, %0"
            : "+m"(v)
            : "r"(o.v));
        return *this;
    }

- Two finished functions call the helper by its name today because `+=` does not match: `ClothMove` (`p->m_Pos += dir;`, marked FAKE: 98.44%) and `cModel::selectLight` (`pos += trans;`: 95.54%). With the body in the operator both match with `+=`.
- Why: a helper inside the operator adds two block notes, so the address of the operand lives 5 instructions in place of 3, and `loop.c` takes it out of the loop (`tools/loops.py`: T 76 * 5 = 380 against 300 instructions; 76 * 3 = 228 stays).
- Measured 31 December 2026: all 482 sources that include `vec.h` compared, every finished function still matches. The same with `-=` and `*=` (vector, number) changed in the same way too: also 482 of 482, so these say nothing for or against. No parked text becomes better.
- C++ forms around the helper: `&o.x`, a cast, `o` as `const f32 *`, `*this` in a reference: none. An extra pointer in the operator (`const f32 *src = o.v;`) matches both functions, but the finished `LinePlane` (92.2%), `LineGetNearestPos` (obb.cpp),
  `func_001191A0`, `R1_catched07`, `13`, `14` of `pl00` then fail. Only the body in the operator fits all of them.
- To land: the text above, `vu0AddVectorXYZ` out of `include/vu0.h` and `README.md`, `operator+=` into the list of `check_rules.py` beside `operator-`, `p->m_Pos += dir;` in `clothMove.cpp`, `pos += trans;` in `cModel.cpp`.

## A third function needs it: `CannonGame::game` of r501 (31 December 2026, found without knowing this page)

The complete change: `vec.h`, `vu0.h`, `check_rules.py`, `README.md`, `cModel.cpp`, `clothMove.cpp` (its FAKE goes), `r501.cpp` with `game`, `cCamManager::getSubScrCamera()`.

- **Whole build with the patch**: 82 of 82 files identical, no function lost, one more: `CannonGame::game` (4,724 bytes, 1,181 instructions). With the helper it stays at 99.92%: one `sw` of an address stands four instructions too early.
- Why, from the numbers of `loop.c`: `a + b` is `cVec(*this) += o`, and the address of the temporary (`m_pShip->m_Ship.WorldPosition()`) lives until the result is copied: 17 with the helper, 67 * 17 = 1139 against 999 instructions, so it leaves
  the loop in the first run. In the game it leaves in the second run (its `sw` stands behind the constant pi / 180, which the first run takes out): the life is 12 to 14. With the body in the operator it is 13.
- C++ around the helper, on the whole room: `operator+` that calls the helper itself, or with a local vector and `+=`: `game` 88.4%, and `UFO::move` and `UFO::WorldPosition`, which match now, are lost (99.5 and 89.4%).
- So three functions of three files ask for it, for two different reasons (the operand's address in `ClothMove` and `selectLight`, the temporary of `operator+` here). Two agents came to the same text apart from each other; one whose task is to refute it has not looked yet.
## Second review (31 December 2026): not refuted

Made to refute the proposal, by an agent that had no part in it, and to answer the same question for the other operators. The change was built and taken out again; it waits as a patch for the main session.
"All" below: every function of the 493 pairs of source and program that include `vec.h` or `vu0.h`, 8,593 comparisons, with `p->m_Pos += dir;` and `pos += trans;` as plain text in the two callers.

| moved into the operator | lost | better | verdict |
| --- | --- | --- | --- |
| nothing (the helpers, plain `+=` in both callers) | 0 | `ClothMove` 98.44%, `selectLight` 95.54% | |
| **`+=` vector** | 0 | both MATCH: 8,593 of 8,593 | **proven, not refuted** |
| `-=` vector; `*=` vector; `*=` number; `+=` number; `-=` number, each alone | 0 | nothing | no evidence for or against |
| these six together | 0 | the same two | as `+=` alone |
| `cMatrix(const Row *)`, `cMatrix(const cMatrix &)`, `=`, `setUnit()`, each alone and together | 0 | nothing | no evidence; leave them |
| all ten together | 0 | the same two | as `+=` alone |

- `retry_parked.py -v`, old headers against all ten: the 31 parked versions have the same scores to the last digit. No other FAKE place has to do with these operators.
- **Forms of the callers with the present helper:** 19 of `ClothMove` (the place or `dir` or both as reference or pointer, `a = a + b`, `pen[*parts].m_Pos`, chained with `m_PosOld`, a `static inline` around it, a copy ..): 98.44% or less.
  16 of `selectLight` (`trans` as `const cVec &`, as a temporary, by `=`, with `if`; `pos` by reference or pointer; chained; `LightCameraMtx * pos + trans` ..): 95.54% or less, but `trans += pos; pos = trans;` 95.96%.
- **Forms of the headers that keep a helper:** two pointers, two references, `const`, `register`, `void *`, with a result; a member function with `const cVec &`, with `const f32 *`, with `*this` as result, a static one: all exactly the same as today.
  `o` through its conversion to `const f32 *`: 46 finished functions of `pl00`, `obb`, `clothMove` lost. A free function instead of a member does not compile with `cVec(*this) += o`.
- **One group of forms does match both functions:** a pointer in the operator (`const f32 *src = o.v;` or `const cVec *src = &o;`). Over the whole game it loses 13 finished ones in nine files: `hitCheckQuad` 97.2, `cEmBase::Trans_Extra` 99.5, `startGroup270` 99.6, `KageDraw` 91.7, `cOmSub::move1` 93.0, `esp33::update` 98.0,
  `turnToCamera` 99.5, `LineGetNearestPos` 99.6, `LinePlane` 92.2, `R1_catched07` 99.4, `13` and `14` 97.7, `36` 99.7. In the helper `ClothMove` stays at 99.7 besides, and the last six are lost too (measured on four files, as the rest of this group).
  New, to save it: `operator+` that no longer uses `+=` (a named copy with the helper, with `+=` or with the instructions in it). Seven or eight are lost and `ClothMove` falls to 99.1. So the finished functions speak for `operator+` as it is, by `cVec(*this) += o`, and against the pointer.
- **Why:** `loop.c` takes the address of the operand out when T * life >= instructions of the loop. `ClothMove`: 300 instructions, `selectLight`: 272, T about 70 to 76. Life 5 (helper): out. Life 3 (in the operator): it stays, as in the game.
- **Is it only a move?** Yes: the same instructions, operands and clobbers; one statement goes and one comes. In `check_rules.py` each of the three names gets its exact statements, as `operator-` has.

**Recommendation:** `+=` with a vector must go in. The other five of `cVec` have no evidence of their own, but each helper has one user, nothing is lost, and then every operation of `cVec` is written in one way (constructors, `-`, `+=` are that way already): in, as a matter of one style, not as something the game proves.
`cMatrix`: no. `vu0CopyMatrix` has three users, so moving it would make three statements of one; `vu0UnitMatrix` stays beside it.

- Whole build with the six: `tools/verify.sh`: PASS, 82 of 82 files identical, 6,295 of 6,329 functions as before (both callers matched already, by the odd call); FAKE places of `src/` and `include/` one fewer. `tools/selftest.py`: 1 of 290 checks failed, because the test of `check_rules.py`
  looks for a helper as ` name(` and the header has `&operator+=(`. One line of `selftest.py` in the patch lets `&` or `*` stand in front; its group then passes (651 checks), all other groups passed before. No check is weaker.
- Patches in the lane of this review (`git apply`), each with headers, `check_rules.py`, `selftest.py` (that line), `README.md`, `clothMove.cpp` (its last FAKE goes) and `cModel.cpp`: `scratch/cVec_ops.patch` (the six), `scratch/cVec_add_only.patch` (only `+=` with a vector; its two header lines and callers are the ones measured above, not built as a whole).

`isHit` of `checkLineSolid` (not a matter of the operators: the plain text has 97.79% with the old and with the new headers): 34 more forms, measured with the new headers, see `cCollisionScroll.md`.
