# cGame (0x2a5998 to 0x2a7338) and what stands beside it

- `cFont` is whole and goes up to 0x2a5998 (the packets of the letters); `cGame` begins its literals with "bad_alloc" at 0x44ad10.
- `cGame::m_Step`: 0 `gameInit`, 1 `systemInit`, 2 `stageInit`, 3 `roomInit`, 4 `gameLoop`, 5 `roomExit` (`m_ExitStep` 0 to 5). The calls in these functions name the `systemInit` / `roomInit` / `roomExit` of nearly all other classes.
- `roomInit` and `roomExit` need `cSubScr` (`init`, `clearHistory`, `finish`) and `classCFILTER_TAG::initialize` from their owner (lane 8).
- 0x31cc48 (loads the file of the room) is called with the room as second argument and nothing in `$a0`: a method of an object without a value.
- Sys: 0x5B6 / 0x5BB the last room, 0x5B9 / 0x5BA like room and next room. 0x588 are the bits 32 to 63 of `m_Flag584`.
- All functions match. `roomInit` and `waitPad` needed the flag test in two inline functions, one in the other (`isFlag58c(no)` of `Sys.h`, which calls `bitCk`); left (`INCLUDE_DATA`) are the literals of removed functions.
- `cOmSetParam() { clear(); }` with `clear()` written behind it in the class: the call stays, `clear` stands once in the text (`cCollisionUserData::Entry` is the same).
- The four corners of the dark picture are written out in `waitDisc` and `waitPad`: `a = b = 0.0f` in an inline function gives `sw $zero`, written in place `mtc1 $zero`.
- `Move` and the times: `file_30eee8.h`; `Trans`: `cSubScr.h`.
- Unused literals in front of the first function: "%d", "*", "%c"; "PATHCHECK" behind `roomExit` (removed functions).


# Next files of the part, not begun
- `cHeatSys` begins at 0x2a98a8 (0x2a9498 is `cHeap`). `cDoor` 0x1ffe00: 0x1ffe00 `systemInit` and 0x1ffe08 `roomInit` do nothing. `JukeBox` 0x1f5a58: from 0x1f6cf8 on it is `CasinoWork`; `CasinoWork` has at 0x18 an entry of 0x28 bytes (its number first) for the battle that was chosen.
- `JukeBox` is written (`DispBgm` parked). `cOtTag` (`process/leads/cOtTag.md`): not begun; its `.bss` begins at `g_ActBtn` 0x568288 or 0x568280, which `config/sections.csv` still counts to `tty`.
- `ColiseumEmSelect` 0x1f3580: see `process/leads/ColiseumEmSelect.md`.
