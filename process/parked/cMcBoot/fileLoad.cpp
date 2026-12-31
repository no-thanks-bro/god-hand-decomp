/* 91.3%, one saved register short. The constant 1 stands in two registers in the game: $s4 for the shifts of isFile(), $s6 for the two m_IsEnd = 1; ours joins them
   in the pass "loop" (tools/loops.py: r144 savings 4). Excluded: else in place of return, one m_IsEnd = 1 for both arms, a local, == true, permute.py 4 minutes. This text matches as it stands with a compiler that does not join constants of two widths (process/leads/compiler.md); a setter with `const u8 &` does not help here; nor the option -mvu0-use-vf0-vf15, isFile() with its new two locals, eight setters or locals for m_IsEnd (31 December). Same family as cMcSave/fileLoad.cpp (what leaves the loop).
   31 December, second reader: nearest text 99.66%, all registers right: `u8 isEnd;` and `next: isEnd = 1;` in front of the loop, `m_IsEnd = isEnd;` in both arms (also `for (isEnd = 1;;)`); only `li s6,1` then stands
   in front of `addiu s0,s1,0x88`, in the game behind `lui s5`: so the game's 1 for m_IsEnd was taken out by the second run over the loop (or by the first behind Sys). In the first run combine_movables joins every
   constant of one byte with the 1 of the shift. Ways out that the source of the compiler leaves: (a) a constant 1 of 8 or 16 bits that stands in front of the first shift in the loop and is dead at the end takes the two
   of m_IsEnd as its partners, is itself joined with the shift, and they stay for the second run; (b) the register of the value was made by gcse. No text for either found. Without effect: seven types for the `bit` of isFile() at its three
   possible places, nine setters that return the value, const &, do { } while (0), = in a chain. Worse (79 to 90%): isFile() cut into two smaller functions, 36 forms.
   Third reader: the order of the game's constants (0x14, 1 of the shift, Sys, 1 of m_IsEnd) is the plain order of the text, so nothing but the joining is wrong. The compiler does not join a constant when its variable is also
   used outside of the loop, is set twice in it, or is wider than the first one (64 bits). Measured: a local u8 / int / bool set in the exit block or at the start of each arm stays in the loop (90.3%), u64 is made
   narrow before the loops are looked at (91.3%, joined); set in front of the test 88.3 to 89.6%; else in place of return, the good case first 85.3%; one m_IsEnd = 1 behind both tests or one error number for both: 86% and less. */
void cMcBoot::fileLoad() {
    int ret;

    switch (m_SubStep) {
    case 0:
    next:
        for (;;) {
            if (m_LoadNo >= FILE_NUM) {
                omakeStatusSet();
                if (isFile(-1)) {
                    bitOn(Sys.m_Flag584, cSys::FLAG584_MC_FILE);
                    if (!m_IsFree) {
                        setError(ERROR_FULL_FILE);
                        return;
                    }
                    m_IsEnd = 1;
                } else {
                    if (!m_IsFree) {
                        setError(ERROR_FULL);
                        return;
                    }
                    m_IsEnd = 1;
                }
                return;
            }
            if (isFile(m_LoadNo) == true) {
                break;
            }
            m_LoadNo++;
        }
        McPort.SetDirName(m_LoadNo);
        ret = McPort.ReadOpen(McPort.m_DirName, false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = 1;
        break;
    case 1:
        if (McPort.CheckCommand(&ret) == true) {
            switch (McBoot.ReadOpenCheck(ret)) {
            case CHECK_OK:
                m_Fd = ret;
                ret = McPort.ReadFile(m_Fd, GetInfoDataAddr(m_LoadNo), INFO_SIZE, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = 2;
                break;
            case CHECK_NO_FILE:
                m_IsFile.off(m_LoadNo);
                goto next;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    case 2:
        if (McPort.CheckCommand(&ret) == true) {
            switch (McBoot.ReadFileCheck(ret)) {
            case CHECK_OK:
                ret = McPort.FileClose(m_Fd, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = 3;
                break;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    case 3:
        if (McPort.CheckCommand(&ret) == true) {
            switch (ReadFileCloseCheck(ret)) {
            case CHECK_OK:
                if (GetInfoDataAddr(m_LoadNo)->m_Version != 0.1f) {
                    m_IsFile.off(m_LoadNo);
                }
                m_LoadNo++;
                goto next;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}
