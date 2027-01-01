#include <new>
#include "cSubScrWaza.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCoreSave.h"
#include "cIDManager.h"
#include "cSkillListManager.h"
#include "cSnd.h"
#include "gp.h"
#include "moji.h"
#include "packet.h"
#include "pad.h"
#include "range.h"
#include "string.h"
#include "Sys.h"
#include "worldLight.h"

enum {
    MESS_SKILL_NAME = 0x304E,
    MESS_NO_NAME = 0x30C1,
    MESS_USED = 0x30C3,
    MESS_KIND = 0x30C6,
    MESS_NO_KIND = 0x30D0,
    MESS_HELP_SELECT = 0x30F3,
    MESS_HELP_CLEAR = 0x30F4,
    MESS_HELP_CANCEL = 0x30F5,
    MESS_HELP_SET = 0x30F6,
    MESS_LIST = 0x30F9 /* the names of the first three lists */
};

/* the pictures behind a name */
enum {
    TEX_NAME = 2,
    TEX_NAME_DARK = 3,
    TEX_NAME_SET = 13 /* the blow is used already */
};

/* a part of a picture */
struct UV_RECT {
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
};

/* the places of the lines, of the list on each page and of the cursor */
static const s16 LineY[9] = {87, 120, 153, 186, 219, 252, 285, 318, 351};
static const f32 ListX[2] = {175.0f, 10.0f};
/* the three buttons for the blows, with both arrangements */
static const UV_RECT ButtonUv[2][3] = {
    {{0.5f, 0.0f, 0.75f, 0.25f}, {0.25f, 0.0f, 0.5f, 0.25f}, {0.75f, 0.0f, 1.0f, 0.25f}},
    {{0.5f, 0.0f, 0.75f, 0.25f}, {0.25f, 0.0f, 0.5f, 0.25f}, {0.75f, 0.0f, 1.0f, 0.25f}}
};
static const cIDPoint CursorPos[2][cSubScrWaza::COMBO_NUM] = {
    {{11.0f, 30.0f}, {11.0f, 70.0f}, {11.0f, 110.0f}, {11.0f, 150.0f}, {11.0f, 190.0f}, {11.0f, 230.0f}},
    {{195.0f, 30.0f}, {195.0f, 70.0f}, {195.0f, 110.0f}, {195.0f, 150.0f}, {195.0f, 190.0f}, {195.0f, 230.0f}}
};

void cSubScrWaza::init() {
    cSubScrBase::init();
    m_pPl = 0;
}

void cSubScrWaza::open() {
    u16 i = 0;
    cSubScrBase::open();
    if (load("idsubscrwaza")) {
        IDSys->pManager->setIDData((eIdData)ID_DATA_WAZA, (u32 *)m_pData);
        m_IdBase.initialize((eIdData)ID_DATA_WAZA, ID_NO_NONE);
        m_IdBase.resetAnim();
        m_ListId.initialize((eIdData)ID_DATA_WAZA, (eIdNo)1);
        m_ListId.resetAnim();
        m_PowerId.initialize((eIdData)ID_DATA_WAZA, (eIdNo)2);
        m_PowerId.resetAnim();
        m_Cursor = 0;
        m_NextId = SUB_SCR_WAZA;
        m_Cursor2 = 0;
        m_Cursor3 = 0;
        m_Unknown5D = 0;
    }
    for (i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    for (i = 0; i < LIST_NUM; i++) {
        m_pListWork[i] = m_ListId.getIDWork(i);
    }
    m_IdBase.restartAnim();
    m_ListId.restartAnim();
    g_SkillList.SetData();
    m_pListWork[LIST_KIND]->m_MessageNo = MESS_LIST;
    m_Select = 0;
    m_ComboST = CoreSave.getComboST();
    m_pPl = (pl00 *)Getplayer();
    CamManager.setSubScrCamera(0);
    m_pCam = &CamManager.m_SubScrCamera;
    m_PlPos = m_pPl->m_Rot;
    m_pPl->m_Rot = cVec(0.0f, 0.0f, 0.0f);
    cVec pos(*m_pPl->m_pPos);
    m_pCam->m_Target = pos + cVec(-1.74894f, 0.75f, 0.1001f);
    m_pCam->m_Pos = m_pCam->m_Target + cVec(2.49258f, 0.35f, 6.215f);
    World_light_work.setSubScrLight();
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
    bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
    m_pPl->m_OtType = 6;
    m_SkillNo = PL_SKILL_NONE;
    m_ListKind = 0;
    for (i = 0; i < POWER_NUM; i++) {
        m_PowerTime[i] = 0;
        m_Power[i] = 0;
    }
    m_PowerNo = 0;
}

void cSubScrWaza::close() {
    cSubScrBase::close();
    CamManager.setOldCamera(0);
    m_pPl->m_Rot = m_PlPos;
    m_pPl->m_OtType = 10;
    m_pPl->SubscreenMode(0);
    m_PowerId.release();
    m_ListId.release();
    m_IdBase.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_WAZA);
    release();
    World_light_work.resetSubScrLight();
}

