/* 99.3%: one register. In STATE_COMMAND, KEY_MENU_UP, behind the first line: the 5 of `m_Line = LINE_NUM - 1` gets $v1, needs $a0
   (in the game it still lives when the sign of m_LineTop is made in $v1). Excluded: both orders of the two stores, the test inside the
   assignment, a local for m_LineTop, m_LineTop -= 6 in two steps, m_LineTop from m_Line, m_Line = 0 before or behind m_LineTop--.
   Next: another type of m_Line / m_CommandNum in an expression, an inline function for the end of the list. */
void cSubScrGodReel::control() {
    switch (m_Cursor) {
    case STATE_PLACE:
        if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Row--;
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Row++;
        }
        if ((Sys.m_Key.m_Onon & (KEY_MENU_LEFT | KEY_MENU_RIGHT)) && m_Row != ROW_BACK) {
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Column ^= 1;
        }
        m_Row = LOOP_NO(m_Row, ROW_BACK, ROW_NUM - 1);
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
            if (m_Row != ROW_BACK) {
                m_Cursor = STATE_COMMAND;
            } else {
                back();
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            back();
        }
        break;
    case STATE_COMMAND:
        if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line--;
            if (m_Line < 0) {
                m_Line = 0;
                m_LineTop--;
                if (m_LineTop < 0) {
                    m_LineTop = m_CommandNum - LINE_NUM;
                    m_Line = LINE_NUM - 1;
                    if (m_LineTop < 0) {
                        m_LineTop = 0;
                    }
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line++;
            if (m_Line >= LINE_NUM) {
                m_Line = LINE_NUM - 1;
                m_LineTop++;
                if (m_LineTop + LINE_NUM - 1 >= m_CommandNum) {
                    m_Line = 0;
                    m_LineTop = 0;
                }
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_pWork[WORK_LINE + m_Line]->m_TexNo == TEX_COMMAND) {
                Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
                CoreSave.setReelCommand(m_Row + m_Column * ROW_NUM, CommandTable[m_Command[m_Line + m_LineTop]]);
            } else {
                Snd.SeCall(SE_BLK_0, SE_NO_BEEP, -1, -1, 0, 0);
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STATE_PLACE;
        }
        break;
    }
    if (Sys.m_Key.m_Push & KEY_MENU_START) {
        Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
        m_NextId = SUB_SCR_NONE;
    }
}

