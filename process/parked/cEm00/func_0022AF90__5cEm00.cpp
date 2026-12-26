/* 99.17%, two registers: `neg.s $f1, $f1`, the game has `neg.s $f1, $f0` in absF. Tried: ternary, two returns, else first, by reference, locals. Next: the inline function of another state with the same test. */
inline f32 absF(f32 a) {
    f32 ret;

    if (a < 0.0f) {
        ret = -a;
    } else {
        ret = a;
    }
    return ret;
}

void cEm00::func_0022AF90() {
    u16 flag;
    f32 ang;
    f32 diff;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_Flag |= 2;
        m_Flag &= ~0x8000;
        flag = getMotionFlag();
        SetMotion(this, m_pData[830] + (u32)m_pData, m_pData[831] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        m_Rot.y += Turn_dest_dir(m_Rot.y, Adjust_theta(Turn_dest(*m_pPos, field_0x1670, *Getplayer()->m_pPos, PI / 6.0f) + field_0x1670), m_MotionSpeed * (PI / 16.0f));
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (Getplayer()->m_Hp <= 0 || g_EmManage.CkPlCatched()) {
            return;
        }
        if (m_TgtDistSq > 9.0f && m_TgtDistSq < 400.0f && field_0x1714 <= 0.0f) {
            ang = absF(Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI));
            if (ang < PI / 12.0f) {
                m_Rno2++;
            }
        }
        if (m_TgtDistSq < 25.0f) {
            diff = absF(m_pPos->y - Getplayer()->m_pPos->y);
            if (diff < 0.5f) {
                setNextAfterAttack();
            }
        }
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[879] + (u32)m_pData, m_pData[880] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_WorkI[0] = 100;
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_BLOW1) {
            if (field_0x17c3) {
                createBomb(1);
            } else {
                createBomb(0);
            }
        }
        if (field_0x3ac & SEQ_BLOW2) {
            throwBomb(0);
            throwBomb(1);
        }
        break;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}
