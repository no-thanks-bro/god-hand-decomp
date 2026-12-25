/* R0_break__7cOmDoor, 99.2% (243 of 243). In front of the loop at the end the constants stand in another order: the game has 1 ($s7), -1000.0f, g_EmManage, the address of the matrix, 0x60;
   ours has the address of the matrix in front and the 1 behind -1000.0f. tools/loops.py: the first pass sees 63 instructions and leaves the 1 and g_EmManage for the second one.
   getPartsNum() in the test (right in Initialize and setAllPiece) gives 241 instructions here (89%): no register is kept for the 1.
   Excluded: helpers around move() by number, by pointer, for the whole loop; break in place of the second condition; a pointer to the piece; y in front of the loop; bool for m_Active.
   Next: what makes the loop shorter or longer in the first pass. */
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

    for (int i = 1; i < m_PieceNum && m_PartsNum != i; i++) {
        f32 minSpeedY = -1000.0f;
        m_pPiece[i].move(minSpeedY);
    }
}
