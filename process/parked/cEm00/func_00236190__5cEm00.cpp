/* 91%, the order of setEscapeActBtn and the last calls: first draft. Next: one call of setEscapeActBtn behind the `if`. */
void cEm00::func_00236190() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[326] + (u32)m_pData, m_pData[327] + (u32)m_pData, 0, 0.0f, 0, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 5;
            break;
        case 2:
            m_StateTimer = 10;
            break;
        case 3:
        case 4:
            m_StateTimer = 15;
            break;
        case 5:
            m_StateTimer = 20;
            break;
        }
        m_SeTimer = 4;
        field_0x56e = 15;
        field_0x56c = 1;
        m_Rno2++;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            m_StateTimer--;
        }
        if (Sys.m_Pad[0].m_Push & 0xF00000) {
            m_StateTimer -= 4;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setNextAfterAttack();
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            if (!(field_0x3ac & SEQ_NEXT)) {
                if (field_0x56c) {
                    setEscapeActBtn();
                }
            } else {
                if (m_StateTimer <= 0) {
                    m_Rno1 = 29;
                    m_Rno2 = 0;
                    m_Rno0 = 1;
                    m_Rno3++;
                    g_CollSolidManage.SetActive(this, 0);
                    ((pl00 *)pPl)->setCatched(this, 0x1D);
                }
                setEscapeActBtn();
                field_0x56c = 0;
            }
        }
    }
}
