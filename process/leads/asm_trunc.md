# A number without its fraction: `cvt.w.s $f0, x; cvt.s.w y, $f0`

**Reviewed: `asm_conv_review.md`** has the forms that match, more places and what was wrong here.

Decision open. The pair stands in the game with nothing between the two instructions, the whole number always in $f0:
| place | what follows |
| --- | --- |
| 0x1574AC and 0x1574B8, `RoundFloat` (motion_math) | the same number is cut twice, no common result |
| 0x14927C and 0x149294, `MESH::scrollTexture` (mesh) | the member that was just stored is loaded again behind each pair |
| 0x159B10, func_00159AD0 (Quaternion) | `mfc1 $s1, $f0; c.eq.s; bc1tl; nop; addiu`: rounds up |
| 0x3035F4, func_003035D0 (espEmitter) | compared with a number of 16 bits |

Tried in C++ with the compiler of the game: `(f32)(int)x` in ten forms (local int, inline function, twice, on members, compared with x): always `cvt.w.s; mfc1; mtc1; nop; nop; cvt.s.w`.
Tested in a draft only: an inline function with the two instructions and $f0 as clobber gives `RoundFloat` 90.48%, 21 of 21 instructions, two registers differ
(parked: `process/parked/motion_math/RoundFloat__Fff.cpp`); with free registers 43 to 52%.
Against it: the operands are not proven, no function matches with it yet; the other places of `cvt.w.s` in the game have the moves of the compiler.
