/* 99.5%, one instruction too many (an `addiu`): first draft, nothing tried yet. */
void cEm00::func_002373B0() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[2102] + (u32)m_pData, m_pData[2103] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 60;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 15;
            break;
        case 2:
            m_StateTimer = 20;
            break;
        case 3:
        case 4:
            m_StateTimer = 25;
            break;
        case 5:
            m_StateTimer = 30;
            break;
        }
        if (pPl->m_Hp < 2) {
            m_StateTimer = 25;
        }
        m_SeTimer = 90;
        m_Rno2++;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (pPl->m_Hp > 0) {
            if (m_SeTimer) {
                m_SeTimer--;
            } else {
                setEscapeActBtn();
                if (Sys.m_Pad[0].m_Push & 0xF0) {
                    m_StateTimer--;
                }
                if (Sys.m_Pad[0].m_Push & 0xF00000) {
                    m_StateTimer -= 4;
                }
            }
            if (field_0x3ac & SEQ_NEXT) {
                if (pPl->m_Hp > 0 && m_StateTimer <= 0) {
                    pPl->m_Rno2++;
                    m_Rno2++;
                }
                m_SeTimer = 999;
                return;
            }
        } else {
            return;
        }
        break;
    case 2:
        m_Rno2 = 3;
    case 3:
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_BLOW1) {
            decHp(50, 0, 0, 0);
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            setRno(1, 21, 0, 0);
        }
        break;
    }
}
