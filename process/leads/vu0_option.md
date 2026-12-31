# The option `-mvu0-use-vf0-vf15`: set for all C++ files, main and modules, since 31 December 2026

An option of build 1.36 itself (no changed compiler): 15 registers more. The loop pass counts them, so T in the rule of `tools/loops.py` starts at **79 in place of 64** (without a call 158). Nothing else was
seen to change. Evidence: `docs/compiler.md`. The sound code (`sde_*`) was compiled without it: `SdeVoiceMain` and `SdeVoiceStatGet` match only without, no draft of it becomes better with it.

- Old drafts and notes that count loops with 64 are to be measured again (`retry_parked.py`; `loops.py`, `gcse.py` and `lreg.py` have the option by default now).
- 16 functions had been fitted to 64 and went back to `INCLUDE_ASM`; their texts are in `process/parked/`: `cCockRader::move`, `checkSphereSolid`, `cDvd::Start`, `cOl40::checkPartDamage`, `MoveRoomBgm`, `ClothHitLink`,
  `cCockRoulette::moveSelect`, `Gp_draw_fan`, `titleLevelSel`, `ChkCannonBallReflect`, `MoveFlag` of r003 and r105, `taskBattle` of r204.
  Their odd forms (getters that lengthen a loop, `const int &`, a jump) are the first thing to take back.

**Left to do:**
1. The 16 functions above. Tried with the option: `taskBattle` 31 mixtures of `Room()` / `pRoom`, `Sce()` / `g_Sce`, `state++` / the name of the state (88.2% at best); `cCockRader::move` with and without the getters (90.3%);
   `MoveFlag` with the plain constant (87.8%) or an inline `getDelay(const int &)` (93.2%).
   `ChkCannonBallReflect`: the game takes 1.0f and 2.0f out of the first loop in the first run already, so that loop has about 70 instructions there, ours 83.
2. `Draw_Line_sc` matches (`process/parked/cSubScr/`), but needs two functions of `cSubScr.cpp` moved to `Quaternion_2.cpp` first; the steps stand in the head of its text.
3. `retry_parked.py` over everything has not been run with the option. Nearest: `restartWorkAnim` 99.28%, `cSubScrShopMain::move` 99.18%, `drawDepthBlur` 99.16%, `cMcSave::fileLoad` 98.35%, `drawDepthBlur2` 97.08%; then `makeClut`, `loadClutAlpha`.
   The two `drawDepthBlur` texts do not compile as they stand: `#include "fpu.h"` for `ftoi()`.
**Solved, look for the same in the others:** `cVram::loadTim2`, `cVram::loadSet` had 9 equal lines that fill a register written out; as one inline function with the values as parameters both match (each parameter is an instruction
more in the loop). `Tim2LoadTexture`: the pointer goes on behind the last register too (`p += 2;`, one instruction more in the loop). How many are missing shows a try with copies: `int a = cbp + 4; int b = a; cbp = b;` is one more.
