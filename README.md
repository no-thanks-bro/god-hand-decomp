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
**100.00%** of the game's code is matching C: 6,329 of 6,329 functions, 2,538,808 of 2,538,808 bytes.

Not part of this number: 18 functions (1,380 bytes) that are written in assembly in the original game too, for the vector unit of the PS2, not in C++. 18 of them (1,380 bytes) are done.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game:
[docs/building.md](docs/building.md). Until a function is written in C++, the build takes it from your copy, so
that all 82 files already come out byte for byte. [docs/layout.md](docs/layout.md) says what is where,
[docs/tools.md](docs/tools.md) what the tools do, [docs/compiler.md](docs/compiler.md) how the game was compiled.

## The compiler

All C++ files are compiled with a changed compiler: SN Systems' GCC 2.95.3, build 1.36, with two bytes changed in a copy that
[tools/compiler_copy.py](tools/compiler_copy.py) makes. With the change the compiler never uses one of its instruction patterns, a load of
bytes that need not be aligned, and passes certain small structures in two halves, as the game does. Only seven functions of one
file need it, the parts of the library's `sort()` in [src/cGameObj.cpp](src/cGameObj.cpp); every other function of the game matches with the
unchanged build 1.36 too. No original build that behaves like this is known, so the change is a reconstruction and not proven.
[docs/compiler.md](docs/compiler.md#two-changed-bytes) has the details.

## Assembly in the source

The game's programmers wrote a few small operations by hand. Each is a small inline function or macro (one is in doubt: `fpuRemainder`);
everything around them is C++. The only other assembly in the source is in the functions at the end of this section.

- [include/vu0.h](include/vu0.h), operations of the vector class: the compiler has no instructions for arithmetic on the
  PlayStation 2's vector unit. `vu0SubVectorXYZ`,
  `vu0ScaleVectorXYZ`, `vu0AddScalarXYZ`, `vu0SubScalarXYZ`, `vu0MulVectorXYZ`, `vu0UnitMatrix`,
  `vu0CopyMatrix`, `vu0MulMatrix`, `vu0Inverse`, `vu0ClampMatrix`, `vu0Atan`; and in [include/vec.h](include/vec.h) the bodies of the two constructors
  `cVec::cVec()` and `cVec::cVec(const cVec &)`, of `cVec::operator+=` and of `cVec::operator-`.
- [include/fpu.h](include/fpu.h), `fpuSqrt`: the square root as one instruction. The compiler always adds a test for a
  negative number to its own; 101 of the game's 166 square roots have none, some in the same function as one with the test.
  `ftoi` and `fpuTruncate`: a number without its fraction, as `int` and as `f32`. The game converts it in one register (40 and 18
  places); the compiler cannot keep a whole number in a register of the FPU and always takes a second one.
  `fpuFraction`: what `fpuTruncate` takes away, in 11 places of three files.
  `itof`: the way back, a whole number as `f32`. Its two instructions are also the compiler's own, but in six functions of three files
  nothing moves past them and the memory is read again behind them, which no C++ form gives; `ftoi` does the same.
  `fpuAbs`: the size of a number without its sign. The compiler makes the same instruction from `fabsf`, but moves it among its
  neighbours; in five functions of five files, and in pieces of others, nothing in the game moves past it.
  `fpuCeil`: a number rounded up, in `getMotionCurve` only. It ends with a jump of the kind "likely" whose slot is empty; the compiler
  takes this jump only when it has an instruction for the slot, and the other 13,291 of the game have one.
  `fpuRemainder`: what is left of a number when another is taken off as often as possible, in two functions of room r501. **This one is
  not certain.** Two of its five instructions never come from the compiler, so a part was written by hand; that the other three
  (`div.s`, `sub.s`, `mul.s`) were too is not proven. No form with them in C++ gives the game's code for `cR501::Move`.
- [src/mt19937.cpp](src/mt19937.cpp), `randToFloat`: a whole number as `f32` through two registers without a pause between them, in
  `genrand_real` only. The compiler always takes one register or adds a `nop`.
- [include/eekernel.h](include/eekernel.h), `ExitHandler`: the macro of the console's development kit for the end of an interrupt
  handler, `sync` and `ei`. The compiler has neither; both handlers of the game end with it.

18 functions were written by hand as a whole, with instructions that the compiler does not have. Each stands in the source as one
block of assembly. They are counted apart: they are in neither side of the number above.

- [src/cArea.cpp](src/cArea.cpp): `Adjust_theta`, `Adjust_theta_vec`, `capVu0Length`, `capVu0LengthSq`, `capVu0LengthAB`,
  `capVu0MagnitudeXZ`, `capVu0MagnitudeSqXZ`, `capVu0AddVectorXYZ`, `capVu0ApplyMatrixXYZ`, `capVu0Sin`, `capVu0Cos`, `capVu0SinCos`.
- [src/classCFILTER_TAG.cpp](src/classCFILTER_TAG.cpp): `ApplyMatrixClip`, `ApplyMatrixClipNext`.
- [src/cCollisionScroll.cpp](src/cCollisionScroll.cpp): `sortMinMax`; [src/motion_math.cpp](src/motion_math.cpp): `unpackF16`, `unpackF16x4`;
  [src/cMoviePlayer.cpp](src/cMoviePlayer.cpp): `WaitDma`.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
