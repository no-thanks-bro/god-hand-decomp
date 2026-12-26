/* 96.4%: only registers. The game passes the CoreSave of ckMenuFlag from $s2, where the two ckClearStage have it, ours makes it again from $s6; so commandNum gets $s1, needs $s5, and i gets $s2, needs $s3.
   Without effect: one condition, continue, an inline around ckMenuFlag, a pointer to CoreSave, one i for both loops.
   Next idea: the loop over the photos is an inline function or uses a pointer into the table */
void cSubScrMenu::move() {
    m_pWork[WORK_CURSOR]->m_Y = CursorY[m_Cursor];
    for (u16 i = 0; i < ITEM_NUM; i++) {
        m_pWork[i]->hide();
    }
    m_pWork[m_Cursor]->show();
    m_pWork[WORK_GOLD]->m_Number = CoreSave.getGold();
    m_pWork[WORK_HELP]->m_MessageNo = m_Cursor + 0x2000;
    m_pWork[WORK_HELP + 1]->m_MessageNo = m_Cursor + 0x2000;
    WorldTime.getGlobalHMS((u32 *)&m_pWork[WORK_HOUR]->m_Number, (u32 *)&m_pWork[WORK_MINUTE]->m_Number, (u32 *)&m_pWork[WORK_SECOND]->m_Number);
    if (m_pWork[WORK_HOUR]->m_Number > 100) {
        m_pWork[WORK_HOUR]->m_Number = 99;
        m_pWork[WORK_MINUTE]->m_Number = 59;
        m_pWork[WORK_SECOND]->m_Number = 59;
    }
    int commandNum = 0;
    for (u32 i = 0; i < COMMAND_NO_NUM; i++) {
        if (CoreSave.ckGodReel((eCommandNo)i)) {
            commandNum++;
        }
    }
    m_pWork[WORK_COMMAND_NUM]->m_Number = commandNum - 2;
    m_pWork[WORK_COMMAND_MAX]->m_Number = COMMAND_NO_NUM - 2;
    m_pWork[WORK_KILL_NUM]->m_Number = CoreSave.getKillEmNum(1);
    m_pWork[WORK_KILL_NUM + 1]->m_Number = CoreSave.getKillEmNum(2);
    m_pWork[WORK_KILL_NUM + 2]->m_Number = CoreSave.getKillEmNum(3);
    m_pWork[WORK_KILL_NUM + 3]->m_Number = CoreSave.getKillEmNum(5);
    u32 num = CoreSave.getKillEmNum(1) + CoreSave.getKillEmNum(2) + CoreSave.getKillEmNum(3) + CoreSave.getKillEmNum(5);
    int num1 = CoreSave.getKillEmNum(1);
    int num2 = CoreSave.getKillEmNum(2);
    int num3 = CoreSave.getKillEmNum(3);
    int numLast = CoreSave.getKillEmNum(5);
    u32 rate = (u32)((num1 + num2 * 2.0f + num3 * 3.0f + numLast * 5.0f) / num * 10.0f);
    m_pWork[WORK_KILL_RATE]->m_Number = rate;
    m_pWork[WORK_SKILL_NUM]->m_Number = D_005FEC58.m_Num;
    m_pWork[WORK_SKILL_MAX]->m_Number = PL_SKILL_NUM;
    u32 hour;
    u32 minute;
    u32 second;
    m_PhotoNum = 0;
    WorldTime.getStageHMS(&hour, &minute, &second);
    m_pWork[WORK_PHOTO_GROUP]->show();
    m_pWork[WORK_PHOTO_NEW]->hide();
    for (u32 i = 0; i < PHOTO_NUM; i++) {
        if (CoreSave.ckClearStage(PhotoTable[i].stage - 1) || PhotoTable[i].stage == 1) {
            if (CoreSave.ckClearStage(PhotoTable[i].stage) || minute >= PhotoTable[i].minute || hour) {
                m_PhotoNum++;
                if (!CoreSave.ckMenuFlag(i)) {
                    m_pWork[WORK_PHOTO_NEW]->show();
                }
            }
        }
    }
    if (m_PhotoNum == 0) {
        m_pWork[WORK_PHOTO_GROUP]->hide();
    }
    if (m_PhotoNo == 0 || m_PhotoShown == 0) {
        m_pWork[WORK_PHOTO]->hide();
    } else {
        m_pWork[WORK_PHOTO]->show();
    }
    if (m_PhotoNo != m_PhotoShown || m_Cursor2) {
        switch (m_Cursor2) {
        case STEP_START:
            m_PhotoFlag |= PHOTO_CHANGE;
            m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0;
            m_Cursor2++;
        case STEP_FADE_OUT:
            m_pWork[WORK_PHOTO_FADE]->m_Color.c.a += 0x30;
            m_pWork[WORK_PHOTO_FADE]->show();
            if (m_PhotoNo == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            if (m_pWork[WORK_PHOTO_FADE]->m_Color.c.a > 0x80) {
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0x80;
                m_Cursor2++;
            }
            m_pWork[WORK_PHOTO_FADE2]->m_Color.c.a =
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a / 128.0f * 64.0f + m_pWork[WORK_PHOTO_FADE2]->m_pParam->m_Color.c.a;
            break;
        case STEP_WAIT:
            m_pWork[WORK_PHOTO]->hide();
            if (m_PhotoNo == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            if (m_PhotoWait == 0) {
                m_Cursor2++;
            }
            break;
        case STEP_LOAD:
            m_PhotoFlag |= PHOTO_LOAD;
            m_IdBase.restartWorkAnim(m_pWork[WORK_PHOTO_GROUP], 0);
            if (m_PhotoNo) {
                if (m_PhotoShown == 0) {
                    m_pWork[WORK_PHOTO]->show();
                }
                loadPhoto(PhotoTable[m_PhotoNo - 1].path);
                m_pWork[WORK_PHOTO]->m_pTex = m_pPhoto;
            }
            m_Cursor2++;
        case STEP_FADE_IN:
            m_pWork[WORK_PHOTO_FADE]->show();
            if (m_PhotoShown == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            if (m_pWork[WORK_PHOTO_FADE]->m_Color.c.a - 0x20 < 0) {
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0;
                m_Cursor2++;
            } else {
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a -= 0x20;
            }
            m_pWork[WORK_PHOTO_FADE2]->m_Color.c.a =
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a / 128.0f * 64.0f + m_pWork[WORK_PHOTO_FADE2]->m_pParam->m_Color.c.a;
            break;
        case STEP_END:
            if (m_PhotoShown == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            m_pWork[WORK_PHOTO_FADE]->hide();
            CoreSave.setMenuFlag(m_PhotoNo);
            m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0;
            m_Cursor2 = STEP_START;
            m_PhotoShown = m_PhotoNo;
            m_PhotoFlag &= ~(PHOTO_CHANGE | PHOTO_LOAD);
            break;
        }
        if (m_PhotoNo == m_PhotoShown && m_PhotoNo == 0) {
            m_pWork[WORK_PHOTO]->hide();
        }
    }
    m_PhotoWait--;
    if (m_PhotoWait < 0) {
        m_PhotoWait = 0;
    }
    m_pWork[WORK_PHOTO_NO]->m_Number = m_PhotoNo;
    m_pWork[WORK_PHOTO_NAME]->m_MessageNo = m_PhotoNo + 0x2005;
    m_pWork[WORK_PHOTO_DIAL]->m_Rot = m_PhotoNo / (m_PhotoNum + 1.0f) * 6.287f;
    moveParts();
    m_IdBase.move();
}
