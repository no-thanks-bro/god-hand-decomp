#include <new>
#include "cSubScrShopMain.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cIDManager.h"
#include "cSkillListManager.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "pad.h"
#include "range.h"
#include "string.h"
#include "Sys.h"
#include "worldLight.h"

/* the texts of the file */
enum {
    TEXT_SELL = 0x2002,         /* "Do you really want to sell this?" */
    TEXT_YES = 0x2003,
    TEXT_NO = 0x2004,
    TEXT_HELP_SKILL = 0x2005,
    TEXT_HELP_COMMAND = 0x2006,
    TEXT_HELP_ITEM = 0x2007,
    TEXT_HELP_BACK = 0x2008,
    TEXT_HELP_SELL = 0x2009,
    TEXT_SET_SKILL = 0x200A,    /* "Set Techniques now?" */
    TEXT_SET_COMMAND = 0x200B   /* "Set Roulette techniques now?" */
};

enum {
    MESS_NONE = 0x2000,
    MESS_ANSWER = 0x2001,
    MESS_KIND = 0x30C6,
    MESS_NO_NAME = 0x30C1,
    MESS_SKILL_NAME = 0x304E,
    MESS_SKILL_HELP = 0x200C,
    MESS_COMMAND_HELP = 0x2085,
    MESS_COMMAND_KIND = 0x20A3
};

/* the pictures of a line */
enum {
    TEX_LINE = 6, /* it can be bought */
    TEX_LINE_DARK = 7
};

/* the places of the cursors in the picture */
static const f32 MenuX[cSubScrShopMain::MENU_NUM] = {19.0f, 148.0f, 278.0f, 407.0f};
static const f32 LineY[cSubScrShopMain::LINE_NUM] = {85.0f, 117.0f, 150.0f, 183.0f, 216.0f, 249.0f};
static const f32 AnswerX[2] = {62.0f, 186.0f};

static int ItemNo = 0; /* only written */

/* GUESS: the names of these three */
static inline bool isCommand(int no) { return no != COMMAND_NO_NUM; }
static inline bool isNeed(int no) { return no != SHOP_ITEM::NEED_NONE; }
/* the player has this step of the item, and the next one has the same name */
static inline bool isNextSame(int no) {
    return CoreSave.getShopItem(ShopItemTbl[no].m_No) == 1 && ShopItemTbl[no + 1].isNeed()
        && ShopItemTbl[no + 1].m_NeedNo == ShopItemTbl[no].m_NeedNo && ShopItemTbl[no + 1].m_NameNo == ShopItemTbl[no].m_NameNo;
}

void cSubScrShopMain::init() {
    cSubScrBase::init();
    m_Cursor = 0;
    m_Cursor2 = 0;
    m_Cursor3 = 0;
    m_Unknown5D = 0;
}

void cSubScrShopMain::open() {
    cSubScrBase::open();
    if (load("idskillshop")) {
        IDSys->pManager->setIDData((eIdData)ID_DATA_SHOP, (u32 *)m_pData);
        m_IdBase.initialize((eIdData)ID_DATA_SHOP, (eIdNo)1);
        m_IdBase.setPackedMessData((eIdData)ID_DATA_SHOP, (eIdNo)3);
        m_ListId.initialize((eIdData)ID_DATA_SHOP, (eIdNo)2);
        m_PowerId.initialize((eIdData)ID_DATA_SHOP, (eIdNo)4);
        m_PowerId.resetAnim();
        m_IdBase.restartAnim();
        m_ListId.restartAnim();
        m_NextId = SUB_SCR_SHOP_MAIN;
    }
    m_IdBase.m_OtType = 0;
    m_PowerId.m_OtType = 6;
    int i;
    for (i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    for (i = 0; i < LIST_NUM; i++) {
        m_pListWork[i] = m_ListId.getIDWork(i);
    }
    switch (getSubScr()->m_ShopNo) {
    case SHOP_BUY:
        m_pWork[WORK_TITLE_SELL]->hide();
        break;
    case SHOP_SELL:
        m_pWork[WORK_TITLE_BUY]->hide();
        break;
    }
    m_pListWork[LIST_ALL]->m_X = m_pListWork[LIST_ALL]->m_pParam->m_X - LIST_MOVE;
    m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
    m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
    m_Menu = 0;
    m_Line = 0;
    m_Top = 0;
    m_Cursor = 0;
    m_Cursor2 = 0;
    m_Cursor3 = 0;
    m_Unknown5D = 0;
    m_pWork[WORK_ANSWER]->m_MessageNo = TEXT_YES;
    m_pWork[WORK_ANSWER + 2]->m_MessageNo = TEXT_NO;
    m_pWork[WORK_ANSWER + 1]->m_MessageNo = TEXT_YES;
    m_pWork[WORK_ANSWER + 3]->m_MessageNo = TEXT_NO;
    m_Answer = 0;
    for (i = 0; i < POWER_NUM; i++) {
        m_PowerTime[i] = 0;
        m_Power[i] = 0;
    }
    m_PowerNo = 0;
    m_pPl = (pl00 *)Getplayer();
    m_pJacket = GetJacket();
    CamManager.setSubScrCamera(0);
    m_pCam = &CamManager.m_SubScrCamera;
    m_PlPos = m_pPl->m_Rot;
    m_pPl->m_Rot = cVec(0.0f, 0.0f, 0.0f);
    cVec pos(*m_pPl->m_pPos);
    m_pCam->m_Target = pos + cVec(-1.42412f, 1.15232f, 1.27033f);
    m_pCam->m_Pos = m_pCam->m_Target + cVec(2.49258f, 0.35f, 6.215f);
    bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_MODEL);
    World_light_work.setSubScrLight();
    m_Bought = 0;
    m_Cursor = 0;
    m_Cursor2 = 0;
    m_Cursor3 = 0;
    m_Unknown5D = 0;
}

