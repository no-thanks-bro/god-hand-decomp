/* 94%: the game has the address of g_HeatSys in a register and reads 0x10 from it; a member or an inline function that tests it gives one address. Next: the inline function that others use for the mode. */
void cEm00::func_00249960() {
    u16 flag;

    capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, ArenaCenter);
    m_Flag |= 0x30400;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3917] + (u32)m_pData, m_pData[3918] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_00();
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_00();
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_00();
        }
        m_Flag &= ~0x3000000;
        m_Rno2++;
    case 1:
        approachArenaEdge(0.0f);
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (!g_HeatSys.m_HeatMode) {
        setNextAttack();
    }
}
