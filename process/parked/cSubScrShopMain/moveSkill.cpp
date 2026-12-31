/* 98.53%: every instruction is right, only stack places are exchanged (10 rows). The game has &m_pListWork (first loop) at 0x14, i + LIST_NAME of the second
   loop at 0x18, of the first loop at 0x1C and &m_PowerTime at 0x20; ours 0x1C, 0x14, 0x20, 0x18.
   They are the places of the hash table of gcse (tools/gcse.py): now 746 instructions, table 375, i of the first loop r420, of the second r655.
   The numbers here are those with an i in each loop (98.09%). Better since: the i of the second loop declared at the top of the function, the one of the first in its loop.
   Not better: the first loop's i at the top, two names, one i for both (83%). The permuter (5 minutes) found nothing beyond this.
   The game's order needs a table of 369 (734 to 737 instructions) with r420 at 349 or lower, or of 379 (754 to 757) with r420 at 543 or higher, or of 389 (774 to 777) with r420 at 553 or higher.
   Measured: a bitOnTop / bitOffTop written out: -10 numbers, +0 instructions; hide() as bitOn(flag, 27): +3 numbers; a helper for the help text (two stores): +5 instructions, but
   other code; getNum() / m_Num, getSubScr() / SubScr: nothing. Next: helpers in front of the loops that give more numbers and few instructions
   31 December 2026: the option -mvu0-use-vf0-vf15 changes nothing here. move() of this class was solved by code written in both arms, `if (A) { n++; } else if (B) { n++; }` for `if (A || B) { n++; }`
   (4 instructions more in front of gcse). The same kind is wanted here: 8 to 11 or 28 to 31 instructions more that are joined later (now 746 with the i as in this version).
   Measured: hide() for bitOn(.., HIDE_NO) 92.6%; the two tests for the mark "new" as one `||` 729 instructions, 91.0%; the block at the end (SubscreenMotSet) in two arms 790, 96.9%;
   DataSort_SortNo() in each case 751, 96.9%; without effect: the place of `if (pData)`, `continue` or else, --x in the test, int j. */
/* Nearest way (calculated): both counters at the top, that of the second loop declared first (r118, r119; 98.09%), and 754 to 757 (+8 to +11) or 734 to 737 (-9 to -12) instructions in front of gcse:
   table 379 or 369, then the order is the game's: &m_pListWork, i2 + 5, i1 + 5, &m_PowerTime. With an i in each loop it needs +113 to +145 register numbers in front of the first loop, no form comes near.
   Measured, no change of code and number: hide() / show() as setHide(), setFlag(), onFlag(), bitOn(), bitOff() (up to +28 numbers); int, bool, u8, s16 for isSet; the test for "new" as an inline function
   gives 735 to 743, but 91%. */
