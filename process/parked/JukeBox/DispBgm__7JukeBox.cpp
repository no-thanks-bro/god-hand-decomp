/* DispBgm__7JukeBox: 66.85%, 178 instructions, the original 177.
   Stuck: the first run of the pass "loop" (tools/loops.py) moves `&m_ID` (this + 0x30, life 58, savings 2) in front of the loop and makes a counter
   of its own for `i + 0x30`; in the game both are calculated again in each round ($s3 = $s1 + 0x30 in each arm, $s0 = $s2 + 0x30), so $fp stays free.
   The address of the first call of each arm is not shared with that of the second call there: the first is written straight into $a0, the second one
   gets a register of its own.
   Excluded: getters for the two tables, a local for i + 0x30, setters for the message (they make it worse), wrappers of showFamily / hideFamily, u32 i.
   Also excluded: the 64 mixtures of showFamily and getIDWork(no)->m_Flag for the calls inside the loop (none is better).
   Next idea: more instructions in the loop at the time of that pass, so that the limit is not reached; the calls behind the loop
   (getIDWork(8) with the old address, then a new one for 9 and 8) are drawn from the same pattern. */
void JukeBox::DispBgm() {
    for (int i = 0; i < PAGE_BGM_NUM; i++) {
        if (i < BgmNumTbl[m_Page]) {
            m_ID.showFamily(i + 0x10);
            m_ID.showFamily(i + 0x30);
            m_ID.getIDWork(i + 0x30)->m_MessageNo = BgmTbl[m_Page][i] + 0x2000;
        } else {
            m_ID.hideFamily(i + 0x10);
            m_ID.hideFamily(i + 0x30);
        }
        if (i == m_Cursor && m_Rno1 == CURSOR_BGM) {
            m_ID.showFamily(i + 0x1C);
        } else {
            m_ID.hideFamily(i + 0x1C);
        }
    }
    if (m_Rno1 == CURSOR_BGM) {
        if (m_Cursor < LINE_NUM) {
            m_ID.showFamily(8);
            m_ID.hideFamily(9);
            m_ID.getIDWork(8)->m_Y = m_Cursor * 40.2f + 153.0f;
        } else {
            m_ID.hideFamily(8);
            m_ID.showFamily(9);
            m_ID.getIDWork(9)->m_Y = (m_Cursor - LINE_NUM) * 40.2f + 153.0f;
        }
    } else {
        m_ID.hideFamily(8);
        m_ID.hideFamily(9);
    }
}