void cSubScrWaza::move() {
    SKILL_DATA *pData;
    u16 i;
    m_pWork[WORK_KIND]->m_MessageNo = MESS_NO_KIND;
    m_pWork[WORK_KIND + 1]->m_MessageNo = MESS_NO_KIND;
    m_pWork[WORK_KIND_BACK]->hide();
    m_pWork[WORK_KIND_BACK + 1]->hide();
    for (i = WORK_COMBO_SHOP; i < WORK_KEY_SHOP + KEY_NUM; i++) {
        m_pWork[i]->hide();
    }
    if (m_IsBack & 1) {
        m_Select = SELECT_BACK;
    }
    if (m_Select != SELECT_BACK) {
        m_pWork[WORK_CURSOR]->m_X = CursorPos[m_Page][m_Select].x;
        m_pWork[WORK_CURSOR]->m_Y = CursorPos[m_Page][m_Select].y;
        m_pWork[WORK_CURSOR]->show();
        m_pWork[WORK_BACK]->hide();
    } else {
        m_pWork[WORK_CURSOR]->hide();
        m_pWork[WORK_BACK]->show();
    }
    if (g_SkillList.getNum() > LINE_NUM) {
        m_pListWork[LIST_SLIDER_SIZE]->m_ScaleY = 8.0f / g_SkillList.getNum();
        m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
            + m_pListWork[LIST_SLIDER_SIZE]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER_SIZE]->m_ScaleY) * (m_Top / (g_SkillList.getNum() - 8.0f));
    } else {
        m_pListWork[LIST_SLIDER_SIZE]->m_ScaleY = 1.0f;
        m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y;
    }
    m_pWork[WORK_HELP_CLEAR]->m_MessageNo = MESS_NO_KIND;
    m_pWork[WORK_HELP_CLEAR + 1]->m_MessageNo = MESS_NO_KIND;
    switch (m_Cursor) {
    case STEP_COMBO:
    case STEP_END:
        m_pWork[WORK_HELP]->m_MessageNo = MESS_HELP_SELECT;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_HELP_SELECT;
        m_pWork[WORK_HELP_CANCEL]->m_MessageNo = MESS_HELP_CANCEL;
        m_pWork[WORK_HELP_CANCEL + 1]->m_MessageNo = MESS_HELP_CANCEL;
        if (m_Select >= 4 && m_Page == PAGE_COMBO) {
            m_pWork[WORK_HELP_CLEAR]->m_MessageNo = MESS_HELP_CLEAR;
            m_pWork[WORK_HELP_CLEAR + 1]->m_MessageNo = MESS_HELP_CLEAR;
        }
        break;
    default:
        m_pWork[WORK_HELP]->m_MessageNo = MESS_HELP_SET;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_HELP_SET;
        m_pWork[WORK_HELP_CANCEL]->m_MessageNo = MESS_HELP_CANCEL;
        m_pWork[WORK_HELP_CANCEL + 1]->m_MessageNo = MESS_HELP_CANCEL;
        break;
    }
    for (i = 0; i < COMBO_NUM; i++) {
        if (Sys.m_Language == cSys::LANGUAGE_JP && !bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
            m_pWork[WORK_COMBO_BUTTON + i]->m_U0 = ButtonUv[0][0].u0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V0 = ButtonUv[0][0].v0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_U1 = ButtonUv[0][0].u1;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V1 = ButtonUv[0][0].v1;
        } else {
            m_pWork[WORK_COMBO_BUTTON + i]->m_U0 = ButtonUv[1][0].u0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V0 = ButtonUv[1][0].v0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_U1 = ButtonUv[1][0].u1;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V1 = ButtonUv[1][0].v1;
        }
        if (m_Page == PAGE_COMBO && m_Select >= i) {
            m_pWork[WORK_COMBO + i]->m_TexNo = TEX_NAME;
        } else {
            m_pWork[WORK_COMBO + i]->m_TexNo = TEX_NAME_DARK;
        }
        if (i < CoreSave.getComboMax(COMBO_SQUARE)) {
            pData = g_SkillList.GetData(CoreSave.getCombo(COMBO_SQUARE, i));
            if (!pData) {
                continue;
            }
            m_pWork[WORK_COMBO + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
        } else {
            m_pWork[WORK_COMBO + i]->m_MessageNo = MESS_NO_NAME;
        }
        if (i != COMBO_NUM - 1) {
            if (i < m_ComboST - 1 && (m_Cursor == STEP_COMBO || m_Page == PAGE_COMBO || m_Cursor == STEP_END)) {
                m_pWork[WORK_COMBO_ARROW + i]->show();
            } else {
                m_pWork[WORK_COMBO_ARROW + i]->onFlag(cIDWork::HIDE);
            }
        }
        if (CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(COMBO_SQUARE, i)) == cSkillListManager::SKILL_SHOP) {
            m_pWork[WORK_COMBO_SHOP + i]->show();
        }
    }
    for (i = 0; i < KEY_NUM; i++) {
        int button = 0;
        switch (i) {
        case 0:
            button = 1;
            break;
        case 1:
            button = 2;
            break;
        case 2:
            button = 0;
            break;
        case 3:
            button = 1;
            break;
        case 4:
            button = 2;
            break;
        }
        if (Sys.m_Language == cSys::LANGUAGE_JP && !bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
            m_pWork[WORK_KEY_BUTTON + i]->m_U0 = ButtonUv[0][button].u0;
            m_pWork[WORK_KEY_BUTTON + i]->m_V0 = ButtonUv[0][button].v0;
            m_pWork[WORK_KEY_BUTTON + i]->m_U1 = ButtonUv[0][button].u1;
            m_pWork[WORK_KEY_BUTTON + i]->m_V1 = ButtonUv[0][button].v1;
        } else {
            m_pWork[WORK_KEY_BUTTON + i]->m_U0 = ButtonUv[1][button].u0;
            m_pWork[WORK_KEY_BUTTON + i]->m_V0 = ButtonUv[1][button].v0;
            m_pWork[WORK_KEY_BUTTON + i]->m_U1 = ButtonUv[1][button].u1;
            m_pWork[WORK_KEY_BUTTON + i]->m_V1 = ButtonUv[1][button].v1;
        }
        if (m_Page == PAGE_KEY && m_Select == i) {
            m_pWork[WORK_KEY + i]->m_TexNo = TEX_NAME;
        } else {
            m_pWork[WORK_KEY + i]->m_TexNo = TEX_NAME_DARK;
        }
        pData = g_SkillList.GetData(CoreSave.getCombo(i + 1, 0));
        if (!pData) {
            m_pWork[WORK_KEY + i]->m_MessageNo = MESS_NO_NAME;
        } else {
            m_pWork[WORK_KEY + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
            if (CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(i + 1, 0)) == cSkillListManager::SKILL_SHOP) {
                m_pWork[WORK_KEY_SHOP + i]->show();
            }
        }
    }
    if (m_Cursor == STEP_LIST && m_Page == PAGE_COMBO) {
        bitOff(m_pWork[WORK_PAGE_KEY]->m_Flag, cIDWork::NO_3);
        bitOn(m_pWork[WORK_PAGE_COMBO]->m_Flag, cIDWork::NO_3);
    } else if (m_Cursor == STEP_LIST && m_Page == PAGE_KEY) {
        bitOn(m_pWork[WORK_PAGE_KEY]->m_Flag, cIDWork::NO_3);
        bitOff(m_pWork[WORK_PAGE_COMBO]->m_Flag, cIDWork::NO_3);
    } else {
        bitOff(m_pWork[WORK_PAGE_KEY]->m_Flag, cIDWork::NO_3);
        bitOff(m_pWork[WORK_PAGE_COMBO]->m_Flag, cIDWork::NO_3);
    }
    if (m_Select != SELECT_BACK) {
        m_pWork[WORK_SHOP_HELP]->show();
        if (m_Cursor == STEP_COMBO && m_Page == PAGE_COMBO && CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(COMBO_SQUARE, m_Select)) == cSkillListManager::SKILL_SHOP) {
            m_pWork[WORK_SHOP_HELP]->m_X = m_pWork[WORK_COMBO_SHOP + m_Select]->m_DispX - 1.0f;
            m_pWork[WORK_SHOP_HELP]->m_Y = m_pWork[WORK_COMBO_SHOP + m_Select]->m_DispY - 22.0f;
        } else if (m_Cursor == STEP_COMBO && m_Page == PAGE_KEY && CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(m_Select + 1, 0)) == cSkillListManager::SKILL_SHOP) {
            m_pWork[WORK_SHOP_HELP]->m_X = m_pWork[WORK_KEY_SHOP + m_Select]->m_DispX - 1.0f;
            m_pWork[WORK_SHOP_HELP]->m_Y = m_pWork[WORK_KEY_SHOP + m_Select]->m_DispY - 22.0f;
        } else {
            m_pWork[WORK_SHOP_HELP]->hide();
        }
    } else {
        m_pWork[WORK_SHOP_HELP]->hide();
    }
    switch (m_Cursor) {
    case STEP_COMBO:
        if (m_Select == SELECT_BACK) {
            if (m_pPl->m_Rno2 == 2) {
                m_pPl->SubscreenMode(1);
            }
        } else if (m_Page == PAGE_COMBO) {
            if (CoreSave.getComboMax(COMBO_SQUARE) > m_Select && g_SkillList.GetData(CoreSave.getCombo(COMBO_SQUARE, m_Select))
                && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != CoreSave.getCombo(COMBO_SQUARE, m_Select))) {
                m_pPl->SubscreenMotSet(CoreSave.getCombo(COMBO_SQUARE, m_Select));
                m_SkillNo = CoreSave.getCombo(COMBO_SQUARE, m_Select);
                memset(m_PowerTime, 0, sizeof(m_PowerTime));
                m_PowerNo = 0;
                m_PlFlagOld = 0;
                m_pPl->m_SeqFlag = 0;
            }
        } else {
            if (g_SkillList.GetData(CoreSave.getCombo(m_Select + 1, 0))
                && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != CoreSave.getCombo(m_Select + 1, 0))) {
                m_pPl->SubscreenMotSet(CoreSave.getCombo(m_Select + 1, 0));
                m_SkillNo = CoreSave.getCombo(m_Select + 1, 0);
                memset(m_PowerTime, 0, sizeof(m_PowerTime));
                m_PowerNo = 0;
                m_PlFlagOld = 0;
                m_pPl->m_SeqFlag = 0;
            }
        }
        break;
    case STEP_LIST:
        pData = g_SkillList.GetSaveData(m_Top + m_Line);
        if (pData && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != pData->m_SkillNo)) {
            m_pPl->SubscreenMotSet(pData->m_SkillNo);
            m_SkillNo = pData->m_SkillNo;
            memset(m_PowerTime, 0, sizeof(m_PowerTime));
            m_PowerNo = 0;
            m_PlFlagOld = 0;
            m_pPl->m_SeqFlag = 0;
        }
        break;
    case STEP_END:
        if (m_pPl->m_Rno2 == 2) {
            m_pPl->SubscreenMode(1);
        }
        break;
    }
    if (m_pPl->m_SeqFlag & 3 & ~m_PlFlagOld) {
        m_PowerTime[m_PowerNo] = POWER_TIME;
        m_Power[m_PowerNo] = pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo];
        m_PowerNo++;
        if (pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo] == 0) {
            m_PowerNo = 0;
        }
    }
    m_PlFlagOld = m_pPl->m_SeqFlag;
    for (i = 0; i < POWER_NUM; i++) {
        m_PowerTime[i]--;
        if (m_PowerTime[i] < 0) {
            m_PowerTime[i] = 0;
            m_Power[i] = 0;
        }
    }
    printf(64, 60, 0, 13, "No  :%d", m_PowerNo);
    for (i = 0; i < POWER_NUM; i++) {
        printf(64, i * 20 + 80, 0, 13, "DAME:%d", m_Power[i]);
    }
    if (m_Page == PAGE_COMBO) {
        m_pListWork[LIST_ALL]->m_X = ListX[PAGE_COMBO];
    } else {
        m_pListWork[LIST_ALL]->m_X = ListX[PAGE_KEY];
    }
    m_pListWork[LIST_CURSOR]->m_Y = LineY[m_Line];
    m_pListWork[LIST_SHOP_HELP]->show();
    pData = g_SkillList.GetSaveData(m_Top + m_Line);
    if (pData && m_Cursor == STEP_LIST) {
        if (CoreSave.getSkill((PL_SKILL)pData->m_SkillNo) == cSkillListManager::SKILL_SHOP) {
            m_pListWork[LIST_SHOP_HELP]->m_Y = m_pListWork[LIST_SHOP + m_Line]->m_Y - 23.0f;
        } else {
            m_pListWork[LIST_SHOP_HELP]->hide();
        }
    } else {
        m_pListWork[LIST_SHOP_HELP]->hide();
    }
    for (i = 0; i < LINE_NUM; i++) {
        m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_NAME_DARK;
        m_pListWork[LIST_SHOP + i]->hide();
        m_pListWork[LIST_NEW + i]->hide();
        if (i >= g_SkillList.getNum()) {
            m_pListWork[LIST_NO + i]->m_Number = 0;
        } else {
            pData = g_SkillList.GetSaveData(m_Top + i);
            if (pData) {
                u32 j = 0;
                int isSet = 0;
                m_pListWork[LIST_NO + i]->m_Number = pData->m_SortNo + 1;
                m_pListWork[LIST_NAME + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                for (j = 0; j < CoreSave.getComboMax(COMBO_SQUARE); j++) {
                    if (CoreSave.getCombo(COMBO_SQUARE, j) == pData->m_SkillNo) {
                        isSet = 1;
                        break;
                    }
                }
                if (!isSet) {
                    for (j = 1; j < KEY_NUM + 1; j++) {
                        if (CoreSave.getCombo(j, 0) == pData->m_SkillNo) {
                            isSet = 1;
                            break;
                        }
                    }
                }
                if (isSet == 1) {
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_NAME_SET;
                } else {
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_NAME;
                }
                if (g_SkillList.ckNewData(m_Top + i)) {
                    m_pListWork[LIST_NEW + i]->show();
                }
                if (CoreSave.getSkill((PL_SKILL)pData->m_SkillNo) == cSkillListManager::SKILL_SHOP) {
                    m_pListWork[LIST_SHOP + i]->show();
                } else {
                    m_pListWork[LIST_SHOP + i]->hide();
                }
            }
        }
    }
    m_pWork[WORK_USED]->hide();
    if (m_Cursor == STEP_LIST) {
        int isFound = 0;
        for (u32 j = 0; j < CoreSave.getComboMax(COMBO_SQUARE); j++) {
            pData = g_SkillList.GetSaveData(m_Top + m_Line);
            if (pData && CoreSave.getCombo(COMBO_SQUARE, j) == pData->m_SkillNo) {
                m_pWork[WORK_USED]->show();
                m_pWork[WORK_USED]->m_MessageNo = MESS_USED;
                m_pWork[WORK_USED + 1]->m_MessageNo = MESS_USED;
                m_pWork[WORK_USED_NAME]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                m_pWork[WORK_USED_BUTTON]->show();
                bitOn(m_pWork[WORK_USED_KEY]->m_Flag, WORK_NO_HIDE);
                if (Sys.m_Language == cSys::LANGUAGE_JP && !bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
                    m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[0][0].u0;
                    m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[0][0].v0;
                    m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[0][0].u1;
                    m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[0][0].v1;
                } else {
                    m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[1][0].u0;
                    m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[1][0].v0;
                    m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[1][0].u1;
                    m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[1][0].v1;
                }
                isFound = 1;
                break;
            }
        }
        if (!isFound) {
            for (u32 j = 1; j < KEY_NUM + 1; j++) {
                pData = g_SkillList.GetSaveData(m_Top + m_Line);
                if (pData && CoreSave.getCombo(j, 0) == pData->m_SkillNo) {
                    int button = 0;
                    m_pWork[WORK_USED]->show();
                    m_pWork[WORK_USED]->m_MessageNo = MESS_USED;
                    m_pWork[WORK_USED + 1]->m_MessageNo = MESS_USED;
                    m_pWork[WORK_USED_NAME]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                    m_pWork[WORK_USED_BUTTON]->show();
                    switch (j) {
                    case 1:
                        button = 1;
                        break;
                    case 2:
                        button = 2;
                        break;
                    case 3:
                        button = 0;
                        break;
                    case 4:
                        button = 1;
                        break;
                    case 5:
                        button = 2;
                        break;
                    }
                    if (Sys.m_Language == cSys::LANGUAGE_JP && !bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
                        m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[0][button].u0;
                        m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[0][button].v0;
                        m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[0][button].u1;
                        m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[0][button].v1;
                    } else {
                        m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[1][button].u0;
                        m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[1][button].v0;
                        m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[1][button].u1;
                        m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[1][button].v1;
                    }
                    if (j >= 3) {
                        m_pWork[WORK_USED_KEY]->show();
                    } else {
                        m_pWork[WORK_USED_KEY]->hide();
                    }
                    break;
                }
            }
        }
    }
    switch (m_Cursor) {
    case STEP_COMBO:
        if (m_Page == PAGE_COMBO) {
            if (CoreSave.getComboMax(COMBO_SQUARE) > m_Select) {
                setSkillKind(CoreSave.getCombo(COMBO_SQUARE, m_Select));
            }
        } else {
            setSkillKind(CoreSave.getCombo(m_Select + 1, 0));
        }
        break;
    case STEP_LIST:
        pData = g_SkillList.GetSaveData(m_Top + m_Line);
        if (pData) {
            setSkillKind(pData->m_SkillNo);
        }
        break;
    }
    m_IdBase.move();
    m_ListId.move();
    m_PowerId.move();
}

