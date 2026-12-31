# The copy constructor of `cVec` should hold its instructions itself

**For the main session to decide** (`tools/check_rules.py` allows only the listed statements in `include/vec.h`; the check was not changed). The same step was accepted for `cVec::cVec()` on 27 December 2026 (`cVec_constructor.md`):
nothing new is added, the two instructions `lqc2; sqc2` move from `vu0CopyVector` (its only user) into the constructor, and `vu0CopyVector` goes.

    cVec(const cVec &o) { __asm__ __volatile__("lqc2 $vf4, 0(%1)\nsqc2 $vf4, %0" : "=m"(v) : "r"(o.v)); }

- Why: a helper inside the constructor adds two block notes between the address of the temporary and its use, so the address lives 5 instructions in place of 3 (`tools/loops.py`). With the option `-mvu0-use-vf0-vf15` the compiler
  then takes `sp + n` of `dir = a - b;` out of the loops of 320 to 350 instructions; the game makes it anew at the use (`addiu v0,sp,0x80; lqc2 $vf4,0(v0)`).
- Measured with a build of the whole game, 31 December 2026: 82 of 82 files identical, no function lost, and two more match with their plain text: `cCockRader::move` (90.3 to 100%, with `cVec(0.0f, 0.0f, 6.0f)` in place of
  the odd `getFront(6.0f)`) and `ClothHitLink` (99.1 to 100%). Both texts are ready in `process/parked/`.
- C++ around the helper cannot do it: a function taken inline always has two blocks, one for its parameters and one for its body; `cCockRader::move` with seven other spellings of the subtraction: 90.3% at best.
- To land: the line above, `vu0CopyVector` out of `include/vu0.h` and `README.md`, the copy constructor into the list of `check_rules.py`, the two texts into their files, `getFront` out of `cCockRader.cpp`.
