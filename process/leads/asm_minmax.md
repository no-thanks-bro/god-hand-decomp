# `vmini.xyzw` / `vmax.xyzw`: an inline member function, only collected, not decided

- 0x133948, the whole function: `lqc2 $vf4, 0($a1); lqc2 $vf5, 0($a2); vmini.xyzw $vf6, $vf4, $vf5; vmax.xyzw $vf7, $vf4, $vf5; sqc2 $vf6, 0($a1); jr; sqc2 $vf7, 0($a2)`, `this` not used.
- Registers `$vf4`, `$vf5` and the loads are those of the other vector helpers of `vu0.h`; the compiler has no such instructions for C++. Callers: `cCollisionScroll::setCheckArea`, `checkLineFace`.
- Open: other places in the game with the same pair; a second agent has to look at it.
