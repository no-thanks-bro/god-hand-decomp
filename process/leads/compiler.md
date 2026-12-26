# Compiler: what the samples showed

- **Result of the count over the whole game (F9e):** no place was found that needs the rule, numbers or pointers (table in `docs/compiler.md`). Plain variables with the unchanged build are out. Reference or object everywhere against a compiler without the rule stays open: both give identical code in all six pieces.
  For the copy: one cause; also numbers of a single function (0x3bd540, 0x3bd9d0). Against it: 0x10f8 of `r100` still has no plain form that matches; no original build without the rule is at hand; the reference form costs nothing in the match.
  Checked by hand: about 40 places. Counted by the script only: the rest of the packets and two kept pointers (0x2bffc0, 0x2c047c). The script takes a pointer as a member store when its base comes from a parameter or from memory; a store through a plain `int *` looks the same.
  `process/tools/global_scan.py` counts, `process/parked/compiler/six_forms.cpp` holds the six pieces (`-DNF=1` plain, 2 reference, 3 object). None of the six is a full match: names and types are stand-ins, compared were the order and number of loads and stores.
  What would decide: a flag of a `static` object tested after a store to a member (none found), or a plain form for 0x10f8 of `r100`.
- Not started from F9e: (b) the seven missed samples, (c) `Light_curent_set2` and `Del_LightData`.
- **Open decision: the reloads concern numbers too, not only pointers** (`docs/compiler.md`). 0x1344a0, 0x2f11f0, 0x163840 (five plain numbers besides two bytes; two of them used by one function only) match completely with plain variables and the
  late-loads copy; the unchanged build needs a reference getter or an object around each number. Sources: `process/parked/compiler/`. For the copy: one cause for everything, natural source. Against it: 0x10f8 of `r100` (below)
  matches only with the reference form, and an unchanged build does have a matching form for every sample, which the rule for a changed compiler (`CLAUDE.md` 4) must be weighed against.
- `X()->` gives the same result with both compilers for all 16 pointer samples, so files written with it need no rewrite whatever is decided.
- To tell a real case: the store must be `sw`/`sh`/`swc1` to a member. After a byte store, or a store through a plain `int *` / `u64 *`, every build loads again (so the many reloads of `DISPLAY_W` between packets prove nothing).
- `Esp::init2` (0x2f40c0) misses only the name of a callee (`kill`), its code is right.
- Not done of the open points: 0x139ff8, 0x153b00 (more numbers); the real causes of the other six misses; the two registers for 0xFF; a second function like 0x10f8. Tried there without effect, with plain pointers and the copy only: a local for `now()`,
  the sum the other way round, a setter, an inline that returns the sum, an inline with the member or the pointer by reference, two statements.
- A global pointer that the game loads again after `p->member = x`: `extern T *g_X; inline T *&X() { return g_X; }`, used as `X()->...` everywhere (`docs/compiler.md`, 16 functions, 9 match). `g_X.p->` does the same except in 0x10f8 of `r100`; `operator->`, `volatile` and a getter by value do not.
  Best supported, not proven: a second function like that one (a loop that stores through the pointer) would decide. To test a form use `scratch/`-samples with a macro for the declaration.
- `if (n >= 0) m_Task[n]....` after `taskExec`: an inline member of `cScenario` that gets the result; without it `this` and the pointer change registers (0x1a6a78, 0x28e7c8).
- Not done: rule 2 (one constant of two widths), `Light_curent_set2`, `Del_LightData`. Open in the samples, for reasons other than the pointer: `R203Init` (order of the arguments of `SetDisable`), `R201Move`, `cScenario::endExtraGame`, 0x2c4ef0, 0x2c8 of `r606`, 0xb68 of `r300`, 0xe80 of `r601`.
- `Sys` flags: `flagOn(u32 &f, u32 n) { f |= n; }` and `flagOff` as inline functions match (`cScenario::endCasinoBattle`); `Sys.m |= n` written directly loads the address into a register first.
- `if (m_x & bit) return true; return false;` gives `movz`; `return (m_x & bit) != 0;` gives `sltu`.
- `cRelSys::unlinkFree`: no build and no option gives the other operand order (165 combinations, best 92.3%). It is the source, not the compiler.
- Not settled: `cSceAtManager::AtExecute` and `cEventMotion::getMotionType` (other registers), 0x377cb8 (order).

