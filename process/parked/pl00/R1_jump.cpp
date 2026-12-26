/* 99%. The numbers of the motion in front of SetEffectParts: the game adds m_pData to seq ($s0) first, then to motion ($s1), but loads motion first.
   Excluded: the order of the statements and of the declarations, int, (u32)m_pData in front, a local for m_pData, an inline function with both.
   The same in func_001158E8 and R1_jump: one form solves both. */
void pl00::R1_jump() {
    u32 motion;
    u32 seq;
    cVec from;
    cVec to;
    cVec hit;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_Rot.y = field_0x670;
        SetMotion(this, DATA(556), DATA(557), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        m_PlFlag |= 0x2080;
        g_CollSolidManage.SetActive(this, 0);
        field_0x434 |= 8;
        if (moveMotion(this)) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            from = *m_pPos;
            to = *m_pPos;
            from.y += 0.5f;
            to.y -= 1.0f;
            if (ChkLine(from, to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                m_pPos->y = hit.y;
                m_Rno2 = 2;
                m_PlFlag &= ~0x80;
                m_PlFlag &= ~0x2000;
                g_CollSolidManage.SetActive(this, 1);
                field_0x3ac &= ~4;
            }
        }
        if (field_0x3ac & SEQ_ATTACK1) {
            m_Hp = 0;
            Snd.DieDemoStart();
            setVib(2);
        }
        return;
    case 2:
        motion = DATA(564);
        seq = DATA(565);
        SetEffectParts(eEffDataType_0, (eEffId)0x2D, this, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1);
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}