void cSubScrShopMain::moveSkill() {
    SKILL_DATA *pData;
    u16 i;
    m_pPl->m_Rot = cVec(0.0f, 0.0f, 0.0f);
    bitOffTop(&Sys.m_StopFlag2, 8);
    bitOffTop(&Sys.m_StopFlag2, 0);
    bitOffTop(&Sys.m_StopFlag2, 10);
    m_pWork[WORK_PICTURE_BACK]->hide();
    m_pWork[WORK_PICTURE]->hide();
    m_pWork[WORK_PICTURE_REEL]->hide();
    m_pListWork[LIST_PL]->show();
    if (m_pPl->field_0x3ac & 3 & ~m_PlFlagOld) {
        m_PowerTime[m_PowerNo] = POWER_TIME;
        m_Power[m_PowerNo] = pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo];
        m_PowerNo++;
        if (pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo] == 0) {
            m_PowerNo = 0;
        }
    }
    m_PlFlagOld = m_pPl->field_0x3ac;
    for (u32 j = 0; j < POWER_NUM; j++) {
        m_PowerTime[j]--;
        if (m_PowerTime[j] < 0) {
            m_PowerTime[j] = 0;
            m_Power[j] = 0;
        }
    }
    switch (m_Cursor2) {
    case LIST_STEP_START:
        switch (getSubScr()->m_ShopNo) {
        case SHOP_BUY:
            g_SkillList.RenewList(cSkillListManager::LIST_BUY);
            break;
        case SHOP_SELL:
            g_SkillList.RenewList(cSkillListManager::LIST_SELL);
            break;
        }
        g_SkillList.DataSort_SortNo();
        break;
    case LIST_STEP_LIST:
        pData = g_SkillList.GetSaveData(m_Top + m_Line);
        if (pData) {
            if (g_SkillList.getNum()) {
                m_pWork[WORK_HELP]->m_MessageNo = pData->m_SkillNo + MESS_SKILL_HELP;
                m_pWork[WORK_HELP + 1]->m_MessageNo = pData->m_SkillNo + MESS_SKILL_HELP;
            } else {
                m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
                m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
            }
        }
        break;
    case LIST_STEP_ANSWER:
        switch (getSubScr()->m_ShopNo) {
        case SHOP_BUY:
            m_pWork[WORK_HELP]->m_MessageNo = MESS_ANSWER;
            m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_ANSWER;
            break;
        case SHOP_SELL:
            m_pWork[WORK_HELP]->m_MessageNo = 0x2002;
            m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2002;
            break;
        }
        break;
    case LIST_STEP_EQUIP:
        m_pWork[WORK_HELP]->m_MessageNo = 0x200A;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x200A;
        m_pWork[WORK_ANSWER]->show();
        m_pWork[WORK_ANSWER_CURSOR]->show();
        m_pWork[WORK_ANSWER_CURSOR]->m_X = AnswerX[m_Answer];
        break;
    case LIST_STEP_END:
        if (m_Bought) {
            m_Cursor2 = LIST_STEP_EQUIP;
        } else {
            bitOnTop(&Sys.m_StopFlag2, 8);
            bitOnTop(&Sys.m_StopFlag2, 0);
            bitOnTop(&Sys.m_StopFlag2, 10);
            m_pListWork[LIST_PL]->hide();
            m_pPl->SubscreenMode(1);
        }
        break;
    }
    switch (getSubScr()->m_ShopNo) {
    case SHOP_BUY:
        for (u16 i = 0; i < LINE_NUM; i++) {
            m_pListWork[LIST_NO + i]->m_Number = m_Top + i + 1;
            m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
            m_pListWork[LIST_PRICE + i]->m_Number = 0;
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            m_pListWork[LIST_HAVE + i]->show();
            if (i >= g_SkillList.getNum()) {
                m_pListWork[LIST_NO + i]->m_Number = 0;
                continue;
            }
            pData = g_SkillList.GetSaveData(m_Top + i);
            if (pData) {
                m_pListWork[LIST_NAME + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                m_pListWork[LIST_PRICE + i]->m_Number = pData->m_Price;
                if (g_SkillList.ckData(m_Top + i) == -1 && CoreSave.getGold() >= m_pListWork[LIST_PRICE + i]->m_Number) {
                    bitOn(m_pListWork[LIST_HAVE + i]->m_Flag, HIDE_NO);
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
                    if (!CoreSave.ckClearStage(pData->m_Stage + 1) && pData->m_Stage && !CoreSave.getClearNum()) {
                        m_pListWork[LIST_NEW + i]->show();
                    } else if (pData->m_Stage == 9 && CoreSave.getClearNum() == 1 && !CoreSave.ckClearStage(1)) {
                        m_pListWork[LIST_NEW + i]->show();
                    }
                } else if (g_SkillList.ckData(m_Top + i) != -1) {
                    m_pListWork[LIST_HAVE + i]->show();
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
                } else {
                    bitOn(m_pListWork[LIST_HAVE + i]->m_Flag, HIDE_NO);
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
                    if (!CoreSave.ckClearStage(pData->m_Stage + 1) && pData->m_Stage && !CoreSave.getClearNum()) {
                        m_pListWork[LIST_NEW + i]->show();
                    } else if (pData->m_Stage == 9 && CoreSave.getClearNum() == 1 && !CoreSave.ckClearStage(1)) {
                        m_pListWork[LIST_NEW + i]->show();
                    }
                }
            }
        }
        break;
    case SHOP_SELL:
        for (i = 0; i < LINE_NUM; i++) {
            m_pListWork[LIST_NO + i]->m_Number = m_Top + i + 1;
            bitOn(m_pListWork[LIST_HAVE + i]->m_Flag, HIDE_NO);
            m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
            m_pListWork[LIST_PRICE + i]->m_Number = 0;
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            if (i >= g_SkillList.getNum()) {
                m_pListWork[LIST_NO + i]->m_Number = 0;
                continue;
            }
            pData = g_SkillList.GetSaveData(m_Top + i);
            if (pData) {
                int isSet = 0;
                for (u16 j = 0; j < (u16)CoreSave.getComboST(); j++) {
                    if (pData->m_SkillNo == CoreSave.getCombo(0, j)) {
                        isSet = 1;
                    }
                }
                for (u16 j = 0; j < 6; j++) {
                    if (pData->m_SkillNo == CoreSave.getCombo(j + 1, 0)) {
                        isSet = 1;
                    }
                }
                m_pListWork[LIST_NAME + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                m_pListWork[LIST_PRICE + i]->m_Number = pData->m_Price / 2;
                if (isSet == 1) {
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
                } else {
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
                }
            }
        }
        break;
    }
    u32 num = g_SkillList.getNum();
    if (num < LINE_NUM) {
        num = LINE_NUM;
    }
    m_pListWork[LIST_SLIDER]->m_ScaleY = (f32)LINE_NUM / num;
    m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
        + m_pListWork[LIST_SLIDER]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER]->m_ScaleY) * (m_Top / ((f32)num - LINE_NUM));
    if (g_SkillList.GetSaveData(m_Top + m_Line) && m_Cursor2 != LIST_STEP_END
        && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != g_SkillList.GetSaveData(m_Top + m_Line)->m_SkillNo) && g_SkillList.getNum()) {
        m_pPl->SubscreenMotSet(g_SkillList.GetSaveData(m_Top + m_Line)->m_SkillNo);
        m_SkillNo = g_SkillList.GetSaveData(m_Top + m_Line)->m_SkillNo;
        memset(m_PowerTime, 0, sizeof(m_PowerTime));
        m_PowerNo = 0;
        m_PlFlagOld = 0;
        m_pPl->field_0x3ac = 0;
    }
    setSkillKind(m_Top + m_Line);
}
