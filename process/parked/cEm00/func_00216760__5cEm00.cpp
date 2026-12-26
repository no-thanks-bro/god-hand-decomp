/* 99.6%, one register: in case 3 the turn to the player without its sign is `neg.s $f1, $f0`, ours `neg.s $f1, $f1` (the copy is taken).
   Excluded: ang = -ang, ?:, fabsf, a second variable set before the test, inline functions with f32 and const f32 & (98.4 to 99.6%).
   Next idea: permute.py; the inline function that the other states use for the same test (0x217560, 0x213ea8, 0x224a28). */
void cEm00::func_00216760() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        field_0x17d0 = irand() % 5;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1425] + (u32)m_pData, m_pData[1426] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        motion = m_pData[1427] + (u32)m_pData;
        seq = m_pData[1428] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[1429] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkTime[0] = 3.0f;
        m_Rno2++;
    case 3:
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
        }
        field_0x434 |= 8;
        if (moveMotion(this)) {
            m_Rno2 = 6;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            f32 ang = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *m_pPos, PI);
            f32 angAbs;

            if (ang < 0.0f) {
                angAbs = -ang;
            } else {
                angAbs = ang;
            }
            if (angAbs < PI / 6.0f && capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos) < 1.0f) {
                m_Rno2 = 4;
            }
        }
        break;
    case 4:
        flag = getMotionFlag();
        motion = m_pData[1430] + (u32)m_pData;
        seq = m_pData[1431] + (u32)m_pData;
        setAttack(5, 0, 61, 0, 240);
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this) || (field_0x3ac & SEQ_NEXT)) {
            m_Rno2 = 6;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1393] + (u32)m_pData, m_pData[1394] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
}