void cSubScrWaza::trans() {
    for (u16 i = 0; i < POWER_NUM; i++) {
        if (m_PowerTime[i]) {
            m_PowerId.getIDWork(0)->m_Y = m_PowerId.getIDWork(0)->m_pParam->m_Y - i * 26;
            m_PowerId.getIDWork(0)->m_Color.c.a = m_PowerTime[i] / 20.0f * 256.0f;
            m_PowerId.getIDWork(0)->m_Number = m_Power[i];
            m_PowerId.move();
            m_PowerId.trans();
        }
    }
    if (m_Cursor == STEP_LIST) {
        m_ListId.trans();
    }
    m_IdBase.trans();
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    cVec from;
    cVec to;
    from = cVec(-1.0f, -1.0f, 0.0f);
    to = cVec(513.0f, 448.0f, 0.0f);
    u32 *pTex = getIDManager()->getTexAddr((eIdData)ID_DATA_WAZA, 3);
    pos[0].set(from.x, from.y, 0.0f, 1.0f);
    pos[1].set(to.x, from.y, 0.0f, 1.0f);
    pos[2].set(from.x, to.y, 0.0f, 1.0f);
    pos[3].set(to.x, to.y, 0.0f, 1.0f);
    info.m_Uv[0] = 0.0f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 1.0f;
    info.m_Uv[3] = 0.875f;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, ID_COLOR_DEFAULT, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, OT_TYPE_0, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
}

