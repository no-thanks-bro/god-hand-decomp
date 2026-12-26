/* 99.1%, everything right but the target of one `b` (block 8 goes to block 17, in the game to block 11).
   Tried: the sound behind the switch of m_Rno2 (97.3%) and inside of case 1 (this). Next idea: another form of the switch of the five sounds. */
void cEm63::R1_move_02() {
    m_Flag |= FLAG_SHOOT | FLAG_TURN;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[48] + (u32)m_pData, m_pData[49] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_WorkTime[0] = 15.0f;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            if (m_WorkTime[0] <= 0.0f) {
                switch (irand() % 5) {
                case 0:
                    Snd.SeCall(SE_BLK_EM, 10, *this, 0, 0, 0, 0);
                    break;
                case 1:
                    Snd.SeCall(SE_BLK_EM, 11, *this, 0, 0, 0, 0);
                    break;
                case 2:
                    Snd.SeCall(SE_BLK_EM, 14, *this, 0, 0, 0, 0);
                    break;
                case 3:
                    Snd.SeCall(SE_BLK_EM, 15, *this, 0, 0, 0, 0);
                    break;
                case 4:
                    Snd.SeCall(SE_BLK_EM, 16, *this, 0, 0, 0, 0);
                    break;
                }
            }
        }
        break;
    }
}
