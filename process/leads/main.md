# `main` (0x30ac40, 27 functions, 14,664 bytes)

The file is whole. `"MAIN"` (first literal behind "bad_alloc") is a mark for measuring the time as in `Move` (`markTime`, `main.h`); its place in `main` is a guess.
`clearVram`: `(addr >> 8) + i * 4` with `s64 addr = 0` in front of the first loop: the sum with a number of 64 bits is no step that the loop pass takes together with the shift for the `short` parameter.
`setDispEnv`: the plain order, one picture after the other (FFMD, colour, then dispfb, draw01, draw02 of 0 and the same of 1, then DX, DY of both). Found by a search over orders of whole groups, each group in the order of the structure.
`goto restart` in `main`: 48 forms with an outer loop (`while`, `for`, `do`, an inline function for the inner one) all give 83.33%: the constants then leave the outer loop too (`lui` in front of `func_0030E538()`), in the game they are loaded behind `gameInit()`.
`main`: a pointer `pSys` set behind `gameInit()`, used for the frame rate members, `m_Field` and `m_FrameNo`; plain `Sys` for the flags, `isType578()` and `m_Rand`.
`drawScaledPicture`: the parked text matched as it stood once the option `-mvu0-use-vf0-vf15` was there.

`makeDispPacket` matched with `PUT_REG(p, value, no)` = `*(p)++ = ..; *(p)++ = ..` and the macros of `libgraph.h`. What it needed: `int i` of its own for each loop; a constant centre in a local
(`int top = 0x870 - DISPLAY_H / 2;` in the loop) where a plain number was folded into `/ 2`; the order in which `h` and `w` are declared gives their places on the stack; `FLICKER_OFS` u32, `FIELD_OFS` u8.
A row of plain stores of constants comes out in another order than written: search the order by a script (scores of `try.py --variants`); here the groups "W, H, FULL_H, TEX_H, ..., ADDR last" gave it.
`draft.py --unit main` without `-f` fails for all functions, because of the declaration of `sceGsSyncVCallback` (a function that returns a function pointer); `-f NAME` works.

What was learned:
- `getSys()` (`Sys.h`), used for a member, makes the address of `Sys` anew (`lui; addiu` and an offset); `Sys.m_X` takes the address of the member itself (`LoadCoreTask`: 53% to a match).
- `bitOn(&Sys.m_Flag584, no)`, `bitCk(&Sys.m_Flag584, no)`, not `|=` and `&`: that gives `lui %hi(Sys+0x584)`. The bits go on in `m_Unknown588` (number 55).
- `VSyncCount`, `DispPacketReady` and `TimerCount` are `volatile`: a store to one never goes into a delay slot, and `VSyncCount >= 0` (always true, it has no sign) leaves a load that nobody uses in `main` and `VSyncHandler`.
- `setDispEnv`: `a.F = b.F = value` on bit fields of 32 bits gives a copy of the value for each (`andi; daddu; dsll32` twice), on fields of 64 bits one value for both; the fields of `sceGsDispfb` are 32 bits wide.
- `sceGsDBuffDc` has bit fields now (`disp[0].display.DX += ..`), as `setDispEnv` shows.
- .bss begins at 0x752C00. The five pictures of `initDispTex` (0x752780) are the entries 250 to 254 of `TexWork`, which has 256 (`tim2`, up to 0x752BA0). The times (`FrameTime` ... `MoveTime`) all stand in main: variables declared in a header come first in .bss, in the order of their declarations.
- `systemInit`: `cSys *sys = &Sys` for the first and the last use only, plain `Sys` between them. `checkSoftReset`: the mask in a local in front of an `if` that does not use it, so that its constant is loaded in the branch slot.
- `sceGsDisplay` has u32 fields, the other registers u64.
