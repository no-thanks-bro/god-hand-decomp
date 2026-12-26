/* 96.88%, 255 of 256 instructions. Needs math.h and turn.h. One place is left: fabsf(dir.y) < 1.5f in HIDE_SEARCH.
   The game has `lwc1; abs.s; lui; mtc1; nop; c.lt.s`, ours puts abs.s behind mtc1 (`lwc1; lui; mtc1; abs.s; c.lt.s`): the scheduler moves it.
   Excluded: a local for the result (in the function, in the case), 1.5f > .., !(.. >= ..), an inline with fabsf, `x < 0 ? -x : x`,
   a comparison by reference, __builtin_fabs. Next: other places of the game with abs.s in front of the constant, then the common form of all. */
void cOm5d::R1_hide() {
    cVec dir = *getPos();
    dir -= *Getplayer()->getPos();
    switch (m_Rno2) {
    case HIDE_INIT:
        m_Rno2 = HIDE_SEARCH;
        m_Rno3 = 0;
    case HIDE_SEARCH:
        if (fabsf(dir.y) < 1.5f && dir.x * dir.x + dir.z * dir.z < 25.0f) {
            if (m_WaitType == WAIT_TYPE_NONE) {
                f32 rnd = fRand0_1();
                if (rnd <= 0.33f) {
                    m_WaitType = WAIT_TYPE_NO;
                } else if (rnd <= 0.66f) {
                    m_WaitType = WAIT_TYPE_SHORT;
                } else {
                    m_WaitType = WAIT_TYPE_LONG;
                }
                switch (m_WaitType) {
                case WAIT_TYPE_NONE:
                case WAIT_TYPE_NO:
                    m_Wait = 0;
                    break;
                case WAIT_TYPE_SHORT:
                    m_Wait = 150;
                    break;
                case WAIT_TYPE_LONG:
                    m_Wait = 300;
                    break;
                }
            }
            m_Rno2 = HIDE_WAIT;
            m_Rno3 = 0;
        }
        break;
    case HIDE_WAIT:
        if (m_Wait <= 0) {
            m_Sub.initMove1_pos(this, 0, 80, cVec(0.0f, 2.4f, 0.0f), 0.2f, 0.0f);
            m_Sub.setVibration(0, 5, 0.0f, 2.0f, 4.0f);
            if (m_pDamageTake) {
                m_pDamageTake->SetDamageCollActive(true);
            }
            SetEffect(eEffDataType_0, (eEffId)0x4A, this, 0, -1, (cObj *)0xFFFFFFFF);
            m_Timer = 30;
            m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
            bitOff(m_OmFlag, OM_FLAG_NO_TARGET);
            m_IsUp = 1;
            m_Rot.y += Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI);
            m_Rot.y = Adjust_theta(m_Rot.y);
            m_MoveSe = Snd.SeCall(SE_BLK_0, 0x106, *this, 0, 0, 0, 0);
            m_ShakeAng = getRot()->z;
            m_Rno2 = HIDE_RISE;
            m_Rno3 = 0;
        } else if (dir.magnitudeSq() >= 25.0f) {
            m_Rno2 = HIDE_SEARCH;
            m_Rno3 = 0;
        }
        m_Wait--;
        break;
    case HIDE_RISE:
        if (m_Timer > 0) {
            if (--m_Timer == 0) {
                SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            }
        } else {
            moveMotion(this);
        }
        if (!m_Sub.move()) {
            if (m_MoveSe) {
                Snd.SeStop((eSndId)m_MoveSe);
                m_MoveSe = 0;
            }
            m_Rno2 = HIDE_END;
            m_Rno3 = 0;
        }
        break;
    case HIDE_END:
        m_Wait = 600;
        m_Rno1 = R1_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
}

