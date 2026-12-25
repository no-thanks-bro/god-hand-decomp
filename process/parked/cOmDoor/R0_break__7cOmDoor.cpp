/* R0_break__7cOmDoor, 98.8% (243 of 243). In front of the loop at the end the constants stand in another order: the game has 1 ($s7), -1000.0f, g_EmManage, the address of the vector, 0x60;
   ours has the address of the vector, -1000.0f, 0x60, 1, g_EmManage. Excluded: a pointer to the piece, m_pPiece + i, break in place of the second condition.
   Next idea: the same cause as in Initialize (m_PieceNum). The 5 is a bit of m_OmFlag that has no name yet (include/cOmBase.h). */
void cOmDoor::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        tagEFF_PARAM param;
        if (bitTest(m_OmFlag, 5)) {
            param.m_Flag = tagEFF_PARAM::FLAG_EVENT;
        }
        cVec pos; /* not used */
        pos = *getPos();
        SetEffect(eEffDataType_0, eEffId_26, this, &param, -1, (cObj *)-1);
        Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        if (m_pObjColl) {
            g_CollScr.release(m_pObjColl);
            m_pObjColl = 0;
        }
        m_Timer = 30;
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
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

    for (int i = 1; i < m_PieceNum; i++) {
        if (m_PartsNum == i) {
            break;
        }
        m_pPiece[i].move(-1000.0f);
    }
}
