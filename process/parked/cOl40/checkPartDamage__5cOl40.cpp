/* without -mvu0-use-vf0-vf15 this text matches, with it 89.0%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cOl40::checkPartDamage() {
    for (u32 i = PART_FRONT; i < PART_NUM; i++) {
        if (m_PartWait[i] > 0.0f) {
            m_PartWait[i] -= m_MotionSpeed * Sys.m_SpeedRate;
            if (m_PartWait[i] < 0.0f) {
                m_PartWait[i] = 0.0f;
            }
        }
    }
    if (m_pDamageTake[PART_ALL] && checkDamage(m_pDamageTake[PART_ALL])) {
        setHp(PartHp[PART_ALL]);
        setPartHp(PART_ALL, PartHp[PART_ALL]);
        int damage = m_pDamageTake[PART_ALL]->m_Damage;
        m_Damage = damage;
        if (g_HeatSys.m_HeatMode) {
            m_Damage = damage * 2;
        }
        startShake(m_Damage);
        for (u32 i = PART_FRONT; i < PART_NUM; i++) {
            if (m_pDamageTake[i] && m_PartWait[i] == 0.0f && bitTest(m_pDamageTake[i]->m_TakeFlag, 0)) {
                subPartHp(i, m_Damage);
                /* how long the part cannot be hit again, by the kind of the blow */
                switch (m_pDamageTake[PART_ALL]->field_0x46) {
                case 26:
                case 27:
                case 28:
                case 29:
                case 30:
                case 31:
                case 32:
                case 33:
                case 34:
                case 35:
                case 36:
                case 37:
                case 38:
                case 39:
                    m_PartWait[i] = 15.0f;
                    break;
                default:
                    m_PartWait[i] = 3.0f;
                    break;
                }
                switch (i) {
                case PART_FRONT:
                    if (!m_IsBroken[PART_FRONT]) {
                        SetEffect(eEffDataType_Ol40, eEffId_0D, this, 0, -1, (cObj *)-1);
                        Snd.SeCall(SE_BLK_2, 0x10F, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_2, 0x117, *this, 0, 0, 0, 0);
                    }
                    break;
                case PART_BACK:
                    if (!m_IsBroken[PART_BACK]) {
                        SetEffect(eEffDataType_Ol40, eEffId_0E, this, 0, -1, (cObj *)-1);
                        Snd.SeCall(SE_BLK_2, 0x10F, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_2, 0x117, *this, 0, 0, 0, 0);
                    }
                    break;
                case PART_LEFT:
                    if (!m_IsBroken[PART_LEFT]) {
                        SetEffect(eEffDataType_Ol40, eEffId_16, this, 0, -1, (cObj *)-1);
                        Snd.SeCall(SE_BLK_2, 0x10F, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_2, 0x117, *this, 0, 0, 0, 0);
                    }
                    break;
                case PART_RIGHT:
                    if (!m_IsBroken[PART_RIGHT]) {
                        SetEffect(eEffDataType_Ol40, eEffId_0F, this, 0, -1, (cObj *)-1);
                        Snd.SeCall(SE_BLK_2, 0x10F, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_2, 0x117, *this, 0, 0, 0, 0);
                    }
                    break;
                }
            }
        }
    }
}
