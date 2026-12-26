/* cCockRoulette::moveSelect(), 492 of 494 instructions, 64%: one round only, all of the content is there.
   Stuck: the stack frame has 0xA0 bytes, needs 0xB0: three addresses are kept there (0($sp): m_pTex, 4($sp): m_pWork[0][1], 8($sp): m_pTex again);
   `1 << NO_3` is a mask in a register here, in the game `lw; li -9; and` (another form of the flag, as an inline function of cIDWork).
   Next idea: the mask first, then the address of m_pTex as a value of its own for each of the two loops. */
void cCockRoulette::moveSelect() {
    m_ScrollY *= 0.7f;
    m_Rate *= 0.7f;
    if (m_ScrollY < 1.0f) {
        m_pWork[4][WORK_BASE]->m_Flag |= 1 << cIDWork::NO_3;
    }
    if (Sys.m_Key.m_Push & 0x0003010000000000UL) {
        m_Rate = 1.0f;
        m_ScrollY = 32.0f;
        m_pWork[4][WORK_BASE]->m_Flag &= ~(1 << cIDWork::NO_3);
        m_Select++;
        if (m_Select >= m_SkillNum) {
            m_Select = 0;
        }
    }
    s16 no;
    s16 i;
    if (m_ScrollY > 1.0f) {
        m_pWork[0][WORK_BASE]->m_X = (m_PosX[4] - m_PosX[0]) * (1.0f - m_Rate) + m_PosX[0];
        m_pWork[0][WORK_BASE]->m_ScaleX = ReelScale[0] * m_Rate;
        m_pWork[0][WORK_BASE]->m_ScaleY = ReelScale[0] * m_Rate;
        no = m_Select - 1;
        if (no < 0) {
            no = m_SkillNum - 1;
        }
    } else {
        m_pWork[0][WORK_BASE]->m_X = m_PosX[0];
        m_pWork[0][WORK_BASE]->m_ScaleX = ReelScale[0];
        m_pWork[0][WORK_BASE]->m_ScaleY = ReelScale[0];
        no = m_Select;
    }
    m_pWork[4][WORK_BASE]->m_X = (m_PosX[3] - m_PosX[4]) * (1.0f - m_Rate) + m_PosX[4];
    m_pWork[4][WORK_BASE]->m_ScaleX = ReelScale[3] * (1.0f - m_Rate);
    m_pWork[4][WORK_BASE]->m_ScaleY = ReelScale[3] * (1.0f - m_Rate);
    for (i = 0; i < REEL_NUM; i++) {
        if (i != 0 && i != 4 && m_ScrollY > 1.0f) {
            m_pWork[i][WORK_BASE]->m_X = (m_PosX[i - 1] - m_PosX[i]) * (1.0f - m_Rate) + m_PosX[i];
            m_pWork[i][WORK_BASE]->m_Y = m_PosY[i - 1] + m_ScrollY;
            m_pWork[i][WORK_BASE]->m_ScaleX = (ReelScale[i - 1] - ReelScale[i]) * (1.0f - m_Rate) + ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = (ReelScale[i - 1] - ReelScale[i]) * (1.0f - m_Rate) + ReelScale[i];
        } else if (i != 0 && i != 4) {
            m_pWork[i][WORK_BASE]->m_X = m_PosX[i];
            m_pWork[i][WORK_BASE]->m_Y = m_PosY[i];
            m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
        }
        m_pWork[i][WORK_SKILL]->m_pTex = m_pTex[no];
        if (m_Used[no] & 1) {
            m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x303030;
        } else {
            m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x808080;
        }
        m_pWork[i][WORK_COST]->m_Number = m_Cost[no];
        if (i == (m_ScrollY > 1.0f ? 1 : 0) + 1) {
            m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x80000000;
        } else {
            m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x50000000;
        }
        m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
        m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
        m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
        m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
        no++;
        if (no >= m_SkillNum) {
            no = 0;
        }
    }
    if (m_Flag & FLAG_CLOSE) {
        m_Mode = MODE_CLOSE;
        m_Step = 0;
        return;
    }
    no = m_Select + 1;
    if (no >= m_SkillNum) {
        no = 0;
    }
    if ((Sys.m_Key.m_Push & (Sys.m_Language == cSys::LANGUAGE_JP ? 0x0000000800000000UL : 0x0000000A00000000UL)) || (m_Flag & FLAG_DECIDE)) {
        if (!(m_Used[no] & 1)) {
            m_Mode++;
            m_Step = 0;
            m_ReelID[1].restartWorkAnim(m_pWork[1][WORK_LIGHT], 0);
            m_ReelID[1].restartAnim();
            m_pWork[1][WORK_LIGHT]->show();
            m_BaseColor = m_LightColor = ID_COLOR_DEFAULT;
            if (m_ScrollY > 1.0f) {
                m_pWork[4][WORK_BASE]->m_Flag &= ~(1 << cIDWork::NO_3);
                m_pWork[0][WORK_BASE]->m_ScaleX = 1.0f;
                m_pWork[0][WORK_BASE]->m_ScaleY = 1.0f;
                no = m_Select;
                for (i = 0; i < REEL_NUM; i++) {
                    if (i != 1) {
                        m_pWork[i][WORK_BASE]->m_Color.rgba = 0x50808080;
                    } else {
                        m_pWork[1][WORK_BASE]->m_Color.rgba = m_pWork[1][WORK_BASE]->m_pParam->m_Color.rgba;
                    }
                    m_pWork[i][WORK_BASE]->m_X = m_PosX[i];
                    m_pWork[i][WORK_BASE]->m_Y = m_PosY[i];
                    m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
                    m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
                    m_pWork[i][WORK_SKILL]->m_pTex = m_pTex[no];
                    if (m_Used[no] & 1) {
                        m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x303030;
                    } else {
                        m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x808080;
                    }
                    m_pWork[i][WORK_COST]->m_Number = m_Cost[no];
                    m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
                    m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
                    m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
                    m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
                    no++;
                    if (no >= m_SkillNum) {
                        no = 0;
                    }
                }
            }
            m_pWork[1][WORK_SKILL]->m_U0 = SkillUv[1][0];
            m_pWork[1][WORK_SKILL]->m_V0 = SkillUv[1][1];
            m_pWork[1][WORK_SKILL]->m_U1 = SkillUv[1][2];
            m_pWork[1][WORK_SKILL]->m_V1 = SkillUv[1][3];
            m_Rate = 1.0f;
            for (i = 0; i < REEL_NUM; i++) {
                m_ReelID[i].move();
            }
        }
    }
}