void cSubScrShopMain::close() {
    cSubScrBase::close();
    getCockpit()->m_PrintData.resetGold();
    getCockpit()->m_PlBar.initData();
    CamManager.setOldCamera(0);
    m_pPl->m_Rot = m_PlPos;
    m_pPl->SubscreenMode(0);
    World_light_work.resetSubScrLight();
    m_PowerId.release();
    m_ListId.release();
    m_IdBase.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_SHOP);
    release();
}

void cSubScrShopMain::move() {
    int i;
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
    m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
    m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
    bitOff(m_pWork[WORK_HELP]->m_Flag, WORK_NO_JP);
    bitOff(m_pWork[WORK_HELP + 1]->m_Flag, WORK_NO_JP);
    bitOff(m_pWork[WORK_KIND]->m_Flag, WORK_NO_JP);
    bitOff(m_pWork[WORK_KIND_SHADOW]->m_Flag, WORK_NO_JP);
    m_pWork[WORK_ANSWER_CURSOR]->hide();
    m_pWork[WORK_ANSWER]->hide();
    m_pWork[WORK_GOLD]->m_Number = CoreSave.getGold();
    switch (getSubScr()->m_ShopNo) {
    case SHOP_BUY:
        m_pWork[WORK_MENU_SELL]->hide();
        break;
    case SHOP_SELL:
        m_pWork[WORK_MENU_SELL]->show();
        break;
    }
    m_pWork[WORK_PICTURE_BACK]->hide();
    m_pWork[WORK_PICTURE]->hide();
    m_pWork[WORK_PICTURE_REEL]->hide();
    m_pWork[WORK_KIND]->m_MessageNo = MESS_NONE;
    m_pWork[WORK_KIND + 1]->m_MessageNo = MESS_NONE;
    m_pWork[WORK_KIND]->hide();
    m_pWork[WORK_KIND + 1]->hide();
    m_pListWork[LIST_PL]->hide();
    for (i = 0; i < LINE_NUM; i++) {
        m_pListWork[LIST_NEW + i]->hide();
    }
    m_CommandNum = 0;
    for (i = 0; i < SHOP_COMMAND_NUM; i++) {
        if (ShopCommandTbl[i].m_Stage != -1) {
            if (ShopCommandTbl[i].m_Stage < CoreSave.getNextStage()) {
                m_CommandNum++;
            } else if (CoreSave.getClearNum()) {
                m_CommandNum++;
            }
        }
    }
    m_ItemNum = 0;
    for (i = 0; i < SHOP_ITEM_NUM; i++) {
        ItemNo = i;
        if (ShopItemTbl[i].m_No == SHOP_ITEM::NO_NONE) {
            continue;
        }
        int need = ShopItemTbl[i].m_NeedNo;
        if (isNeed(need)) {
            if (ShopItemTbl[i].m_Stage < CoreSave.getNextStage() || CoreSave.getClearNum()) {
                if (CoreSave.getShopItem(need) == 1 && ShopItemTbl[i].m_NameNo != ShopItemTbl[need].m_NameNo
                    && ShopItemTbl[i].m_Difficulty >= CoreSave.getGameDifficulty()) {
                    m_ItemNum++;
                }
            }
        } else {
            if (ShopItemTbl[i].m_Stage < CoreSave.getNextStage() || CoreSave.getClearNum()) {
                m_ItemNum++;
            }
        }
    }
    switch (m_Cursor) {
    case STEP_START:
        m_Cursor = STEP_MENU;
        break;
    case STEP_MENU:
        switch (getSubScr()->m_ShopNo) {
        case SHOP_BUY:
            m_pWork[WORK_MENU_CURSOR]->m_X = MenuX[m_Menu];
            m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 1.0f;
            switch (m_Menu) {
            case MENU_SKILL:
                m_pListWork[LIST_TITLE]->show();
                m_pListWork[LIST_TITLE + 1]->hide();
                m_pListWork[LIST_TITLE + 2]->hide();
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_HELP_SKILL;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_HELP_SKILL;
                break;
            case MENU_COMMAND:
                m_pListWork[LIST_TITLE]->hide();
                m_pListWork[LIST_TITLE + 1]->show();
                m_pListWork[LIST_TITLE + 2]->hide();
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_HELP_COMMAND;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_HELP_COMMAND;
                break;
            case MENU_ITEM:
                m_pListWork[LIST_TITLE]->hide();
                m_pListWork[LIST_TITLE + 1]->hide();
                m_pListWork[LIST_TITLE + 2]->show();
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_HELP_ITEM;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_HELP_ITEM;
                break;
            default:
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_HELP_BACK;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_HELP_BACK;
                m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 0.67f;
                break;
            }
            break;
        case SHOP_SELL:
            switch (m_Menu) {
            case 0:
                m_pListWork[LIST_TITLE]->show();
                m_pListWork[LIST_TITLE + 1]->hide();
                m_pListWork[LIST_TITLE + 2]->hide();
                m_pWork[WORK_MENU_CURSOR]->m_X = MenuX[0];
                m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 1.0f;
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_HELP_SELL;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_HELP_SELL;
                break;
            case 1:
                m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 0.67f;
                m_pWork[WORK_MENU_CURSOR]->m_X = 148.0f;
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_HELP_BACK;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_HELP_BACK;
                break;
            }
            break;
        }
        break;
    case STEP_LIST_IN:
        m_pListWork[LIST_ALL]->m_X += LIST_SPEED;
        if (m_pListWork[LIST_ALL]->m_X > m_pListWork[LIST_ALL]->m_pParam->m_X) {
            m_pListWork[LIST_ALL]->m_X = m_pListWork[LIST_ALL]->m_pParam->m_X;
            switch (m_Menu) {
            case MENU_SKILL:
                m_Cursor = STEP_SKILL;
                break;
            case MENU_COMMAND:
                m_Cursor = STEP_COMMAND;
                break;
            case MENU_ITEM:
                m_Cursor = STEP_ITEM;
                break;
            }
        }
        moveCursor();
        m_Cursor2 = LIST_STEP_START;
        switch (m_Menu) {
        case MENU_SKILL:
            moveSkill();
            break;
        case MENU_COMMAND:
            moveCommand();
            break;
        case MENU_ITEM:
            moveItem();
            break;
        }
        break;
    case STEP_SKILL:
        moveCursor();
        moveSkill();
        break;
    case STEP_COMMAND:
        moveCursor();
        moveCommand();
        break;
    case STEP_ITEM:
        moveCursor();
        moveItem();
        break;
    case STEP_LIST_OUT:
        moveItem();
        moveCommand();
        moveSkill();
        m_pListWork[LIST_ALL]->m_X -= LIST_SPEED;
        if (m_pListWork[LIST_ALL]->m_X < m_pListWork[LIST_ALL]->m_pParam->m_X - LIST_MOVE) {
            m_Cursor2 = LIST_STEP_START;
            m_Cursor = STEP_MENU;
        }
        break;
    case STEP_END:
        m_Cursor = STEP_START;
        m_NextId = SUB_SCR_BACK;
        break;
    }
    m_ListId.move();
    m_IdBase.move();
    m_PowerId.move();
}

