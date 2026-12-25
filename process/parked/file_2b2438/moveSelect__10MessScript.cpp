/* 89.66%, 87 of 87 instructions. Stuck: only the limit of m_Select: the game has bltzl, then `last >= select` with movz on the last answer and a copy of the result.
   Tried: an inline function with two returns or nested ? :, if / else into an int, a function for the smaller of two. Next: the test for 0 behind the other one, m_Select read by an s16 parameter. */
/* GUESS: the names */
inline int getSmaller(int a, int b) {
    if (a >= b) {
        a = b;
    }
    return a;
}
inline s16 clampSelect(int select, int last) {
    s16 result;
    if (select < 0) {
        result = 0;
    } else {
        result = getSmaller(last, select);
    }
    return result;
}

void MessScript::moveSelect() {
    if (bitCk(Sys.m_Flag5e4, 27)) {
        return;
    }
    m_Flag |= FLAG_SELECT;
    s16 old = m_Select;
    if (Sys.m_Key.m_Push & ((1UL << 50) | (1UL << 27))) {
        m_Select--;
    }
    if (Sys.m_Key.m_Push & ((1UL << 51) | (1UL << 26))) {
        m_Select++;
    }
    m_Select = clampSelect(m_Select, m_SelectNum - 1);
    if (m_Select != old) {
        playSe(0, 0x15F, NULL);
    }
    if (Sys.m_Key.m_Push & 0x10000000) {
        Message->m_Answer = m_Select;
        playSe(0, 0x15E, NULL);
        m_Flag &= ~FLAG_SKIP;
        m_Flag &= ~FLAG_SELECT;
        m_Flag |= FLAG_SELECTED;
        nextCode(&m_ScriptTime, &m_pScript);
        setState(STATE_TEXT);
    }
}
