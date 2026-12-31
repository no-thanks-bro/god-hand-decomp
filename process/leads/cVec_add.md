# `operator+=` of `cVec` should hold its instructions itself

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
