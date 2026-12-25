/* replay, 89%: the game keeps the high halves of the addresses of Sys.m_StopFlag and ReplayNo in registers over the loop ($t2, $t1), ours loads them again.
   Excluded: one struct for the three variables. The variables: static int ReplayNo (0x755800), ReplayNum (0x755804); static u8 (*ReplayData)[32] (0x755840).
   Next: ReplayNo behind a reference; the loop as while / do; a pointer to the record */
void classPAD_WORK::replay() {
    if (flagTest(Sys.m_StopFlag[0], cSys::STOP_REPLAY)) {
        for (int i = 0; i < 32; i++) {
            m_Data.m_Byte[i] = ReplayData[ReplayNo][i];
        }
        ReplayNo++;
        if (ReplayNo >= ReplayNum) {
            bitOff(Sys.m_StopFlag[0], cSys::STOP_REPLAY);
        }
    }
}
