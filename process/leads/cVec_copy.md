# The copy constructor of `cVec` should hold its instructions itself

**For the main session to decide** (`tools/check_rules.py` allows only the listed statements in `include/vec.h`; the check was not changed). The same step was accepted for `cVec::cVec()` on 27 December 2026 (`cVec_constructor.md`):
nothing new is added, the two instructions `lqc2; sqc2` move from `vu0CopyVector` (its only user) into the constructor, and `vu0CopyVector` goes.

    cVec(const cVec &o) { __asm__ __volatile__("lqc2 $vf4, 0(%1)\nsqc2 $vf4, %0" : "=m"(v) : "r"(o.v)); }

- Why: a helper inside the constructor adds two block notes between the address of the temporary and its use, so the address lives 5 instructions in place of 3 (`tools/loops.py`). With the option `-mvu0-use-vf0-vf15` the compiler
  then takes `sp + n` of `dir = a - b;` out of the loops of 320 to 350 instructions; the game makes it anew at the use (`addiu v0,sp,0x80; lqc2 $vf4,0(v0)`).
- Measured with a build of the whole game, 31 December 2026: 82 of 82 files identical, no function lost, and two more match with their plain text: `cCockRader::move` (90.3 to 100%, with `cVec(0.0f, 0.0f, 6.0f)` in place of
  the odd `getFront(6.0f)`) and `ClothHitLink` (99.1 to 100%). Both texts are ready in `process/parked/`.
- C++ around the helper: a function taken inline always has two blocks, one for its parameters and one for its body; `cCockRader::move` with seven other spellings of the subtraction: 90.3% at best. (The second review found one form that matches two of the three, and what speaks against it.)
- To land: the line above, `vu0CopyVector` out of `include/vu0.h` and `README.md`, the copy constructor into the list of `check_rules.py`, the two texts into their files, `getFront` out of `cCockRader.cpp`.

## Second review (31 December 2026): not refuted

Made to refute the proposal, by an agent that had no part in it. The complete change was tried, then taken out again; it waits as a patch for the main session.

- **Whole build with the change** (`tools/verify.sh`): 82 of 82 files identical, 6,230 functions in place of 6,227 (2,444,484 bytes, 96.285%); no function lost. New: `cCockRader::move` (401 instructions), `ClothHitLink` (578),
  `cEmManage::SearchTarget` (505), each with the text of `process/parked/`. `retry_parked.py` over all 87 texts: these three, no other.
- **Is it only a move?** Yes: the same two instructions, the same operands (`"=m"`, `"r"`), one user before and one after. In `check_rules.py` the statement joins the entry `cVec`; the number of assembly statements stays the same.
- **Natural C++ with the present helper**, about 30 forms of the headers on all three functions at the same time: the helper with a reference, `const`, `register`, a pointer as target, a result, a struct as parameters; `&o.x`, a cast, the operator `const f32 *`
  or a getter in the constructor; another member function in between; `operator-` as a friend, by `-=`, with its result by `cVec(r)` or by a reference. All of them: 90.3%, 99.1%, 99.0% or worse.
- **One form does match two of the three, so the sentence "C++ cannot do it" was too strong:** an extra pointer, `const f32 *s = o.v;` in the constructor or in the helper: `cCockRader::move` and `SearchTarget` match, `ClothHitLink` falls from 99.1 to 90.5%.
  It is wrong all the same: with it in the header the build of the whole game loses finished functions of seven other files (`pl00` `R1_catched18`, `cCollisionScroll` `checkSphereSolid`, `cObjBase` `KageDraw`, `cOmSub` `move1`, one each in `cOl1c`, `cOm57`, `esp19`).
- **Why only the proposal fits:** `ClothHitLink` has two such addresses in one loop of 358 instructions. The one in `normalize()` stays in the loop (life at most 4), the one in `operator*(cMatrix, cVec)`, one function deeper, leaves it (life at least 5).
  Helper: 5 and 7. Extra pointer: 3 and 3. Block in the constructor: 3 and 5. Three functions of three files with three different callers (`operator-`, `operator-`, `normalize()`) need it, and none of the finished ones is against it.
- To land: `scratch/cVec_copy.patch` of lane 3 (`git apply`; headers, `check_rules.py`, `README.md`, the three functions, their parked texts away). Name for `SearchTarget`: the target nearest to a direction, like `GetTargetNear` above it, with more kinds (`type` 0 to 4).

### Decided (31 December 2026): in
Two agents tried to refute it; it is only a move of two instructions that were allowed before, no finished function is lost and three match (`cCockRader::move`, `ClothHitLink`, `cEmManage::SearchTarget`). `vu0CopyVector` is gone.
  `cEmManage::searchNearTarget` (505), each with the text of `process/parked/`. `retry_parked.py` over all 87 texts: these three, no other.
- **Is it only a move?** Yes: the same two instructions, the same operands (`"=m"`, `"r"`), one user before and one after. In `check_rules.py` the statement joins the entry `cVec`; the number of assembly statements stays the same.
- **Natural C++ with the present helper**, about 30 forms of the headers on all three functions at the same time: the helper with a reference, `const`, `register`, a pointer as target, a result, a struct as parameters; `&o.x`, a cast, the operator `const f32 *`
  or a getter in the constructor; another member function in between; `operator-` as a friend, by `-=`, with its result by `cVec(r)` or by a reference. All of them: 90.3%, 99.1%, 99.0% or worse.
- **One form does match two of the three, so the sentence "C++ cannot do it" was too strong:** an extra pointer, `const f32 *s = o.v;` in the constructor or in the helper: `cCockRader::move` and `searchNearTarget` match, `ClothHitLink` falls from 99.1 to 90.5%.
  It is wrong all the same: with it in the header the build of the whole game loses finished functions of seven other files (`pl00` `R1_catched18`, `cCollisionScroll` `checkSphereSolid`, `cObjBase` `KageDraw`, `cOmSub` `move1`, one each in `cOl1c`, `cOm57`, `esp19`).
- **Why only the proposal fits:** `ClothHitLink` has two such addresses in one loop of 358 instructions. The one in `normalize()` stays in the loop (life at most 4), the one in `operator*(cMatrix, cVec)`, one function deeper, leaves it (life at least 5).
  Helper: 5 and 7. Extra pointer: 3 and 3. Block in the constructor: 3 and 5. Three functions of three files with three different callers (`operator-`, `operator-`, `normalize()`) need it, and none of the finished ones is against it.
- To land: `scratch/cVec_copy.patch` of lane 3 (`git apply`; headers, `check_rules.py`, `README.md`, the three functions, their parked texts away). Name for `searchNearTarget`: the target nearest to a direction, like `GetTargetNear` above it, with more kinds (`type` 0 to 4).

### Decided (31 December 2026): in
Two agents tried to refute it; it is only a move of two instructions that were allowed before, no finished function is lost and three match (`cCockRader::move`, `ClothHitLink`, `cEmManage::searchNearTarget`). `vu0CopyVector` is gone.
