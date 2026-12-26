/* 98.91%, 184 of 184 instructions; only the place of "lui $fp, %hi(g_EmManage)" in front of the loop differs.
   The first run of the pass "loop" must take the high part of g_EmManage out of the loop; ours leaves it for the second run
   (tools/loops.py: 60 instructions, it would need 58 or 59). So the loop had one or two instructions less at that point.
   cOmb3 (0x1b4a18) has the same picture: solve both together. Files with a local vector in R0_break do not show it.
   Excluded: other forms of the loop (break, while, reference, pointer in front of it), return type of cScrPiece::isActive,
   13 spellings of cScrPiece::move; permute.py finds nothing in 90 seconds.
   Next idea: cScrPiece::move itself (all its users match with it as it stands, so it may still lack something). */
void cOme9::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT:
        Snd.SeCall(SE_BLK_2, 9, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        m_Timer = 30;
        SetEffect(eEffDataType_Ome9, eEffId_1, this, 0, -1, (cObj *)-1);
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case BREAK_FLY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_FADE:
        m_Timer--;
        m_Color.w = m_Timer / 15.0f;
        if (m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        m_Rno0 = R0_DIE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }

    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move();
    }
}

