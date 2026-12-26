/* 91%, the clamp in front of setHp: game `movz` with the sum in another register; `? :` gives `movn` in both directions. Next: an inline addHp(int) with a limit of its own. */
void cEm00::func_0023AAD0() {
    u16 flag;

    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[770] + (u32)m_pData, m_pData[771] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Flag |= 0x8000;
        m_Flag &= ~2;
        m_Rno2++;
    case 1:
        m_Flag |= 0x400000;
        if (moveMotion(this)) {
            m_Rno2++;
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[770] + (u32)m_pData, m_pData[771] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 3:
        m_Flag |= 0x400000;
        setHp(m_Hp + 1 <= m_HpMax ? m_Hp + 1 : m_HpMax);
        if ((Sys.m_FrameNo & 7) == (field_0x17d0 & 7)) {
            m_Flag2 &= ~0x8000000;
            searchRoute(*Getplayer()->m_pPos);
            if (getRoutePos(field_0x16a0)) {
                m_Flag2 |= 0x08000000;
            }
            if (m_RouteLength < 8.0f) {
                m_WorkI[0] = 0;
                m_Flag &= ~0x8000;
        m_Flag |= 2;
            }
        }
        if (m_AngerTime) {
            m_Rno2 = 4;
        }
        if (moveMotion(this) && m_WorkI[0] == 0) {
            m_Rno2 = 4;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[772] + (u32)m_pData, m_pData[773] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        m_Flag |= 0x400000;
        if (moveMotion(this)) {
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}