The function that tells the forms apart, 0x10f8 of `r100` (matches as it stands; `now()` = 0x1028 of `r100`, the work pointer = 0x3480 of its data):

    struct W { int m0; u8 m4, m5; }; extern W *g_Work; inline W *&Work() { return g_Work; }
    void f() {
        Sce()->m_Cur->sleep(1);
        Work()->m0 = now() + *g_RoomSave.getFree(0);
        while (1) {
            Work()->m5 = 0;
            *g_RoomSave.getFree(0) = Work()->m0 - now();
            Sce()->m_Cur->sleep(1);
        }
    }
- **Padding in front of `sqrt.s` and `div.s`: solved, it is `-g`** (main only; `docs/compiler.md`, "Debug information"). `main` in `config/compiler.json`; `tools/cc.py` adds it for `src/` without `src/modules/` and for scratch files compared with main.
  - Two `nop` = the division is the first instruction of a source line, one = the second, none = deeper in the line (one `nop` behind `mtc1` can be the one that `mtc1` needs). Neighbours in different lines after scheduling count too.
  - A missing or extra pair is now a matter of the source: a local of its own, or an inline function around the division. `m_BoundRadius = sqrtf(capVu0LengthSq(v))` has no padding; with `inline f32 Sqrt(f32 x) { return sqrtf(x); }` 0x2ba878 matches.
    So `updateBoundRadius` in `cCollisionUnit.h` (`Line`, `Box`, `Rectbox`) needs such a function: for the owner of that header.
  - `--flags` of `try.py` and `bakeoff.py` replaces everything: write `-g` there for main.
  - 101 of 155 `sqrt.s` have no test for a negative number: evidence for a helper in assembly, with samples, in `asm_sqrt.md` (not decided). An `asm` gets a line label like any statement, except in `return f(x);` or as the argument of a call.
  - **What gains by `-g`.** Parked versions: none became better, but only 2 of 26 compile with `retry_parked.py` (`cCockBase::move`, `cDir::init`, no padding in the game). Of the others of main, `calcParabolaVector` (4) and `checkDamage` (1) of
    `cOmBase` have padding in the game and will gain; the rooms are modules, without `-g`.
    Functions that are still `INCLUDE_ASM` in a file that exists and have padded divisions (number): `ColiseumBattle`: func_001EFA50 (1), func_001F00E8 (1); `cCamera`: func_00135348 (3), func_00135EC8 (1), func_00136640 (3), ObbCheckObb (5), func_001377E8 (2), getScreenPos__C7cCameraRC4cVec (2), update__7cCamera (14); `cEmBase`: func_0028F108 (2), func_0028F5B0 (3); `cModel`: Tag_set_rate__6cModelib (3), Trans__6cModel (2), func_0014C7E8 (18), cModel::makeTag (9), func_0014D828 (1), func_0014DFD8 (1); `cObjBase`: KageDraw__8cObjBase (2); `cOmBase`: calcParabolaVector__7cOmBaseR4cVecRC4cVecT2ff (4), checkDamage__7cOmBaseP11cDamageTake (1); `cSnd_2`: func_002D22F0 (1); `espEmitter`: func_00300EF8 (2), func_003041B8 (4), func_00304F80 (1); `espWork`: func_002FC1A0 (5), func_002FD078 (2), calcDepthOffset (1), espBase::calcCorner (2); `file_2b2438`: func_002B4228 (1).
  - Open: 0x2ac5b0 (`cIDBase`) matches but for the pair (95%): the division must come from another line than the call of `ESHermite`; three locals and one inline function did not do it.
  - Open: was the sound code compiled without `-g`? 16 divisions, none padded; its 20 matching functions are the same with both.
