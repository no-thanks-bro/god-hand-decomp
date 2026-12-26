# God Hand (PS2) decompilation

A matching decompilation of *God Hand* (PlayStation 2, USA, `SLUS-215.03`): the main executable and the 81
loadable code modules for rooms, events and the memory card. The goal is C and C++ source that compiles to a
byte-identical copy of the original code. Work in progress.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/progress-dark.svg">
  <img src="docs/progress-light.svg" alt="Progress bar" width="100%">
</picture>

<!-- progress:begin -->
**31.70%** of the game's code is matching C: 3,123 of 6,348 functions, 805,156 of 2,540,208 bytes.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game:
[docs/building.md](docs/building.md). Until a function is written in C++, the build takes it from your copy, so
that all 82 files already come out byte for byte.

## Assembly in the source

The game's programmers wrote a few small operations by hand. They are the only assembly in the C++ source, each a small
inline function; everything around them is C++.

- [include/vu0.h](include/vu0.h), operations of the vector class: the compiler has no instructions for arithmetic on the
  PlayStation 2's vector unit. `vu0InitVector`, `vu0CopyVector`, `vu0AddVectorXYZ`, `vu0SubVectorXYZ`,
  `vu0ScaleVectorXYZ`, `vu0AddScalarXYZ`, `vu0SubScalarXYZ`, `vu0MulVectorXYZ`, `vu0UnitMatrix`,
  `vu0CopyMatrix`; and in [include/vec.h](include/vec.h) the body of `cVec::operator-`.
- [include/fpu.h](include/fpu.h), `fpuSqrt`: the square root as one instruction. The compiler always adds a test for a
  negative number to its own; 101 of the game's 166 square roots have none, some in the same function as one with the test.
  `ftoi` and `fpuTruncate`: a number without its fraction, as `int` and as `f32`. The game converts it in one register (40 and 18
  places); the compiler cannot keep a whole number in a register of the FPU and always takes a second one.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
