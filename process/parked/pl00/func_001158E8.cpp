/* 99%. The numbers of the motion in front of SetEffectParts: the game adds m_pData to seq ($s0) first, then to motion ($s1), but loads motion first.
   Excluded: the order of the statements and of the declarations, int, (u32)m_pData in front, a local for m_pData, an inline function with both.
   The same in func_001158E8 and R1_jump: one form solves both. */
void pl00::func_001158E8() {
    u32 motion;
    u32 seq;
    cVec from;
    cVec to;
    cVec hit;

    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_pPos->x = field_0x660.x;
        m_pPos->z = field_0x660.z;
        m_PosOld = *m_pPos;
        m_Rot.y = field_0x670;
        SetMotion(this, DATA(307), DATA(308), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        m_PlFlag |= 0x80;
        g_CollSolidManage.SetActive(this, 0);
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        field_0x330.z *= 2.0f;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            from = m_PosOld;
            to = *m_pPos;
            from.y += 0.5f;
            if (ChkLine(from, to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                m_pPos->y = hit.y;
                m_Rno2 = 2;
            }
        }
        break;
    case 2:
        motion = DATA(309);
        seq = DATA(310);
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
