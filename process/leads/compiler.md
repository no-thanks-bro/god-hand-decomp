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
- **Padding in front of `sqrt.s` and `div.s`: open, touches several hundred functions.** The game has `nop; nop` in front of 147 of 155 `sqrt.s` and 623 of 967 `div.s` (62 have one, 278 none), in all units. Our build writes none after a call:
  `jal; (slot); mov.s $f12,$f0; sqrt.s` is `...; mov.s; nop; nop; sqrt.s` in the game.
  - It comes from the assembler (`Ps2EeAs`, `-Wdivbug-on` says why): it pads a division nearer than two instructions behind a label or a conditional branch, not behind `jal`, `jalr`, `j`.
    In the game no division stands within two instructions of such a place without padding, but most padded ones have no branch or label near.
  - It compares with the address of the last branch even when that is in another section: some functions get the two `nop` by chance, depending on the function before them in the file. A match of such a function alone proves nothing.
  - Not it: the templates of `cc1plus` 1.36 (no `nop`), `-g`, `-g1`, `-gstabs` (tried on three functions: no label in front of `sqrt.s`).
  - Next ideas: other builds of the assembler; labels for each statement in the compiler's output; the addresses of the last branch when all functions stand in one section.
