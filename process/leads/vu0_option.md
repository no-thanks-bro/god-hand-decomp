# The option `-mvu0-use-vf0-vf15`: set for all C++ files, main and modules, since 31 December 2026

An option of build 1.36 itself (no changed compiler): 15 registers more. The loop pass counts them, so T in the rule of `tools/loops.py` starts at **79 in place of 64** (without a call 158). Nothing else was
seen to change. Evidence: `docs/compiler.md`. The sound code (`sde_*`) was compiled without it: `SdeVoiceMain` and `SdeVoiceStatGet` match only without, no draft of it becomes better with it.

- Old drafts and notes that count loops with 64 are to be measured again (`retry_parked.py`; `loops.py`, `gcse.py` and `lreg.py` have the option by default now).
- 16 functions had been fitted to 64 and went back to `INCLUDE_ASM`; their texts are in `process/parked/`: `cCockRader::move`, `checkSphereSolid`, `cDvd::Start`, `cOl40::checkPartDamage`, `MoveRoomBgm`, `ClothHitLink`,
  `cCockRoulette::moveSelect`, `Gp_draw_fan`, `titleLevelSel`, `ChkCannonBallReflect`, `MoveFlag` of r003 and r105, `taskBattle` of r204.
  Their odd forms (getters that lengthen a loop, `const int &`, a jump) are the first thing to take back.

**How the rest was solved (31 December 2026).** Print the loops, look which constant the game leaves inside or takes out, and calculate: with `T * savings * life` the number of instructions that is missing in the pass is known.
Then a getter of the class or a `bool` function that a person would write brings exactly these; a second `bool` function around the first one adds 2 per use, the first one 3 to 11, a `u8` or `int` result none.
- `cDvd::Start`: no getter at all. `cCockRoulette::moveSelect`: five of the odd inline functions away. `MoveFlag` of r003, r105: 5 more in the loop. `taskBattle` of r204: 4 more (`ckFlag5ec`, as in r103). `checkSphereSolid`: 24 more,
  by `isActive()`, `isInCheckArea()`, `isInMask()`, `isInNoMask()`. `cOl40::checkPartDamage`: `bitTest(p->m_TakeFlag, 0)` in a `bool` function.
- `cCockRader::move`, `ClothHitLink`: match as soon as the copy constructor of `cVec` holds its instructions itself (`cVec_copy.md`, waits for the main session).

**Left to do:**
1. `titleLevelSel` 98.3%, ten registers (head of its text).
   `MoveRoomBgm` 88.8% with `bgm->FadeOut(40.0f);` in front of `m_ChangeWait = 30;`: in the first loop (80 instructions) the game keeps 2 and 0x180000 in saved registers and makes 50 and 30 anew, ours the other way round (one call of `FadeOut` more is joined in ours too);
   without effect: `checkFlag` plain, the place of `time = 30.0f`, the first tests as one `if` or two. Not begun: `loadSet`, `loadTim2` (alike, in one file: probably one cause).
1. The 16 functions above. Tried with the option: `taskBattle` 31 mixtures of `Room()` / `pRoom`, `Sce()` / `g_Sce`, `state++` / the name of the state (88.2% at best); `cCockRader::move` with and without the getters (90.3%);
   `MoveFlag` with the plain constant (87.8%) or an inline `getDelay(const int &)` (93.2%).
   `ChkCannonBallReflect`: the game takes 1.0f and 2.0f out of the first loop in the first run already, so that loop has about 70 instructions there, ours 83.
2. `Draw_Line_sc` matches (`process/parked/cSubScr/`), but needs two functions of `cSubScr.cpp` moved to `Quaternion_2.cpp` first; the steps stand in the head of its text.
3. `retry_parked.py` over everything: `retry.md`. Nearest: `restartWorkAnim` 99.28%, `cSubScrShopMain::move` 99.18%, `drawDepthBlur` 99.16%, `cMcSave::fileLoad` 98.35%, `drawDepthBlur2` 97.08%; then `makeClut`, `loadClutAlpha`.
   The two `drawDepthBlur` texts do not compile as they stand: `#include "fpu.h"` for `ftoi()`.
**Solved, look for the same in the others:** `cVram::loadTim2`, `cVram::loadSet` had 9 equal lines that fill a register written out; as one inline function with the values as parameters both match (each parameter is an instruction
more in the loop). `Tim2LoadTexture`: the pointer goes on behind the last register too (`p += 2;`, one instruction more in the loop). How many are missing shows a try with copies: `int a = cbp + 4; int b = a; cbp = b;` is one more.
Parked texts that matched untouched with the option: `drawScaledPicture` (99.25% before). So `retry_parked.py` over the rest is worth its time; a park that is a whole file must be cut down to its function first.
