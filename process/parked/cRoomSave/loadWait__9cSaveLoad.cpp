/* 95.45%: only the order of `li $v0, 1` and `li $v1, 4` in front of the stores of the first arm (the game: 4 first).
   lw + dsrl needs the test as an inline with a u64 shift; bitTest of bit.h (s64) gives lwu + dsra, bitCk gives andi 0x40.
   setMode first and m_IsLoaded behind it: the two arms are no longer joined at the end. Next idea: the real helper behind `dsrl n; andi 1` on
   Sys + 0x584 (it stands in many functions of main, 0x2a5ec0 has two). */
inline u64 tst(u32 flag, int no) { return ((u64)flag >> no) & 1; }

void cSaveLoad::loadWait() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK)) {
        return;
    }
    if (tst(Sys.m_Flag584, 6)) {
        m_IsLoaded = 1;
        setMode(MODE_LOADED, 0);
    } else {
        setMode(MODE_END, 0);
    }
}
