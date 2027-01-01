# Assembly in the source

A few small operations of the game were written in assembly by its programmers. The source does it the same way there and
nowhere else; `tools/check_rules.py` holds the complete list and refuses any other. One of them is in doubt:
[fpuRemainder](#the-one-in-doubt).

## Small helpers

Each is a small inline function or macro. Everything around them is C++, and the functions that use them count as C++.

### The vector class

The compiler has no instructions for arithmetic on the PlayStation 2's vector unit.

- [include/vu0.h](../include/vu0.h): `vu0SubVectorXYZ`, `vu0ScaleVectorXYZ`, `vu0AddScalarXYZ`, `vu0SubScalarXYZ`, `vu0MulVectorXYZ`,
  `vu0UnitMatrix`, `vu0CopyMatrix`, `vu0MulMatrix`, `vu0Inverse`, `vu0ClampMatrix`, `vu0Atan`.
- [include/vec.h](../include/vec.h): the bodies of the two constructors `cVec::cVec()` and `cVec::cVec(const cVec &)`, of `cVec::operator+=`
  and of `cVec::operator-`.

### Numbers

In [include/fpu.h](../include/fpu.h):

| helper | what it does | why it is not C++ |
| --- | --- | --- |
| `fpuSqrt` | the square root as one instruction | The compiler always adds a test for a negative number to its own; 101 of the game's 166 square roots have none, some in the same function as one with the test |
| `ftoi`, `fpuTruncate` | a number without its fraction, as `int` and as `f32` | The game converts it in one register (40 and 18 places); the compiler cannot keep a whole number in a register of the FPU and always takes a second one |
| `fpuFraction` | what `fpuTruncate` takes away, in 11 places of three files | as above |
| `itof` | the way back, a whole number as `f32` | Its two instructions are also the compiler's own, but in six functions of three files nothing moves past them and the memory is read again behind them, which no C++ form gives; `ftoi` does the same |
| `fpuAbs` | the size of a number without its sign | The compiler makes the same instruction from `fabsf`, but moves it among its neighbours; in five functions of five files, and in pieces of others, nothing in the game moves past it |
| `fpuCeil` | a number rounded up, in `getMotionCurve` only | It ends with a jump of the kind "likely" whose slot is empty; the compiler takes this jump only when it has an instruction for the slot, and the other 13,291 of the game have one |
| `fpuRemainder` | what is left of a number when another is taken off as often as possible | see [below](#the-one-in-doubt) |

In [src/mt19937.cpp](../src/mt19937.cpp), `randToFloat`: a whole number as `f32` through two registers without a pause between them, in
`genrand_real` only. The compiler always takes one register or adds a `nop`.

### Interrupts

[include/eekernel.h](../include/eekernel.h), `ExitHandler`: the macro of the console's development kit for the end of an interrupt handler,
`sync` and `ei`. The compiler has neither; both handlers of the game end with it.

## The one in doubt

`fpuRemainder` stands in two functions of room r501, `cR501::Move` and `cR501::MoveScroll`. **It is not certain.** Two of its five
instructions never come from the compiler, so a part was written by hand; that the other three (`div.s`, `sub.s`, `mul.s`) were too is not
proven. No form with them in C++ gives the game's code for `cR501::Move`.

## Whole functions

18 functions (1,380 bytes) were written by hand as a whole, with instructions that the compiler does not have. Each stands in the source as one
block of assembly. They match too, but are counted apart: they are not among the 6,329 functions.

- [src/cArea.cpp](../src/cArea.cpp): `Adjust_theta`, `Adjust_theta_vec`, `capVu0Length`, `capVu0LengthSq`, `capVu0LengthAB`,
  `capVu0MagnitudeXZ`, `capVu0MagnitudeSqXZ`, `capVu0AddVectorXYZ`, `capVu0ApplyMatrixXYZ`, `capVu0Sin`, `capVu0Cos`, `capVu0SinCos`.
- [src/classCFILTER_TAG.cpp](../src/classCFILTER_TAG.cpp): `ApplyMatrixClip`, `ApplyMatrixClipNext`.
- [src/cCollisionScroll.cpp](../src/cCollisionScroll.cpp): `sortMinMax`.
- [src/motion_math.cpp](../src/motion_math.cpp): `unpackF16`, `unpackF16x4`.
- [src/cMoviePlayer.cpp](../src/cMoviePlayer.cpp): `WaitDma`.
