/* 98.27% with -mvu0-use-vf0-vf15, 578 of 578, only 10 registers: in the loop of `m_LevelOld != m_Level` the running pointer (this + 0x58) gets $s2 and the copy of &m_Id $s1, in the game the other way round.
   The 0.72f has to stay in that loop: with a life of 1 it needs 80 instructions or more in front of the second pass (tools/loops.py); all indices as [0][i * LINE_NUM + n], m_ScaleX written directly and setIdAlpha() give that.
   Excluded: 128 mixtures of [i][n] and [0][i * LINE_NUM + n] in this loop, 81 of setIdAlpha / getIDWork()->setAlpha / getWork() and setIdScale / m_ScaleX.
   Next: tools/lreg.py for the two priorities; one use less of m_Id or one more of the pointer (setDispId of this loop through another form). */
void cR020::titleLevelSel() {
    int i;

    switch (m_Rno2) {
    case 0:
        SetPos_LevelID(m_Level);
        m_Id.setDispFamily(ID_LEVEL, true);
        for (i = 0; i < LEVEL_NUM; i++) {
            if (i == m_Level) {
                setAng(m_LevelAng[i], 0.0f);
            } else {
                setAng(m_LevelAng[i], 0.0f);
            }
            setDispId(m_LevelId[0][i * LINE_NUM + LINE_NORMAL], true);
            setDispId(m_LevelId[0][i * LINE_NUM + LINE_LIGHT], true);
            setDispId(m_LevelId[0][i * LINE_NUM + LINE_MOVE], false);
        }
        m_Timer = 0;
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 1:
        m_LevelOld = m_Level;
        for (i = 0; i < LEVEL_NUM; i++) {
            if (!isHardOpen() && m_Level == LEVEL_HARD) {
                m_LevelAng[i] += 1.0f;
                if (m_LevelAng[i] > 15.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            } else if (m_Level == i) {
                m_LevelAng[i] += 3.5f;
                if (m_LevelAng[i] > 160.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            } else {
                m_LevelAng[i] += 1.0f;
                if (m_LevelAng[i] > 15.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_CURSOR_LEFT) {
            m_Level--;
            if (m_Level < 0) {
                m_Level = LEVEL_NUM - 1;
            }
            Snd.SeCall(SE_BLK_0, 0x161, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & KEY_CURSOR_RIGHT) {
            m_Level++;
            if (m_Level >= LEVEL_NUM) {
                m_Level = 0;
            }
            Snd.SeCall(SE_BLK_0, 0x161, -1, -1, 0, 0);
        } else {
            if (++m_Timer > 3 && (Sys.m_Key.m_Push & KEY_TITLE_DECIDE)) {
                if (!isHardOpen() && m_Level == LEVEL_HARD) {
                    Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
                } else {
                    m_LevelAng[m_Level] = 90.0f;
                    setRno(m_Rno0, m_Rno1, 5, 0);
                }
                break;
            }
            if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
                m_Id.setDispFamily(ID_LEVEL, false);
                setRno(m_Rno0, TITLE_GAME_SEL, 0, 0);
                Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
                break;
            }
        }
        if (m_LevelOld != m_Level) {
            for (i = 0; i < LEVEL_NUM; i++) {
                setDispId(m_LevelId[0][i * LINE_NUM + LINE_NORMAL], false);
                setDispId(m_LevelId[0][i * LINE_NUM + LINE_LIGHT], false);
                setDispId(m_LevelId[0][i * LINE_NUM + LINE_MOVE], true);
                if (i == m_LevelOld) {
                    setIdAlpha(m_LevelId[0][i * LINE_NUM + LINE_MOVE], 80);
                    m_Id.getIDWork(m_LevelId[0][i * LINE_NUM + LINE_MOVE])->m_ScaleX = 1.0f;
                } else {
                    setIdAlpha(m_LevelId[0][i * LINE_NUM + LINE_MOVE], 48);
                    m_Id.getIDWork(m_LevelId[0][i * LINE_NUM + LINE_MOVE])->m_ScaleX = 0.72f;
                }
            }
            if (m_Id.getIDWork(m_LevelId[m_Level][LINE_NORMAL])->m_X < m_Id.getIDWork(m_LevelId[m_LevelOld][LINE_NORMAL])->m_X) {
                m_MoveX = 40.0f;
            } else {
                m_MoveX = -40.0f;
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case 2:
        for (i = 0; i < LEVEL_NUM; i++) {
            if (i != m_LevelOld) {
                m_Id.getIDWork(m_LevelId[0][i * LINE_NUM + LINE_MOVE])->m_X += m_MoveX;
            }
        }
        m_Id.getIDWork(m_LevelId[0][m_LevelOld * LINE_NUM + LINE_MOVE])->m_ScaleX += 0.15f;
        if (m_Id.getIDWork(m_LevelId[0][m_LevelOld * LINE_NUM + LINE_MOVE])->m_ScaleX > 1.2f) {
            SetPos_LevelID(m_Level);
            for (i = 0; i < LEVEL_NUM; i++) {
                if (i == m_Level) {
                    setDispId(m_LevelId[0][i * LINE_NUM + LINE_NORMAL], false);
                    setDispId(m_LevelId[0][i * LINE_NUM + LINE_LIGHT], false);
                    setDispId(m_LevelId[0][i * LINE_NUM + LINE_MOVE], true);
                    setIdScale(m_LevelId[0][i * LINE_NUM + LINE_MOVE], 1.2f);
                } else {
                    setDispId(m_LevelId[0][i * LINE_NUM + LINE_NORMAL], true);
                    setDispId(m_LevelId[0][i * LINE_NUM + LINE_LIGHT], true);
                    setDispId(m_LevelId[0][i * LINE_NUM + LINE_MOVE], false);
                }
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case 3:
        m_Id.getIDWork(m_LevelId[0][m_Level * LINE_NUM + LINE_MOVE])->m_ScaleX -= 0.15f;
        if (m_Id.getIDWork(m_LevelId[0][m_Level * LINE_NUM + LINE_MOVE])->m_ScaleX < 1.0f) {
            setDispId(m_LevelId[0][m_Level * LINE_NUM + LINE_NORMAL], true);
            setDispId(m_LevelId[0][m_Level * LINE_NUM + LINE_LIGHT], true);
            setDispId(m_LevelId[0][m_Level * LINE_NUM + LINE_MOVE], false);
            for (i = 0; i < LEVEL_NUM; i++) {
                setIdScale(m_LevelId[0][i * LINE_NUM + LINE_MOVE], 1.0f);
            }
            setRno(m_Rno0, m_Rno1, 1, 0);
        }
        break;
    case 5:
        if (++m_Timer > 5) {
            setRno(m_Rno0, TITLE_EXIT, 0, 0);
        }
        break;
    }
    if (isHardOpen()) {
        setDispId(11, false);
        setDispId(12, false);
        setDispId(13, false);
    } else {
        setDispId(38, false);
        setDispId(39, false);
        setDispId(40, false);
    }
}


