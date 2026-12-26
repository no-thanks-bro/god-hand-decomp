# `abs.s` as a wall for the order of the others: two functions so far

**Answer: no assembly is needed.** A C++ inline with a loop that runs once keeps the order as `asm volatile` does (the notes of a loop are a border for the scheduler):
`fpuAbs` in `fpu.h`, marked FAKE. `esp22::drawOne` (577 instructions) matches with it. `checkEnter` and `hitCheckUnit` below: put `fpuAbs` in place of the helper. A macro of the
programmers with `do { } while (0)` would explain it.

**State before: a lead, not enough for a helper.** One place is no proof; it needs several independent ones and a second agent.

- `cEmad::checkEnter` (0x28e580, 145 instructions), the test of the height: `sub.s; abs.s; lui 0x4000; mtc1; nop; c.lt.s`. The constant 2.0f is loaded behind `abs.s`. The compiler loads it before the subtraction, in another register.
- Plain C++ gives 144 of 145 instructions: `fabsf` in the test, in a local, in an inline function, the constant on the left, nested tests. `x < 0.0f ? -x : x` gives a branch.
- An inline function with `asm volatile("abs.s %0, %1" ..)`, built like `fpuSqrt` in `fpu.h`, gives all 145. Tried in a scratch file only.
- The files in `asm/` hold 39 `abs.s` in 21 files; 8 of them are followed within two lines by the load of a constant. These were counted by a script, not read, and none was compiled.
- Against it: `cBgm.cpp` and `esp35.cpp` use `fabsf`. Next: compile some of the 8 places with `fabsf` first.
- Second place: `cSceAtManager::hitCheckUnit` (0x2c1ae0, 121 instructions), the angle between the player and the area: `sub.s; abs.s; lui/ori PI; mtc1; nop; c.lt.s`.
  `fabsf` gives 120 of 121 instructions in eight forms (in the test, in a local, in an inline function, PI on the left, the limit in a local); the same `asm volatile` helper gives all 121. Scratch file only; no second agent has looked at it.
