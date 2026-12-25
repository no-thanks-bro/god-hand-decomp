# Compiler: what the samples showed

- A global pointer that the game loads again after `p->member = x`: with build 1.36 only when the global is an object that holds the pointer (`struct { T *p; }`, a small class with `operator->`).
  Known: `pCamWork`, `g_Sce`, `g_SaveManager`, a pointer in 28 rooms. Try the form once in the header of the owner, not per function.
- `Sys` flags: `flagOn(u32 &f, u32 n) { f |= n; }` and `flagOff` as inline functions match (`cScenario::endCasinoBattle`); `Sys.m |= n` written directly loads the address into a register first.
- `if (m_x & bit) return true; return false;` gives `movz`; `return (m_x & bit) != 0;` gives `sltu`.
- `cRelSys::unlinkFree`: no build and no option gives the other operand order (165 combinations, best 92.3%). It is the source, not the compiler.
- Not settled: `cSceAtManager::AtExecute` and `cEventMotion::getMotionType` (other registers), 0x377cb8 (order).
