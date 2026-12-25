/* 51.16%, 83 of 86 instructions. Stuck: the game keeps the addresses of Sys.m_Flag5e4 and of the counter in registers and stores the 0 of the counter in both arms.
   Tried: flagTest() on the member. Next: bitCk() for the second test (as in moveSelect), a reference to the counter. */
void MessScript::moveWaitKey() {
    switch (m_Step) {
    case 0:
        if (m_Wait != 0) {
            break;
        }
        m_Flag |= FLAG_WAIT_KEY;
        m_WaitCount = 0;
        m_Step++;
    case 1:
        m_WaitCount++;
        WaitKeyCount++;
        if (flagTest(Sys.m_Flag5e4[0], 4)) {
            break;
        }
        if (m_KeyMode == 1) {
            if (WaitKeyCount < 90) {
                break;
            }
            WaitKeyCount = 0;
        } else if ((Sys.m_Key.m_On & KeyMask2) || (Sys.m_Key.m_Push & 0x10000000)) {
            WaitKeyCount = 0;
        } else {
            break;
        }
        m_Flag &= ~FLAG_WAIT_KEY;
        m_Flag &= ~FLAG_SKIP;
        nextCode(&m_ScriptTime, &m_pScript);
        setState(STATE_TEXT);
        if (Sys.m_Flag5e4[0] & 0x20000000) {
            Event.clearCutSync();
        }
        break;
    }
}