void cSubScrShopMain::moveCursor() {
    switch (m_Cursor2) {
    case LIST_STEP_START:
        m_Line = 0;
        m_Top = 0;
        m_pListWork[LIST_CURSOR]->m_Y = LineY[0];
        m_Cursor2 = LIST_STEP_LIST;
        break;
    case LIST_STEP_LIST:
        m_pListWork[LIST_CURSOR]->m_Y = LineY[m_Line];
        break;
    case LIST_STEP_ANSWER:
        m_pWork[WORK_HELP]->m_MessageNo = MESS_ANSWER;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_ANSWER;
        m_pWork[WORK_ANSWER_CURSOR]->show();
        m_pWork[WORK_ANSWER]->show();
        m_pWork[WORK_ANSWER_CURSOR]->m_X = AnswerX[m_Answer];
        break;
    case LIST_STEP_END:
        if (m_Bought) {
            m_Cursor2 = LIST_STEP_EQUIP;
        } else {
            m_Cursor = STEP_LIST_OUT;
        }
        break;
    }
}

void cSubScrShopMain::moveSkill() {
    SKILL_DATA *pData;
    u16 no;
    u16 i;
    m_pPl->m_Rot = cVec(0.0f, 0.0f, 0.0f);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_MODEL);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
    m_pWork[WORK_PICTURE_BACK]->hide();
    m_pWork[WORK_PICTURE]->hide();
    m_pWork[WORK_PICTURE_REEL]->hide();
    m_pListWork[LIST_PL]->show();
    if (m_pPl->m_SeqFlag & 3 & ~m_PlFlagOld) {
        m_PowerTime[m_PowerNo] = POWER_TIME;
        m_Power[m_PowerNo] = pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo];
        m_PowerNo++;
        if (pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo] == 0) {
            m_PowerNo = 0;
        }
    }
    m_PlFlagOld = m_pPl->m_SeqFlag;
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
            m_pWork[WORK_HELP]->m_MessageNo = TEXT_SELL;
            m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_SELL;
            break;
        }
        break;
    case LIST_STEP_EQUIP:
        m_pWork[WORK_HELP]->m_MessageNo = TEXT_SET_SKILL;
        m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_SET_SKILL;
        m_pWork[WORK_ANSWER]->show();
        m_pWork[WORK_ANSWER_CURSOR]->show();
        m_pWork[WORK_ANSWER_CURSOR]->m_X = AnswerX[m_Answer];
        break;
    case LIST_STEP_END:
        if (m_Bought) {
            m_Cursor2 = LIST_STEP_EQUIP;
        } else {
            bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_MODEL);
            bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
            bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
            m_pListWork[LIST_PL]->hide();
            m_pPl->SubscreenMode(1);
        }
        break;
    }
    switch (getSubScr()->m_ShopNo) {
    case SHOP_BUY:
        for (i = 0; i < LINE_NUM; i++) {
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
                    if (!CoreSave.ckClearStage(pData->m_Stage + 1) && pData->m_Stage && !CoreSave.isGameClear()) {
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
                    if (!CoreSave.ckClearStage(pData->m_Stage + 1) && pData->m_Stage && !CoreSave.isGameClear()) {
                        m_pListWork[LIST_NEW + i]->show();
                    } else if (pData->m_Stage == 9 && CoreSave.getClearNum() == 1 && !CoreSave.ckClearStage(1)) {
                        m_pListWork[LIST_NEW + i]->show();
                    }
                }
            }
        }
        break;
    case SHOP_SELL:
        for (no = 0; no < LINE_NUM; no++) {
            m_pListWork[LIST_NO + no]->m_Number = m_Top + no + 1;
            bitOn(m_pListWork[LIST_HAVE + no]->m_Flag, HIDE_NO);
            m_pListWork[LIST_NAME + no]->m_MessageNo = MESS_NO_NAME;
            m_pListWork[LIST_PRICE + no]->m_Number = 0;
            m_pListWork[LIST_NAME + no]->m_TexNo = TEX_LINE_DARK;
            if (no >= g_SkillList.getNum()) {
                m_pListWork[LIST_NO + no]->m_Number = 0;
                continue;
            }
            pData = g_SkillList.GetSaveData(m_Top + no);
            if (pData) {
                int isSet = 0;
                for (u16 j = 0; j < (u16)CoreSave.getComboST(); j++) {
                    if (pData->m_SkillNo == CoreSave.getCombo(COMBO_SQUARE, j)) {
                        isSet = 1;
                    }
                }
                for (u16 j = 0; j < COMBO_NUM; j++) {
                    if (pData->m_SkillNo == CoreSave.getCombo(j + 1, 0)) {
                        isSet = 1;
                    }
                }
                m_pListWork[LIST_NAME + no]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                m_pListWork[LIST_PRICE + no]->m_Number = pData->m_Price / 2;
                if (isSet == 1) {
                    m_pListWork[LIST_NAME + no]->m_TexNo = TEX_LINE_DARK;
                } else {
                    m_pListWork[LIST_NAME + no]->m_TexNo = TEX_LINE;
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
        m_pPl->m_SeqFlag = 0;
    }
    setSkillKind(m_Top + m_Line);
}

void cSubScrShopMain::moveCommand() {
    switch (m_Cursor2) {
    case LIST_STEP_START:
        break;
    case LIST_STEP_LIST:
        if (m_CommandNum) {
            m_pWork[WORK_KIND]->show();
        }
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            bitOn(m_pWork[WORK_HELP]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_HELP + 1]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_KIND]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_KIND_SHADOW]->m_Flag, WORK_NO_JP);
        }
        m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
        break;
    case LIST_STEP_ANSWER:
        if (m_CommandNum) {
            m_pWork[WORK_KIND]->show();
        }
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            bitOn(m_pWork[WORK_KIND]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_KIND_SHADOW]->m_Flag, WORK_NO_JP);
        }
        break;
    case LIST_STEP_EQUIP:
        m_pWork[WORK_HELP]->m_MessageNo = TEXT_SET_COMMAND;
        m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_SET_COMMAND;
        m_pWork[WORK_ANSWER]->show();
        m_pWork[WORK_ANSWER_CURSOR]->show();
        m_pWork[WORK_ANSWER_CURSOR]->m_X = AnswerX[m_Answer];
        break;
    case LIST_STEP_END:
        if (m_Bought) {
            m_Cursor2 = LIST_STEP_EQUIP;
        }
        break;
    }
    m_pWork[WORK_PICTURE_BACK]->show();
    if (m_CommandNum) {
        m_pWork[WORK_PICTURE]->show();
    } else {
        m_pWork[WORK_PICTURE]->hide();
    }
    m_pWork[WORK_PICTURE]->m_TexNo = 3;
    m_pWork[WORK_PICTURE_REEL]->hide();
    s16 no = -1;
    s16 count = 0;
    for (s16 i = 0; i < LINE_NUM; i++) {
        no++;
        m_pListWork[LIST_NO + i]->m_Number = i + m_Top + 1;
        m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
        m_pListWork[LIST_PRICE + i]->m_Number = 0;
        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        m_pListWork[LIST_HAVE + i]->show();
        if (no >= SHOP_COMMAND_NUM) {
            m_pListWork[LIST_NO + i]->m_Number = 0;
            continue;
        }
        if (ShopCommandTbl[no].m_Stage == -1 || (!CoreSave.getClearNum() && ShopCommandTbl[no].m_Stage >= CoreSave.getNextStage())) {
            i--;
            continue;
        }
        count++;
        if (count <= m_Top) {
            i--;
            continue;
        }
        m_LineNo[i] = ShopCommandTbl[no].m_No;
        m_pListWork[LIST_NAME + i]->m_MessageNo = ShopCommandTbl[no].m_NameNo;
        m_pListWork[LIST_PRICE + i]->m_Number = ShopCommandTbl[no].m_Price;
        if (m_Cursor2 == LIST_STEP_LIST && i == m_Line) {
            m_pWork[WORK_HELP]->m_MessageNo = no + MESS_COMMAND_HELP;
            m_pWork[WORK_HELP + 1]->m_MessageNo = no + MESS_COMMAND_HELP;
        }
        if (i == m_Line) {
            if (Sys.m_Language == cSys::LANGUAGE_JP) {
                m_pWork[WORK_KIND]->m_ScaleX = 0.7f;
            } else {
                m_pWork[WORK_KIND]->m_ScaleX = 0.6f;
            }
            m_pWork[WORK_KIND]->m_MessageNo = ShopCommandTbl[no].m_Kind + MESS_COMMAND_KIND;
            m_pWork[WORK_KIND_SHADOW]->m_MessageNo = ShopCommandTbl[no].m_Kind + MESS_COMMAND_KIND;
        }
        if (!CoreSave.ckGodReel((eCommandNo)ShopCommandTbl[no].m_No) && CoreSave.getGold() >= m_pListWork[LIST_PRICE + i]->m_Number) {
            bitOn(m_pListWork[LIST_HAVE + i]->m_Flag, HIDE_NO);
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
            if (!CoreSave.ckClearStage(ShopCommandTbl[no].m_Stage + 1) && ShopCommandTbl[no].m_Stage != -1 && !CoreSave.getClearNum()) {
                m_pListWork[LIST_NEW + i]->show();
            }
        } else if (CoreSave.ckGodReel((eCommandNo)ShopCommandTbl[no].m_No)) {
            m_pListWork[LIST_HAVE + i]->show();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        } else {
            bitOn(m_pListWork[LIST_HAVE + i]->m_Flag, HIDE_NO);
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            if (!CoreSave.ckClearStage(ShopCommandTbl[no].m_Stage + 1) && ShopCommandTbl[no].m_Stage != -1 && !CoreSave.getClearNum()) {
                m_pListWork[LIST_NEW + i]->show();
            }
        }
    }
    count = m_CommandNum;
    if (count < LINE_NUM) {
        count = LINE_NUM;
    }
    m_pListWork[LIST_SLIDER]->m_ScaleY = (f32)LINE_NUM / count;
    m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
        + m_pListWork[LIST_SLIDER]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER]->m_ScaleY) * (m_Top / ((f32)count - LINE_NUM));
}

