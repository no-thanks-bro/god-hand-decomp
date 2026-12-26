# `vmini.xyzw` / `vmax.xyzw`: an inline member function, only collected, not decided

- 0x133948, the whole function: `lqc2 $vf4, 0($a1); lqc2 $vf5, 0($a2); vmini.xyzw $vf6, $vf4, $vf5; vmax.xyzw $vf7, $vf4, $vf5; sqc2 $vf6, 0($a1); jr; sqc2 $vf7, 0($a2)`, `this` not used.
- Registers `$vf4`, `$vf5` and the loads are those of the other vector helpers of `vu0.h`; the compiler has no such instructions for C++. Callers: `cCollisionScroll::setCheckArea`, `checkLineFace`.
- Second reader (a fresh agent, 26 December 2026), search for `vmini` / `vmax` in the assembly of main and all modules: this pair stands at 0x133948 and nowhere else. The only relatives are
  four `vminiw.xyzw` with four `vmaxx.xyzw` in `CustomIDWork`, another instruction (against one number, the limits of a clip). So rule 1 ("in several independent places") does not hold by repetition;
  what is left of it is that the compiler has no pattern for these instructions.
- C++ forms were not compiled for it: no form of `<` with `? :` or `if` can give them, because the compiler knows no vector minimum at all. So the claim "the compiler never makes them" was not refuted,
  the claim "a helper that the game uses in several places" was. It stays an `INCLUDE_INLINE` and counts as not done.
