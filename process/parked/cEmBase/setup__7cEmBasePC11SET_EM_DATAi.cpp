/* 90%, waits for SET_EM_DATA in cEmManage.h (m_Pos 0x10, m_AngY 0x20). Left: only the order of independent stores.
   Game: 1.0f into 0x630 is the last store before the branch (delay slot), and at the end 0x570 stands in front of 0x574 with
   the constants -1, 2 in $a1, $a0. Tried: both orders of the 1.0f stores, both of 0x570 / 0x574.
   Next: 0x254 set through bitOn(.., 27), the 1.0f of 0x630 or 0x3A8 through an inline function. */
int cEmBase::setup(const SET_EM_DATA *pSet, int no) {
    *m_pPos = pSet->m_Pos;
    m_PosOld = *m_pPos;
    m_Rot.y = pSet->m_AngY;
    m_SetNo = no;
    field_0x531 = 3;
    m_HpBarRate = 1.0f;
    field_0x610 = 0;
    m_HpBarType = 0;
    m_IsBoss = 0;
    m_HpBarOff = 0;
    field_0x623 = 0;
    m_HpBarFlag = 0;
    m_LockOff = 0;
    m_HeatDamageType = 0;
    m_HpBarAlpha = 1.0f;
    if (isIdInRange(m_Id, OBJ_ID_DEVIL, OBJ_ID_OM)) {
        m_pHpBar = &Cockpit->m_EmBar.m_Bar[cCockEmBar::BAR_DEVIL];
    } else {
        m_pHpBar = &Cockpit->m_EmBar.m_Bar[cCockEmBar::BAR_NORMAL];
    }
    m_pHpBar->restartAnim();
    field_0x3a8 = 1.0f;
    field_0x254 |= 0x8000000;
    field_0x574 = 2;
    field_0x570 = -1;
    return 1;
}
