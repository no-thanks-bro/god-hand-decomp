/* without -mvu0-use-vf0-vf15 this text matches, with it 91.5%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cCockRoulette::moveSelect() {
    m_ScrollY *= 0.7f;
    m_Rate *= 0.7f;
    if (m_ScrollY < 1.0f) {
        m_pWork[4][WORK_BASE]->m_Flag |= 1 << cIDWork::NO_3;
    }
    if (Sys.m_Key.m_Push & 0x0003010000000000UL) {
        m_Rate = 1.0f;
        m_ScrollY = 32.0f;
        m_pWork[4][WORK_BASE]->offFlag(1 << cIDWork::NO_3);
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
        setWorkTex(m_pWork[i][WORK_SKILL], getTex(m_pTex, no));
        if (isUsed(m_Used, no)) {
            setRgb(m_pWork[i][WORK_SKILL], 0x303030);
        } else {
            setRgb(m_pWork[i][WORK_SKILL], 0x808080);
        }
        m_pWork[i][WORK_COST]->m_Number = m_Cost[no];
        if (i == getMoveNum(m_ScrollY) + 1) {
            m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x80000000;
        } else {
            m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x50000000;
        }
        m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
        m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
        m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
        m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
        no++;
        no = wrapNo(no, m_SkillNum);
    }
    if (m_Flag & FLAG_CLOSE) {
        m_Mode = MODE_CLOSE;
        m_Step = 0;
        return;
    }
    s16 next = m_Select + 1;
    if (next >= m_SkillNum) {
        next = 0;
    }
    if ((Sys.m_Language == cSys::LANGUAGE_JP ? (Sys.m_Key.m_Push & 0x0000000800000000UL) : (Sys.m_Key.m_Push & 0x0000000A00000000UL)) || (m_Flag & FLAG_DECIDE)) {
        if (!(m_Used[next] & 1)) {
            m_Mode++;
            m_Step = 0;
            m_ReelID[1].restartWorkAnim(m_pWork[1][WORK_LIGHT], 0);
            m_ReelID[1].restartAnim();
            m_pWork[1][WORK_LIGHT]->show();
            m_LightColor = m_BaseColor = ID_COLOR_DEFAULT;
            if (m_ScrollY > 1.0f) {
                m_pWork[4][WORK_BASE]->offFlag(1 << cIDWork::NO_3);
                m_pWork[0][WORK_BASE]->m_ScaleX = 1.0f;
                m_pWork[0][WORK_BASE]->m_ScaleY = 1.0f;
                no = m_Select;
                for (i = 0; i < REEL_NUM; i++) {
                    if (i == 1) {
                        m_pWork[1][WORK_BASE]->m_Color.rgba = m_pWork[1][WORK_BASE]->m_pParam->m_Color.rgba;
                    } else {
                        m_pWork[i][WORK_BASE]->m_Color.rgba = 0x50808080;
                    }
                    m_pWork[i][WORK_BASE]->m_X = m_PosX[i];
                    m_pWork[i][WORK_BASE]->m_Y = m_PosY[i];
                    m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
                    m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
                    setWorkTex(m_pWork[i][WORK_SKILL], getTex(m_pTex, no));
                    if (isUsed(m_Used, no)) {
                        setRgb(m_pWork[i][WORK_SKILL], 0x303030);
                    } else {
                        setRgb(m_pWork[i][WORK_SKILL], 0x808080);
                    }
                    getReelWork(&m_pWork[0][WORK_COST], i)->m_Number = getCost(m_Cost, no);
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