void cSubScrWaza::control() {
    SKILL_DATA *pData;
    switch (m_Cursor) {
    case STEP_COMBO:
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select++;
        } else if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select--;
        } else if (Sys.m_Key.m_Push & (KEY_MENU_LEFT | KEY_MENU_RIGHT)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Page ^= 1;
        }
        if (m_Page == PAGE_COMBO) {
            if (m_Select < SELECT_BACK) {
                if (CoreSave.getComboMax(COMBO_SQUARE) < m_ComboST) {
                    m_Select = CoreSave.getComboMax(COMBO_SQUARE);
                } else {
                    m_Select = m_ComboST - 1;
                }
            } else if (m_Select > m_ComboST - 1 || m_Select > CoreSave.getComboMax(COMBO_SQUARE)) {
                m_Select = SELECT_BACK;
            }
        } else {
            if (m_Select < SELECT_BACK) {
                m_Select = KEY_NUM - 1;
            } else if (m_Select > KEY_NUM - 1) {
                m_Select = SELECT_BACK;
            }
        }
        if ((Sys.m_Key.m_Push & KEY_MENU_CLEAR) && m_Select >= 4 && m_Page == PAGE_COMBO) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            switch (m_Select) {
            case 4:
                CoreSave.setComboMax(COMBO_SQUARE, 4);
                break;
            case 5:
                if (CoreSave.getComboMax(COMBO_SQUARE) != 4) {
                    CoreSave.setComboMax(COMBO_SQUARE, 5);
                }
                break;
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Select != SELECT_BACK) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                int skill;
                if (m_Page == PAGE_KEY) {
                    skill = CoreSave.getCombo(m_Select + 1, 0);
                } else {
                    skill = CoreSave.getCombo(COMBO_SQUARE, m_Select);
                }
                u32 i;
                for (i = 0; i < g_SkillList.getNum(); i++) {
                    pData = g_SkillList.GetSaveData(i);
                    if (!pData || skill == pData->m_SkillNo) {
                        break;
                    }
                }
                if (i < g_SkillList.getNum()) {
                    if ((int)i >= LINE_NUM) {
                        m_Top = i - (LINE_NUM - 1);
                        m_Line = i - m_Top;
                    } else if (i) {
                        m_Line = i;
                        m_Top = 0;
                    } else {
                        m_Line = 0;
                        m_Top = 0;
                    }
                } else {
                    m_Line = 0;
                    m_Top = 0;
                }
                m_Cursor = STEP_LIST;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_NextId = SUB_SCR_BACK;
                m_Cursor = STEP_END;
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_NextId = SUB_SCR_BACK;
            m_Cursor = STEP_END;
        }
        break;
    case STEP_LIST:
        if (Sys.m_Key.m_Push & (KEY_MENU_NEXT | KEY_MENU_PREV)) {
            if (Sys.m_Key.m_Push & KEY_MENU_NEXT) {
                m_ListKind++;
            } else {
                m_ListKind--;
            }
            m_ListKind = LOOP_NO(m_ListKind, 0, LIST_KIND_NUM - 1);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            switch (m_ListKind) {
            case 0:
                g_SkillList.RenewList(cSkillListManager::LIST_HAVE);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_LIST;
                m_pListWork[LIST_KIND]->m_ScaleX = m_pListWork[LIST_KIND]->m_pParam->m_ScaleX;
                break;
            case 1:
                g_SkillList.RenewList(cSkillListManager::LIST_PUNCH);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_LIST + 1;
                m_pListWork[LIST_KIND]->m_ScaleX = m_pListWork[LIST_KIND]->m_pParam->m_ScaleX;
                break;
            case 2:
                g_SkillList.RenewList(cSkillListManager::LIST_KICK);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_LIST + 2;
                m_pListWork[LIST_KIND]->m_ScaleX = m_pListWork[LIST_KIND]->m_pParam->m_ScaleX;
                break;
            case 3:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_1);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][0];
                break;
            case 4:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_2);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND + 1;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][1];
                break;
            case 5:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_3);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND + 2;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][2];
                break;
            case 6:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_4);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND + 3;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][3];
                break;
            case 7:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_7);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND + 6;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][6];
                break;
            case 8:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_8);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND + 7;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][7];
                break;
            case 9:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_9);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND + 8;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][8];
                break;
            case 10:
                g_SkillList.RenewList(cSkillListManager::LIST_KIND_10);
                m_pListWork[LIST_KIND]->m_MessageNo = MESS_KIND + 9;
                m_pListWork[LIST_KIND]->m_ScaleX = SubScrItemScale[Sys.m_Language][9];
                break;
            }
            g_SkillList.DataSort_SortNo();
            m_Line = 0;
            m_Top = 0;
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line++;
            if (m_Line >= LINE_NUM || m_Line >= g_SkillList.getNum()) {
                m_Line = LINE_NUM - 1;
                m_Top++;
                if (m_Top + LINE_NUM > g_SkillList.getNum()) {
                    m_Line = 0;
                    m_Top = 0;
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line--;
            if (m_Line < 0) {
                m_Line = 0;
                m_Top--;
                if (m_Top < 0) {
                    m_Line = LINE_NUM - 1;
                    m_Top = g_SkillList.getNum() - LINE_NUM;
                    if (m_Line >= g_SkillList.getNum()) {
                        m_Line = g_SkillList.getNum() - 1;
                    }
                    if (m_Top < 0) {
                        m_Top = 0;
                    }
                    if (m_Line < 0) {
                        m_Line = 0;
                    }
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_RIGHT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Top += LINE_NUM;
            if (m_Top + LINE_NUM > g_SkillList.getNum() && m_Line != g_SkillList.getNum() - 1 && m_Line != LINE_NUM - 1
                && m_Top - LINE_NUM != g_SkillList.getNum()) {
                m_Line = LINE_NUM - 1;
                m_Top = g_SkillList.getNum() - LINE_NUM;
                if (m_Line >= g_SkillList.getNum()) {
                    m_Line = g_SkillList.getNum() - 1;
                } else if (g_SkillList.getNum() <= LINE_NUM) {
                    m_Line = 0;
                }
                if (m_Top < 0) {
                    m_Top = 0;
                }
            } else if (m_Top + LINE_NUM >= g_SkillList.getNum()) {
                m_Line = 0;
                m_Top = 0;
            }
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_LEFT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Top -= LINE_NUM;
            if (m_Top < 0) {
                if (m_Line) {
                    m_Line = 0;
                    m_Top = 0;
                } else {
                    m_Line = LINE_NUM - 1;
                    m_Top = g_SkillList.getNum() - LINE_NUM;
                    if (m_Line >= g_SkillList.getNum()) {
                        m_Line = g_SkillList.getNum() - 1;
                    }
                    if (m_Top < 0) {
                        m_Top = 0;
                    }
                    if (m_Line < 0) {
                        m_Line = 0;
                    }
                }
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Page == PAGE_COMBO && CoreSave.getComboMax(COMBO_SQUARE) <= m_Select && m_pListWork[LIST_NAME + m_Line]->m_TexNo == TEX_NAME_SET) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
                break;
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            if (m_pListWork[LIST_NAME + m_Line]->m_TexNo == TEX_NAME_SET) {
                int isFound = 0;
                for (u32 i = 0; i < CoreSave.getComboMax(COMBO_SQUARE); i++) {
                    pData = g_SkillList.GetSaveData(m_Top + m_Line);
                    if (!pData) {
                        break;
                    }
                    if (CoreSave.getCombo(COMBO_SQUARE, i) == pData->m_SkillNo) {
                        if (m_Page == PAGE_COMBO) {
                            CoreSave.setCombo(COMBO_SQUARE, i, (PL_SKILL)CoreSave.getCombo(COMBO_SQUARE, m_Select), 0);
                        } else {
                            CoreSave.setCombo(COMBO_SQUARE, i, (PL_SKILL)CoreSave.getCombo(m_Select + 1, 0), 0);
                        }
                        isFound = 1;
                        break;
                    }
                }
                if (!isFound) {
                    for (u32 i = 1; i < KEY_NUM + 1; i++) {
                        pData = g_SkillList.GetSaveData(m_Top + m_Line);
                        if (!pData) {
                            break;
                        }
                        if (CoreSave.getCombo(i, 0) == pData->m_SkillNo) {
                            if (m_Page == PAGE_COMBO) {
                                CoreSave.setCombo(i, 0, (PL_SKILL)CoreSave.getCombo(COMBO_SQUARE, m_Select), 0);
                            } else {
                                CoreSave.setCombo(i, 0, (PL_SKILL)CoreSave.getCombo(m_Select + 1, 0), 0);
                            }
                            break;
                        }
                    }
                }
            }
            if (m_Page == PAGE_COMBO) {
                pData = g_SkillList.GetSaveData(m_Top + m_Line);
                if (!pData) {
                    break;
                }
                if (CoreSave.getComboMax(COMBO_SQUARE) <= m_Select) {
                    CoreSave.setComboMax(COMBO_SQUARE, m_Select + 1);
                }
                CoreSave.setCombo(COMBO_SQUARE, m_Select, (PL_SKILL)pData->m_SkillNo, 0);
                m_Select++;
                if (m_Select > m_ComboST - 1) {
                    m_Select = 0;
                    m_Cursor = STEP_COMBO;
                }
            } else {
                pData = g_SkillList.GetSaveData(m_Top + m_Line);
                if (!pData) {
                    break;
                }
                CoreSave.setCombo(m_Select + 1, 0, (PL_SKILL)pData->m_SkillNo, 0);
                m_Cursor = STEP_COMBO;
            }
            g_SkillList.dropNewData(m_Top + m_Line);
        }
        if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STEP_COMBO;
        }
        break;
    }
    if (Sys.m_Key.m_Push & KEY_MENU_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        setNext();
        m_Cursor = STEP_END;
    }
}

void cSubScrWaza::setNext() {
    switch (m_Mode) {
    case MODE_MENU:
        m_NextId = SUB_SCR_NONE;
        break;
    case MODE_SHOP:
        m_NextId = SUB_SCR_BACK;
        break;
    }
}

void cSubScrWaza::setSkillKind(u16 skill) {
    u8 num = 0;
    SKILL_DATA *pData = g_SkillList.GetData(skill);
    if (!pData) {
        return;
    }
    if (pData->m_Flag & SKILL_DATA::FLAG_KIND_2) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 1;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][1];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_3) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 2;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][2];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_4) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 3;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][3];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_5) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 4;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][4];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_6) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 5;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][5];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_7) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 6;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][6];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_8) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 7;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][7];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_9) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 8;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][8];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_10) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 9;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][9];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_1) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 0;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][0];
        m_pWork[WORK_KIND_BACK + num]->show();
    }
}
