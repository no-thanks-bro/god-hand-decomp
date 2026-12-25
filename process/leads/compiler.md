# Compiler: what the samples showed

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