void cSubScrShopMain::moveItem() {
    if (m_Cursor2 == LIST_STEP_LIST) {
        m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
    }
    m_pWork[WORK_PICTURE_BACK]->show();
    s16 no = -1;
    s16 count = 0;
    int select = 0;
    for (u16 i = 0; i < LINE_NUM; i++) {
        int isNext = 0;
        no++;
        m_pListWork[LIST_NO + i]->m_Number = m_Top + i + 1;
        m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
        m_pListWork[LIST_PRICE + i]->m_Number = 0;
        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        m_pListWork[LIST_HAVE + i]->show();
        if (no >= SHOP_ITEM_NUM) {
            m_pListWork[LIST_NO + i]->m_Number = 0;
            continue;
        }
        if (ShopItemTbl[no].m_No == SHOP_ITEM::NO_NONE) {
            i--;
            continue;
        }
        if (!CoreSave.getClearNum() && ShopItemTbl[no].m_Stage >= CoreSave.getNextStage()) {
            i--;
            continue;
        }
        if (ShopItemTbl[no].m_Difficulty < CoreSave.getGameDifficulty()) {
            i--;
            continue;
        }
        int need = ShopItemTbl[no].m_NeedNo;
        if (isNeed(need)) {
            if (CoreSave.getShopItem(need) != 1) {
                i--;
                continue;
            }
            if (ShopItemTbl[need].m_NameNo == ShopItemTbl[no].m_NameNo) {
                isNext = 1;
            } else {
                isNext = 0;
            }
        }
        if (no - 1 < SHOP_ITEM_NUM && isNextSame(no)) {
            i--;
            continue;
        }
        if (isNext == 1) {
            if (i) {
                i--;
            }
            count--;
        }
        count++;
        if (m_Top >= count) {
            i--;
            continue;
        }
        if (i == m_Line) {
            select = no;
        }
        m_LineNo[i] = no;
        m_pListWork[LIST_NAME + i]->m_MessageNo = ShopItemTbl[no].m_NameNo;
        m_pListWork[LIST_PRICE + i]->m_Number = ShopItemTbl[no].m_Price;
        if (CoreSave.getShopItem(ShopItemTbl[no].m_No) != 1 && CoreSave.getGold() >= m_pListWork[LIST_PRICE + i]->m_Number) {
            bitOn(m_pListWork[LIST_HAVE + i]->m_Flag, HIDE_NO);
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
            if (!CoreSave.ckClearStage(ShopItemTbl[no].m_Stage + 1) && ShopItemTbl[no].m_Stage != -1 && !CoreSave.getClearNum()
                && ShopItemTbl[no].m_NeedNo == SHOP_ITEM::NEED_NONE) {
                m_pListWork[LIST_NEW + i]->show();
            }
        } else if (CoreSave.getShopItem(ShopItemTbl[no].m_No) == 1) {
            m_pListWork[LIST_HAVE + i]->show();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        } else {
            bitOn(m_pListWork[LIST_HAVE + i]->m_Flag, HIDE_NO);
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            if (!CoreSave.ckClearStage(ShopItemTbl[no].m_Stage + 1) && ShopItemTbl[no].m_Stage != -1 && !CoreSave.getClearNum()
                && ShopItemTbl[no].m_NeedNo == SHOP_ITEM::NEED_NONE) {
                m_pListWork[LIST_NEW + i]->show();
            }
        }
        if (m_Cursor2 == LIST_STEP_LIST) {
            m_pWork[WORK_HELP]->m_MessageNo = ShopItemTbl[select].m_HelpNo;
            m_pWork[WORK_HELP + 1]->m_MessageNo = ShopItemTbl[select].m_HelpNo;
        }
    }
    m_pWork[WORK_PICTURE]->show();
    m_pWork[WORK_PICTURE_REEL]->hide();
    switch (ShopItemTbl[select].m_No) {
    case 0:
    case 1:
    case 2:
    case 3:
        m_pWork[WORK_PICTURE]->m_TexNo = 4;
        break;
    case 4:
    case 5:
    case 6:
        m_pWork[WORK_PICTURE]->m_TexNo = 5;
        break;
    case 7:
        m_pWork[WORK_PICTURE]->m_TexNo = 6;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        m_pWork[WORK_PICTURE]->m_TexNo = 7;
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        m_pWork[WORK_PICTURE_REEL]->m_TexNo = 11;
        m_pWork[WORK_PICTURE]->hide();
        m_pWork[WORK_PICTURE_REEL]->show();
        break;
    case 16:
        m_pWork[WORK_PICTURE]->m_TexNo = 12;
        break;
    case 17:
        m_pWork[WORK_PICTURE]->m_TexNo = 13;
        break;
    }
    count = m_ItemNum;
    if (count < LINE_NUM) {
        count = LINE_NUM;
    }
    m_pListWork[LIST_SLIDER]->m_ScaleY = (f32)LINE_NUM / count;
    m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
        + m_pListWork[LIST_SLIDER]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER]->m_ScaleY) * (m_Top / ((f32)count - LINE_NUM));
}

