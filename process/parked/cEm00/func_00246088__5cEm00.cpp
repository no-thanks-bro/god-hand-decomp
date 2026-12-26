/* 51%, the first version; the flag for func_00260438 and the test of the room 0x303. */
void cEm00::func_00246088() {
    u16 flag;
    bool isMove = true;

    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        if (Sys.m_RoomNo == 0x303) {
            if (!(m_Flag2 & 0x02000000)) {
                m_Flag2 |= 0x02000000;
                isMove = false;
                m_MutekiTime = 10.0f;
            }
        }
        if (isMove) {
            func_00260438();
        }
        flag = getMotionFlag();
        SetMotion(this, m_pData[755] + (u32)m_pData, m_pData[757] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_StateTimer = 3;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this)) {
            m_StateTimer--;
            if (m_StateTimer <= 0) {
                setNextAfterAttack();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}
