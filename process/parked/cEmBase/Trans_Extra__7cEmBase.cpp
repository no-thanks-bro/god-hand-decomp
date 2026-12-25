/* 98.5%, 206 instructions, the game 205. Left: the jump behind "if (m_HpBarFlag & HPBAR_FOLLOW)": the game has a plain beqz with a nop
   to the load of m_HpBarType, ours a beql with that load in its slot. Everything else is equal.
   Next: another form of that if, or of the last if / else. */
void cEmBase::Trans_Extra() {
    KageDraw();
    if (flagTest(Sys.m_Flag584, 3)) {
        return;
    }
    if (Sys.m_StopFlag2 & 0x40000) {
        return;
    }
    if (func_001FC708(&CoreSave)) {
        return;
    }
    if (m_IsBoss) {
        return;
    }
    if (m_HpBarOff) {
        return;
    }
    if (m_HpMax == 0) {
        return;
    }
    cVec pos;
    pos.x = getWorldTranslation().x;
    pos.y = getParts(4)->getWorldTranslation().y;
    pos.z = getWorldTranslation().z;
    if ((m_HpBarFlag & HPBAR_POS_SET) == 0) {
        switch (field_0x564) {
        case 0x223:
            m_pHpBar = &Cockpit->m_EmBar.m_Bar[cCockEmBar::BAR_EM23];
            break;
        case 0x209:
            m_pHpBar = &Cockpit->m_EmBar.m_Bar[cCockEmBar::BAR_EM09];
            break;
        case 0x220:
        case 0x221:
        case 0x222:
            m_pHpBar = &Cockpit->m_EmBar.m_Bar[cCockEmBar::BAR_BOSS];
            break;
        }
        m_pHpBar->restartAnim();
        m_HpBarPos = pos;
        m_HpBarFlag |= HPBAR_POS_SET;
    }
    f32 dist = capVu0Length(pos - m_HpBarPos);
    if (!(m_HpBarFlag & HPBAR_FOLLOW) && dist > 0.1f) {
        m_HpBarFlag |= HPBAR_FOLLOW;
    }
    if (m_HpBarFlag & HPBAR_FOLLOW) {
        m_HpBarPos = m_HpBarPos + (pos - m_HpBarPos) * 0.3f;
        if (dist < 0.0001f) {
            m_HpBarFlag &= ~HPBAR_FOLLOW;
        }
    }
    if (m_HpBarType) {
        drawHpBar2(m_HpBarPos);
    } else {
        drawHpBar(m_HpBarPos);
    }
}