void cSubScrShopMain::trans() {
    if (m_Cursor == STEP_SKILL) {
        for (u16 i = 0; i < POWER_NUM; i++) {
            if (m_PowerTime[i]) {
                m_PowerId.getIDWork(0)->m_Y = m_PowerId.getIDWork(0)->m_pParam->m_Y - i * 26;
                m_PowerId.getIDWork(0)->m_Color.c.a = m_PowerTime[i] / 20.0f * 256.0f;
                m_PowerId.getIDWork(0)->m_Number = m_Power[i];
                m_PowerId.move();
                m_PowerId.trans();
            }
        }
    }
    m_ListId.trans();
    m_IdBase.trans();
}

void cSubScrShopMain::control() {
    switch (m_Cursor) {
    case STEP_START:
        break;
    case STEP_MENU:
        if ((Sys.m_Key.m_Push & KEY_MENU_RIGHT) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Menu++;
        }
        if ((Sys.m_Key.m_Push & KEY_MENU_LEFT) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Menu--;
        }
        switch (getSubScr()->m_ShopNo) {
        case SHOP_BUY:
            m_Menu = LOOP_NO(m_Menu, 0, MENU_NUM - 1);
            break;
        case SHOP_SELL:
            m_Menu = LOOP_NO(m_Menu, 0, 1);
            break;
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            if ((getSubScr()->m_ShopNo == SHOP_BUY && m_Menu != MENU_EXIT) || (getSubScr()->m_ShopNo == SHOP_SELL && m_Menu == 0)) {
                m_Line = 0;
                m_Top = 0;
                m_Cursor = STEP_LIST_IN;
            } else {
                m_Cursor = STEP_END;
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STEP_END;
        }
        break;
    case STEP_SKILL:
        controlSkill();
        break;
    case STEP_COMMAND:
        controlCommand();
        break;
    case STEP_ITEM:
        controlItem();
        break;
    case STEP_END:
        if (Sys.m_Key.m_Onon & KEY_MENU_RIGHT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Answer ^= 1;
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_LEFT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Answer ^= 1;
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_Cursor = STEP_START;
            m_NextId = SUB_SCR_BACK;
        }
        break;
    }
    if (Sys.m_Key.m_Push & KEY_MENU_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        m_Cursor = STEP_END;
    }
}

void cSubScrShopMain::controlList(u32 num) {
    switch (m_Cursor2) {
    case LIST_STEP_LIST:
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line++;
            if (m_Line >= LINE_NUM) {
                m_Line = LINE_NUM - 1;
                m_Top++;
                if ((u32)(m_Top + LINE_NUM) > num) {
                    m_Line = 0;
                    m_Top = 0;
                }
            }
            if ((u32)m_Line >= num) {
                m_Line = 0;
                m_Top = 0;
            }
        } else if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line--;
            if (m_Line < 0) {
                m_Line = 0;
                m_Top--;
                if (m_Top < 0) {
                    m_Line = LINE_NUM - 1;
                    m_Top = num - LINE_NUM;
                }
            }
            if ((u32)m_Line >= num) {
                if (num == 0) {
                    m_Line = 0;
                } else {
                    m_Line = num - 1;
                }
                m_Top = 0;
            }
        } else if (Sys.m_Key.m_Onon & KEY_MENU_RIGHT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Top += LINE_NUM;
            if ((u32)(m_Top + LINE_NUM) > num) {
                if (m_Line != LINE_NUM - 1 && m_Top != num - LINE_NUM) {
                    m_Line = LINE_NUM - 1;
                    m_Top = num - LINE_NUM;
                } else if ((u32)(m_Top + LINE_NUM) > num) {
                    m_Line = 0;
                    m_Top = 0;
                }
            }
            if ((u32)m_Line >= num) {
                m_Line = 0;
                m_Top = 0;
            }
        } else if (Sys.m_Key.m_Onon & KEY_MENU_LEFT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Top -= LINE_NUM;
            if (m_Top < 0) {
                if (m_Line) {
                    m_Line = 0;
                    m_Top = 0;
                } else {
                    m_Line = LINE_NUM - 1;
                    m_Top = num - LINE_NUM;
                }
            }
            if ((u32)m_Line >= num) {
                if (num == 0) {
                    m_Line = 0;
                } else {
                    m_Line = num - 1;
                }
                m_Top = 0;
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_pListWork[LIST_NAME + m_Line]->m_TexNo == TEX_LINE) {
                m_Cursor2 = LIST_STEP_ANSWER;
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_Answer = 0;
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor2 = LIST_STEP_END;
        }
        break;
    case LIST_STEP_ANSWER:
        if (Sys.m_Key.m_Onon & KEY_MENU_RIGHT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Answer ^= 1;
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_LEFT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Answer ^= 1;
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_Cursor2 = LIST_STEP_LIST;
            switch (getSubScr()->m_ShopNo) {
            case SHOP_BUY:
                if (m_Answer == 0) {
                    CoreSave.subGold(m_pListWork[LIST_PRICE + m_Line]->m_Number);
                    switch (m_Menu) {
                    case MENU_SKILL:
                        g_SkillList.AddListSkill(m_pListWork[LIST_NO + m_Line]->m_Number - 1, cSkillListManager::SKILL_NEW);
                        g_SkillList.RenewList(cSkillListManager::LIST_BUY);
                        g_SkillList.DataSort_SortNo();
                        m_Bought |= BOUGHT_SKILL;
                        break;
                    case MENU_COMMAND:
                        if (isCommand(CoreSave.getReelCommand(9))) {
                            m_Bought |= BOUGHT_COMMAND;
                        }
                        CoreSave.setGodReel((eCommandNo)ShopCommandTbl[m_LineNo[m_Line]].m_No);
                        break;
                    case MENU_ITEM:
                        CoreSave.addShopItem(ShopItemTbl[m_LineNo[m_Line]].m_No, 1);
                        switch (ShopItemTbl[m_LineNo[m_Line]].m_No) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            CoreSave.addVitalItem(ShopItemTbl[m_LineNo[m_Line]].m_Num);
                            CoreSave.calcVitalMax();
                            Getplayer()->m_Hp = CoreSave.getVitalMax();
                            break;
                        case 7:
                            CoreSave.addVitalItem(ShopItemTbl[m_LineNo[m_Line]].m_Num);
                            CoreSave.addTensionItem(1);
                            CoreSave.calcVitalMax();
                            Getplayer()->m_Hp = CoreSave.getVitalMax();
                            break;
                        case 8:
                        case 9:
                        case 10:
                        case 11:
                            CoreSave.addTensionItem(ShopItemTbl[m_LineNo[m_Line]].m_Num);
                            break;
                        case 12:
                        case 13:
                        case 14:
                        case 15:
                            CoreSave.addReelItem(ShopItemTbl[m_LineNo[m_Line]].m_Num);
                            break;
                        case 16:
                            CoreSave.addComboST(ShopItemTbl[m_LineNo[m_Line]].m_Num);
                            g_SkillList.AddSkill(PL_SKILL_LOW_KICK_1, cSkillListManager::SKILL_NEW);
                            CoreSave.setCombo(COMBO_SQUARE, 4, PL_SKILL_LOW_KICK_1, 0);
                            break;
                        case 17:
                            CoreSave.addComboST(ShopItemTbl[m_LineNo[m_Line]].m_Num);
                            g_SkillList.AddSkill(PL_SKILL_LEFT_ROUNDHOUSE, cSkillListManager::SKILL_NEW);
                            CoreSave.setCombo(COMBO_SQUARE, 5, PL_SKILL_LEFT_ROUNDHOUSE, 0);
                            break;
                        }
                        break;
                    }
                }
                break;
            case SHOP_SELL:
                if (m_Answer == 0) {
                    CoreSave.addGold(m_pListWork[LIST_PRICE + m_Line]->m_Number, true);
                    if (m_Menu == 0) {
                        g_SkillList.SubListSkill(m_Top + m_Line);
                        g_SkillList.RenewList(cSkillListManager::LIST_SELL);
                        g_SkillList.DataSort_SortNo();
                        if ((u32)(m_Top + LINE_NUM) > g_SkillList.m_Num && m_Top) {
                            m_Top--;
                        }
                        u32 skillNum = g_SkillList.m_Num;
                        if ((u32)m_Line >= skillNum) {
                            m_Line = skillNum - 1;
                            if (m_Line < 0) {
                                m_Line = 0;
                            }
                            m_Top = 0;
                        }
                    }
                }
                break;
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor2 = LIST_STEP_LIST;
        }
        break;
    case LIST_STEP_EQUIP:
        if (Sys.m_Key.m_Push & KEY_MENU_RIGHT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Answer ^= 1;
        }
        if (Sys.m_Key.m_Push & KEY_MENU_LEFT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Answer ^= 1;
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_Bought = 0;
            if (m_Answer == 0) {
                switch (m_Menu) {
                case MENU_SKILL:
                    m_NextId = SUB_SCR_WAZA;
                    m_Cursor = STEP_START;
                    break;
                case MENU_COMMAND:
                    m_NextId = SUB_SCR_GOD_REEL;
                    m_Cursor = STEP_START;
                    break;
                }
            } else {
                m_Cursor2 = LIST_STEP_END;
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Bought = 0;
            if (m_Answer == 0) {
                m_Answer ^= 1;
            } else {
                m_Cursor2 = LIST_STEP_END;
            }
        }
        break;
    }
}

void cSubScrShopMain::controlSkill() {
    controlList(g_SkillList.m_Num);
}

void cSubScrShopMain::controlCommand() {
    controlList(m_CommandNum);
}

void cSubScrShopMain::controlItem() {
    controlList(m_ItemNum);
}

void cSubScrShopMain::setSkillKind(u16 no) {
    u8 num = 0;
    SKILL_DATA *pData = g_SkillList.GetSaveData(no);
    if (!pData) {
        return;
    }
    if (pData->m_Flag & SKILL_DATA::FLAG_KIND_2) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 1;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 1;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][1];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_3) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 2;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 2;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][2];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_4) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 3;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 3;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][3];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_5) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 4;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 4;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][4];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_6) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 5;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 5;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[5][Sys.m_Language];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_7) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 6;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 6;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][6];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_8) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 7;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 7;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][7];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_9) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 8;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 8;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][8];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_10) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 9;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 9;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][9];
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_1) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 0;
        m_pWork[WORK_KIND_SHADOW + num]->m_MessageNo = MESS_KIND + 0;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][0];
        num++;
    }
    if (num) {
        m_pWork[WORK_KIND]->show();
    }
    if (num >= KIND_NUM) {
        m_pWork[WORK_KIND + 1]->show();
    }
}
