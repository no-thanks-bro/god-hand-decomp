/* 94.25% with an inline function `s16 wrapSelect(s16 select, s16 num)` with three returns (this form: 90.80%), 85 of 87 instructions. Stuck: the game reads m_Select with lh for the test and again with lhu for the value.
   Tried: the same written out with a local. Next: the inline function with the member behind a reference. */
void MessScript::moveSelect2() {
    m_Flag |= FLAG_SELECT;
    s16 old = m_Select;
    if (Sys.m_Key.m_Push & ((1UL << 48) | (1UL << 24))) {
        m_Select--;
    }
    if (Sys.m_Key.m_Push & ((1UL << 49) | (1UL << 25))) {
        m_Select++;
    }
    if (m_Select != old) {
        playSe(0, 0x15F, NULL);
    }
    /* behind the last answer comes the first */
    s16 now = m_Select;
    s16 select;
    if (m_Select < 0) {
        select = m_SelectNum - 1;
    } else {
        select = m_SelectNum - 1 < m_Select ? 0 : now;
    }
    m_Select = select;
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
