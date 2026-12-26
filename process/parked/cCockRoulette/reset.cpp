/* cCockRoulette::reset(), 210 instructions in both, 61%: one round only. The operations are the same.
   Stuck: `this` gets $s2, needs $s3: the two counters of the loops (shared by all loops here) weigh other than in the game.
   Next idea: the counters of each loop as variables of their own, `for` with `no < 5` outside and the address m_pWork as a local. */
void cCockRoulette::reset() {
    m_Pos = V0001;
    m_Pos.x = 155.0f;
    m_Pos.y = -59.0f;
    u16 i;
    u16 no;
    for (no = 0; no < WORK_NUM; no++) {
        for (i = 0; i < REEL_NUM; i++) {
            m_ReelID[i].resetWork(no);
            m_ReelID[i].restartAnim();
            m_ReelID[i].setAnim(0);
            m_pWork[i][no] = m_ReelID[i].getIDWork(no);
        }
    }
    for (no = 0; no < REEL_NUM - 1; no++) {
        if (no == 1) {
            m_pWork[1][WORK_BASE]->m_Color.rgba = m_pWork[1][WORK_BASE]->m_pParam->m_Color.rgba;
        } else {
            m_pWork[no][WORK_BASE]->m_Color.rgba = 0x50808080;
        }
        m_pWork[no][WORK_SKILL]->m_pTex = m_pTex[no];
        m_pWork[no][WORK_BASE]->m_ScaleX = 0.0f;
        m_pWork[no][WORK_BASE]->m_ScaleY = 0.0f;
        m_pWork[no][WORK_BASE]->m_X += m_Pos.x + (m_pWork[no][WORK_BASE]->m_W * ReelScale[no] - m_pWork[no][WORK_BASE]->m_W) * 0.5f;
        m_pWork[no][WORK_BASE]->m_Y += m_Pos.y + (f32)(no * 32);
        m_pWork[no][WORK_SKILL]->m_ScaleX = 0.0f;
        m_pWork[no][WORK_SKILL]->m_ScaleY = 0.0f;
        m_PosY[no] = m_pWork[no][WORK_BASE]->m_Y;
        m_PosX[no] = m_pWork[no][WORK_BASE]->m_X;
    }
    m_pWork[4][WORK_SKILL]->m_pTex = m_pTex[no];
    m_pWork[4][WORK_BASE]->m_ScaleX = 0.0f;
    m_pWork[4][WORK_BASE]->m_ScaleY = 0.0f;
    m_pWork[4][WORK_SKILL]->m_ScaleX = 0.0f;
    m_pWork[4][WORK_SKILL]->m_ScaleY = 0.0f;
    m_pWork[4][WORK_BASE]->m_X += m_Pos.x - m_pWork[4][WORK_BASE]->m_W * 0.5f;
    m_pWork[4][WORK_BASE]->m_Y = m_pWork[3][WORK_BASE]->m_Y;
    m_PosX[4] = m_pWork[4][WORK_BASE]->m_X;
    m_PosY[4] = m_pWork[4][WORK_BASE]->m_Y;
    m_pWork[4][WORK_BASE]->m_Flag |= 1 << cIDWork::NO_3;
    m_LightColor = m_BaseColor = ID_COLOR_DEFAULT;
    m_Mode = MODE_OPEN;
    m_Step = 0;
    m_ScrollY = 0.0f;
    for (i = 0; i < REEL_NUM; i++) {
        m_ReelID[i].move();
    }
}

