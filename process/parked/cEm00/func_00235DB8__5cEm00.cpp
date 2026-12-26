/* 90%, the test for the kinds 0x250 and 0x251: a `switch` gives beql for bnez, an `if` with || three instructions less. Next: `switch` with other empty kinds. */
void cEm00::func_00235DB8() {
    cPlBase *pPl;
    u32 motion;
    u32 seq;

    pPl = Getplayer();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
            motion = m_pData[1689] + (u32)m_pData;
            seq = m_pData[1690] + (u32)m_pData;
        } else {
            motion = m_pData[794] + (u32)m_pData;
            seq = m_pData[795] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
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
            m_StateTimer = 60;
        }
        field_0x56e = 15;
        m_SeTimer = 30;
        m_Rno2++;
    case 1:
        g_CollSolidManage.SetActive(this, 0);
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeTimer > 0) {
            m_SeTimer--;
            setEscapeActBtn();
            if (Sys.m_Pad[0].m_Push & 0xF0) {
                m_StateTimer--;
            }
            if (Sys.m_Pad[0].m_Push & 0xF00000) {
                m_StateTimer -= 4;
            }
            if (m_StateTimer <= 0) {
                m_Rno2 = 4;
                pPl->m_Rno2 = 4;
            }
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
            motion = m_pData[1691] + (u32)m_pData;
            seq = m_pData[1692] + (u32)m_pData;
        } else {
            motion = m_pData[796] + (u32)m_pData;
            seq = m_pData[797] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        g_CollSolidManage.SetActive(this, 0);
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        m_IsAttackHit = 0;
        if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
            motion = m_pData[1693] + (u32)m_pData;
            seq = m_pData[1694] + (u32)m_pData;
        } else {
            motion = m_pData[798] + (u32)m_pData;
            seq = m_pData[799] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_StateTimer = 30;
        m_Rno2++;
    case 5:
        if (m_StateTimer) {
            m_StateTimer--;
            g_CollSolidManage.SetActive(this, 0);
            m_MutekiTime = 3.0f;
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}
