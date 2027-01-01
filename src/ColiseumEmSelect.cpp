#include <new>
#include "ColiseumEmSelect.h"
#include "cCoreSave.h"
#include "cDvd.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cIDManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "classFADE.h"
#include "memory.h"
#include "pad.h"
#include "Sys.h"

COLISEUM_ENTRY g_ColiseumEntry[ColiseumEmSelect::ENTRY_NUM] = {
    { 1, 0x40, 1, 2, 2, 3, 0, 1000, -1, 100, -1, 30.0f, 0, 0, 32 },
    { 2, 0x4F, 1, 2, 2, 4, 0, 1000, -1, 100, -1, 30.0f, 0, 0, 32 },
    { 3, 0x41, 1, 2, 2, 3, 0, 1000, -1, 100, -1, 30.0f, 0, 0, 32 },
    { 4, 0x4F, 1, 2, 2, 5, 60, 1500, -1, 100, -1, 30.0f, 0, 0, 22 },
    { 5, 0x42, 1, 2, 2, 2, 0, 2000, -1, 30, -1, 30.0f, 0, 0, 32 },
    { 6, 0x4F, 1, 2, 3, 2, 0, 3000, -1, 100, -1, 30.0f, 2, 2, 12 },
    { 7, 0x40, 2, 3, 2, 3, 50, 2000, -1, 100, -1, 30.0f, 0, 0, 22 },
    { 8, 0x41, 2, 3, 2, 3, 0, 1500, -1, 50, -1, 30.0f, 0, 0, 32 },
    { 9, 0x4F, 2, 3, 2, 3, 0, 1500, -1, 100, -1, 30.0f, 0, 0, 32 },
    { 10, 0x4F, 2, 3, 2, 8, 85, 2000, -1, 100, -1, 0.0f, 0, 0, 22 },
    { 11, 0x42, 2, 3, 3, 2, 0, 2000, -1, 100, -1, 30.0f, 1, 1, 32 },
    { 12, 0x4F, 2, 2, 3, 3, 0, 3000, -1, 100, -1, 30.0f, 2, 2, 14 },
    { 13, 0x40, 3, 4, 2, 3, 0, 1500, -1, 100, -1, 30.0f, 1, 1, 32 },
    { 14, 0x4F, 3, 4, 3, 8, 165, 2500, -1, 100, -1, 0.0f, 0, 0, 22 },
    { 15, 0x41, 3, 4, 5, 3, 15, 2500, -1, 1, -1, 0.0f, 0, 0, 22 },
    { 16, 0x42, 3, 4, 2, 6, 0, 4000, -1, 100, -1, 30.0f, 2, 2, 32 },
    { 17, 0x4F, 3, 4, 2, 50, 120, 3500, -1, 50, -1, 0.0f, 0, 0, 29 },
    { 18, 0x4F, 3, 3, 3, 1, 0, 4000, -1, 100, -1, 30.0f, 1, 1, 15 },
    { 19, 0x4F, 3, 3, 2, 5, 0, 4500, -1, 100, -1, 30.0f, 2, 2, 16 },
    { 20, 0x40, 4, 5, 3, 3, 0, 3500, -1, 100, -1, 30.0f, 0, 0, 4 },
    { 21, 0x4F, 4, 5, 2, 2, 0, 2500, -1, 50, -1, 30.0f, 0, 0, 4 },
    { 22, 0x4F, 4, 5, 2, 8, 90, 2500, -1, 100, -1, 30.0f, 0, 0, 4 },
    { 23, 0x4F, 4, 5, 2, 3, 0, 2000, -1, 100, -1, 30.0f, 0, 0, 32 },
    { 24, 0x41, 4, 5, 3, 1, 0, 3500, -1, 100, -1, 30.0f, 0, 0, 3 },
    { 25, 0x4F, 4, 4, 3, 1, 0, 4000, -1, 100, -1, 30.0f, 1, 1, 19 },
    { 26, 0x42, 5, 6, 2, 3, 0, 2500, -1, 100, -1, 20.0f, 1, 1, 32 },
    { 27, 0x4F, 5, 6, 2, 8, 120, 3000, -1, 100, -1, 20.0f, 0, 0, 22 },
    { 28, 0x40, 5, 6, 2, 3, 105, 3000, -1, 100, -1, 20.0f, 0, 0, 22 },
    { 29, 0x41, 5, 6, 3, 1, 0, 3500, -1, 1, -1, 20.0f, 0, 0, 3 },
    { 30, 0x4F, 5, 5, 3, 3, 0, 5000, -1, 100, -1, 50.0f, 2, 2, 20 },
    { 31, 0x42, 6, 7, 2, 2, 0, 4000, -1, 100, -1, 30.0f, 1, 1, 38 },
    { 32, 0x42, 6, 7, 2, 3, 60, 3000, -1, 100, -1, 20.0f, 1, 1, 22 },
    { 33, 0x41, 6, 7, 3, 1, 0, 10000, -1, 100, -1, 20.0f, 1, 1, 47 },
    { 34, 0x4F, 6, 6, 3, 5, 0, 5000, -1, 100, -1, 30.0f, 2, 2, 16 },
    { 35, 0x4F, 7, 8, 3, 4, 60, 4000, -1, 100, -1, 20.0f, 1, 1, 22 },
    { 36, 0x42, 7, 8, 3, 8, 85, 3500, -1, 100, -1, 0.0f, 0, 0, 22 },
    { 37, 0x40, 7, 8, 3, 2, 50, 4000, -1, 100, -1, 20.0f, 1, 1, 28 },
    { 38, 0x4F, 7, 7, 3, 1, 0, 5000, -1, 100, -1, 20.0f, 1, 1, 30 },
    { 39, 0x4F, 7, 7, 3, 1, 0, 15000, -1, 100, -1, 50.0f, 2, 2, 28 },
    { 40, 0x42, 7, 5, 2, 30, 0, 20000, -1, 100, -1, 100.0f, 3, 3, 26 },
    { 41, 0x40, 0, 8, 2, 3, 0, 10000, -1, 100, -1, 30.0f, 2, 2, 48 },
    { 42, 0x41, 0, 8, 5, 4, 0, 10000, -1, 100, -1, 30.0f, 2, 2, 1 },
    { 43, 0x4F, 0, 8, 5, 1, 0, 10000, -1, 100, -1, 20.0f, 2, 2, 15 },
    { 44, 0x4F, 0, 1, 5, 1, 0, 10000, -1, 100, -1, 20.0f, 2, 2, 13 },
    { 45, 0x4F, 0, 2, 5, 1, 0, 11000, -1, 100, -1, 20.0f, 2, 2, 13 },
    { 46, 0x4F, 0, 3, 5, 1, 0, 12000, -1, 100, -1, 20.0f, 2, 2, 17 },
    { 47, 0x4E, 0, 5, 5, 1, 0, 13000, -1, 100, -1, 20.0f, 3, 3, 21 },
    { 48, 0x4E, 0, 6, 5, 1, 0, 14000, -1, 100, -1, 20.0f, 3, 3, 23 },
    { 49, 0x4E, 0, 7, 5, 1, 0, 15000, -1, 100, -1, 20.0f, 3, 3, 24 },
    { 50, 0x4F, 0, 8, 5, 1, 0, 50000, -1, 100, -1, 20.0f, 4, 4, 44 },
    { 51, 0x4F, 0, 8, 5, 1, 0, 99999, -1, 100, -1, 20.0f, 5, 5, 45 }
};

static void (ColiseumEmSelect::*MoveTbl[])() = {
    &ColiseumEmSelect::MoveSelect,
    &ColiseumEmSelect::MoveCancel,
    &ColiseumEmSelect::MoveStart
};

ColiseumEmSelect::ColiseumEmSelect() : m_Flag(0) {
}

void ColiseumEmSelect::Initialize() {
    char path[64];
    m_Flag = 0;
    int no = g_CasinoWork.getEntryNo();
    int top = g_CasinoWork.getEntryTop();
    m_No = no;
    m_Top = top;
    m_Line = no - top;
    m_Entry = g_ColiseumEntry[no];
    IDManager->getLocalFileName(path, "idcolosseum", -1);
    Dvd.CheckWait(Dvd.ReadAlloc(path, &m_pFile, RoomHeap, DVD_ID_NONE, 0, 0, 0));
    IDSys->pManager->setIDData(ID_DATA_COLISEUM, (u32 *)m_pFile);
    m_Id.Initialize();
    m_Id.SetGold(CoreSave.getGold());
    m_Id.InitDisp();
    SetLine(0, &g_ColiseumEntry[m_Top], 1);
    SetLine(1, &g_ColiseumEntry[m_Top + 1], 1);
    SetLine(2, &g_ColiseumEntry[m_Top + 2], 1);
    SetLine(3, &g_ColiseumEntry[m_Top + 3], 1);
    SetLine(4, &g_ColiseumEntry[m_Top + 4], 1);
    SetLine(5, &g_ColiseumEntry[m_Top + 5], 1);
    SetLine(6, &g_ColiseumEntry[m_Top + 6], 1);
    SetStatus(1);
    m_Id.SetCursor(m_Line, 1);
    if (Sys.m_Flag58c[0] & cSys::MASK58C_TEST) {
        CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_COLISEUM_LAST;
    }
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM_LAST) {
        m_Num = ENTRY_NUM;
    } else {
        m_Num = ENTRY_NUM - 1;
    }
    m_Id.InitScroll(m_Num, LINE_NUM);
    m_Id.SetCursorAnim(1);
    m_State = STATE_SELECT;
    m_Step = 0;
    m_SubStep = 0;
}

void ColiseumEmSelect::Release() {
    m_Id.Release();
    IDSys->pManager->releaseIDData(ID_DATA_COLISEUM);
    if (m_pFile) {
        cHeap::owner(m_pFile)->free(m_pFile);
    }
}

void ColiseumEmSelect::Main() {
    (this->*MoveTbl[m_State])();
}

void ColiseumEmSelect::MoveSelect() {
    switch (m_Step) {
    case 0:
        StartFade(FADE_IN);
        m_Step++;
        break;
    case 1:
        if (Fade.isEnd()) {
            EndFade();
            m_Step++;
        }
        break;
    case 2:
        if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            if (Sys.m_Key.m_Onon & KEY_LIST_UP) {
                if (--m_No < 0) {
                    m_No = m_Num - 1;
                }
                if (m_No != m_Num - 1) {
                    if (--m_Line < 0) {
                        m_Line = 0;
                        m_Top = m_No;
                    }
                } else {
                    m_Line = LINE_NUM - 1;
                    m_Top = m_Num - LINE_NUM;
                }
            } else if (Sys.m_Key.m_Onon & KEY_LIST_DOWN) {
                if (++m_No >= m_Num) {
                    m_No = 0;
                }
                if (m_No != 0) {
                    if (++m_Line >= LINE_NUM) {
                        m_Line = LINE_NUM - 1;
                        m_Top = m_No - (LINE_NUM - 1);
                    }
                } else {
                    m_Line = 0;
                    m_Top = 0;
                }
            }
            for (int i = 0; i < LINE_NUM; i++) {
                SetLine(i, &g_ColiseumEntry[m_Top + i], 1);
            }
            m_Entry = g_ColiseumEntry[m_No];
            SetStatus(1);
            m_Id.SetCursor(m_Line, 1);
            m_Id.SetScroll(m_Num, LINE_NUM, m_Top);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            StartFade(FADE_OUT);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Step++;
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (IsOpen(m_Entry.m_No, m_Entry.m_Stage)) {
                CoreSave.SetFightingRingEmListNo(m_No);
                g_EmManage.m_LevelStage = m_Entry.m_LevelStage;
                m_Id.SetCursorAnim(0);
                StartFade(FADE_OUT);
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_Step += 2;
            }
        }
        break;
    case 3:
        if (Fade.isEnd()) {
            m_State = STATE_CANCEL;
            m_Step = 0;
            m_SubStep = 0;
        }
        break;
    case 4:
        if (Fade.isEnd()) {
            m_State = STATE_START;
            m_Step = 0;
            m_SubStep = 0;
        }
        break;
    }
    m_Id.Move();
    m_Id.Trans();
}

void ColiseumEmSelect::MoveCancel() {
    switch (m_Step) {
    case 0:
        if (Fade.isEnd()) {
            Release();
            StartFade(FADE_IN);
            m_Step++;
        }
        break;
    case 1:
        if (Fade.isEnd()) {
            g_CasinoWork.setEntryNo(0);
            g_CasinoWork.setEntryTop(0);
            m_Flag |= FLAG_CANCEL;
            EndFade();
            m_Step++;
        }
        break;
    case 2:
        break;
    }
}

void ColiseumEmSelect::MoveStart() {
    switch (m_Step) {
    case 0:
        if (Fade.isEnd()) {
            g_CasinoWork.setEntryNo(m_No);
            g_CasinoWork.setEntryTop(m_Top);
            Release();
            Sce()->endSoftEvent();
            g_CasinoWork.m_Entry = m_Entry;
            switch (m_Entry.m_RoomNo) {
            case 0x4F:
            default:
                Sce()->beginRoomJump(0x4F, cVec(3.6f, 0.0f, 0.6f), -1.5882496f, 0, 0x80000000, 1);
                break;
            case 0x40:
                Sce()->beginRoomJump(0x40, cVec(0.3f, 1.0f, 3.8f), -3.1415927f, 0, 0x80000000, 1);
                break;
            case 0x41:
                Sce()->beginRoomJump(0x41, cVec(0.0f, 1.0f, 3.5f), 3.1415927f, 0, 0x80000000, 1);
                break;
            case 0x42:
                Sce()->beginRoomJump(0x42, cVec(0.0f, 1.0f, 3.5f), 3.1415927f, 0, 0x80000000, 1);
                break;
            case 0x4E:
                Sce()->beginRoomJump(0x4E, cVec(-3.0f, 0.0f, 8.4f), -3.1415927f, 0, 0x80000000, 1);
                break;
            }
            m_Step++;
        }
        break;
    }
}

void ColiseumEmSelect::SetLine(u16 line, const COLISEUM_ENTRY *pEntry, int isDisp) {
    if (line < LINE_NUM) {
        m_Id.SetNo(line, pEntry->m_No, isDisp);
        if (IsOpen(pEntry->m_No, pEntry->m_Stage)) {
            m_Id.SetClear(line, CoreSave.CkFightingRingClearFlag(pEntry->m_No), isDisp);
            m_Id.SetType(line, pEntry->m_Type, isDisp);
            m_Id.SetEmNum(line, pEntry->m_EmNum, isDisp);
            m_Id.SetDummy(line, 0, isDisp);
            m_Id.SetTime(line, pEntry->m_Time, isDisp);
            m_Id.SetPrize(line, CoreSave.CkFightingRingClearFlag(pEntry->m_No) ? 0 : pEntry->m_Prize, isDisp);
            m_Id.SetLocked(line, 0);
        } else {
            m_Id.SetClear(line, CoreSave.CkFightingRingClearFlag(pEntry->m_No), 0);
            m_Id.SetType(line, pEntry->m_Type, 0);
            m_Id.SetEmNum(line, pEntry->m_EmNum, 0);
            m_Id.SetDummy(line, 0, 0);
            m_Id.SetTime(line, pEntry->m_Time, 0);
            m_Id.SetPrize(line, CoreSave.CkFightingRingClearFlag(pEntry->m_No) ? 0 : pEntry->m_Prize, 0);
            m_Id.SetLocked(line, isDisp);
        }
    }
}

void ColiseumEmSelect::SetStatus(int isDisp) {
    if (IsOpen(m_Entry.m_No, m_Entry.m_Stage)) {
        s16 vitalMax;
        s16 vital;
        s16 heatMax;
        s16 heat;
        if (m_Entry.m_VitalItem != -1) {
            vitalMax = m_Entry.m_VitalItem * 20 + 100;
            vital = m_Entry.m_Vital;
        } else {
            vitalMax = CoreSave.getVitalMax();
            f32 rate = m_Entry.m_Vital;
            if (rate > 100.0f) {
                rate = 100.0f;
            }
            vital = (int)(rate / 100.0f * vitalMax);
        }
        if (m_Entry.m_TensionItem != -1) {
            heatMax = m_Entry.m_TensionItem * 30 + 120;
            heat = (int)m_Entry.m_HeatGage;
        } else {
            heatMax = (int)g_HeatSys.m_HeatGageMax;
            f32 rate = m_Entry.m_HeatGage;
            if (rate > 100.0f) {
                rate = 100.0f;
            }
            heat = (int)(rate / 100.0f * heatMax);
        }
        s16 reelItem;
        s16 reelNum;
        if (m_Entry.m_ReelItem != -1) {
            reelItem = m_Entry.m_ReelItem;
            reelNum = m_Entry.m_ReelNum;
        } else {
            reelItem = CoreSave.getReelItem();
            reelNum = m_Entry.m_ReelNum;
        }
        m_Id.SetStatus(ColiseumEmSelectId::STATUS_OPEN, vitalMax, vital, heatMax, heat, reelItem, reelNum);
    } else {
        m_Id.SetStatus(ColiseumEmSelectId::STATUS_LOCKED, 0, 0, 0, 0, 0, 0);
    }
}

void ColiseumEmSelect::StartFade(u8 type) {
    if (bitTest(m_Flag, 1)) {
        Fade.kill();
        bitOff(m_Flag, 1);
    }
    switch (type) {
    case FADE_IN:
    default:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        m_Flag |= FLAG_FADE;
        break;
    case FADE_OUT:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        m_Flag |= FLAG_FADE;
        break;
    }
}

void ColiseumEmSelect::EndFade() {
    if (bitTest(m_Flag, 1)) {
        Fade.kill();
        bitOff(m_Flag, 1);
    }
}

int ColiseumEmSelect::IsOpen(int no, int stage) {
    if (Sys.m_Flag58c[0] & cSys::MASK58C_TEST) {
        return 1;
    }
    if (CoreSave.getClearNum()) {
        if (no == ENTRY_NUM) {
            u32 isLast = CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM_LAST;
            return isLast ? 1 : 0;
        }
        return 1;
    }
    if (no <= 40) {
        return CoreSave.ckClearStage(stage) ? 1 : 0;
    }
    return 0;
}

ColiseumEmSelectId::ColiseumEmSelectId() : field_0x00(0) {
}

void ColiseumEmSelectId::Initialize() {
    m_ID.initialize(ID_DATA_COLISEUM, ID_NO_NONE);
    m_ID.restartAnim();
    for (int i = 0; i < ID_NUM; i++) {
        m_Parts[i].Initialize(m_ID.getIDWork(i));
    }
    SetDisp(ID_NUM, 0);
}

void ColiseumEmSelectId::Release() {
    m_ID.release();
}

void ColiseumEmSelectId::Move() {
    for (int i = 0; i < ID_NUM; i++) {
        m_Parts[i].Main();
    }
    m_ID.move();
}

void ColiseumEmSelectId::Trans() {
    m_ID.trans();
}

void ColiseumEmSelectId::SetDisp(int no, int isDisp) {
    if (isDisp) {
        if (no == ID_NUM) {
            for (int i = 0; i < ID_NUM; i++) {
                m_Parts[i].SetDisp(true);
            }
        } else {
            m_Parts[no].SetDisp(true);
        }
    } else {
        if (no == ID_NUM) {
            for (int i = 0; i < ID_NUM; i++) {
                m_Parts[i].SetDisp(false);
            }
        } else {
            m_Parts[no].SetDisp(false);
        }
    }
}

void ColiseumEmSelectId::InitDisp() {
    SetDisp(ID_NUM, 0);
    SetDisp(0x00, 1);
    SetDisp(0x01, 1);
    SetDisp(ID_GOLD, 1);
    SetDisp(0x03, 1);
    SetDisp(0x04, 1);
    SetDisp(0x05, 1);
    SetDisp(0x06, 1);
    SetDisp(0x07, 1);
    SetDisp(ID_CURSOR, 1);
    SetDisp(ID_CURSOR_BAR, 1);
    SetDispScroll(1);
    SetDispStatus(1);
}

void ColiseumEmSelectId::SetDispStatus(int isDisp) {
    SetDisp(ID_REEL_ITEM, 0);
    SetDisp(ID_REEL_ITEM + 1, 0);
    SetDisp(ID_REEL_ITEM + 2, 0);
    SetDisp(ID_REEL_ITEM + 3, 0);
    SetDisp(ID_REEL_ITEM + 4, 0);
    SetDisp(ID_REEL_ITEM + 5, 0);
    SetDisp(ID_STATUS, 0);
    SetDisp(ID_VITAL_MAX, 0);
    SetDisp(ID_VITAL, 0);
    SetDisp(0x59, 0);
    SetDisp(0x5A, 0);
    SetDisp(ID_HEAT_MAX, 0);
    SetDisp(ID_HEAT, 0);
    SetDisp(0x5D, 0);
    SetDisp(0x5E, 0);
    SetDisp(0x5F, 0);
    SetDisp(ID_STATUS_BACK, 0);
    if (isDisp) {
        SetDisp(ID_REEL_ITEM, 1);
        SetDisp(ID_REEL_ITEM + 1, 1);
        SetDisp(ID_REEL_ITEM + 2, 1);
        SetDisp(ID_REEL_ITEM + 3, 1);
        SetDisp(ID_REEL_ITEM + 4, 1);
        SetDisp(ID_REEL_ITEM + 5, 1);
        SetDisp(ID_STATUS, 1);
        SetDisp(ID_VITAL_MAX, 1);
        SetDisp(ID_VITAL, 1);
        SetDisp(0x59, 1);
        SetDisp(0x5A, 1);
        SetDisp(ID_HEAT_MAX, 1);
        SetDisp(ID_HEAT, 1);
        SetDisp(0x5D, 1);
        SetDisp(0x5E, 1);
        SetDisp(0x5F, 1);
        SetDisp(ID_STATUS_BACK, 1);
    }
}

void ColiseumEmSelectId::SetGold(int gold) {
    m_Parts[ID_GOLD].SetNumber(gold);
}

void ColiseumEmSelectId::SetClear(u16 line, int isClear, int isDisp) {
    if (line < LINE_NUM) {
        SetDisp(ID_NOT_CLEAR + line, 0);
        SetDisp(ID_CLEAR + line, 0);
        if (isDisp) {
            if (isClear) {
                SetDisp(ID_CLEAR + line, 1);
            } else {
                SetDisp(ID_NOT_CLEAR + line, 1);
            }
        }
    }
}

void ColiseumEmSelectId::SetNo(u16 line, int no, int isDisp) {
    if (line < LINE_NUM) {
        m_Parts[ID_NO + line].SetNumber(no);
        SetDisp(ID_NO + line, isDisp);
    }
}

void ColiseumEmSelectId::SetType(u16 line, int type, int isDisp) {
    if (line < LINE_NUM) {
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            switch (type) {
            case 1:
            default:
                m_Parts[ID_TYPE + line].SetUV(0.17f, 0.35f, 0.27f, 0.46f);
                m_Parts[ID_TYPE + line].SetW(47);
                m_Parts[ID_TYPE + line].SetLocalPosX(172);
                break;
            case 2:
                m_Parts[ID_TYPE + line].SetUV(0.3f, 0.36f, 0.41f, 0.46f);
                m_Parts[ID_TYPE + line].SetW(50);
                m_Parts[ID_TYPE + line].SetLocalPosX(174);
                break;
            case 3:
                m_Parts[ID_TYPE + line].SetUV(0.17f, 0.48f, 0.27f, 0.58f);
                m_Parts[ID_TYPE + line].SetW(47);
                m_Parts[ID_TYPE + line].SetLocalPosX(172);
                break;
            case 5:
                m_Parts[ID_TYPE + line].SetUV(0.3f, 0.48f, 0.41f, 0.59f);
                m_Parts[ID_TYPE + line].SetW(47);
                m_Parts[ID_TYPE + line].SetLocalPosX(172);
                break;
            }
        } else {
            switch (type) {
            case 1:
            default:
                m_Parts[ID_TYPE + line].SetUV(0.17f, 0.35f, 0.27f, 0.46f);
                m_Parts[ID_TYPE + line].SetW(47);
                m_Parts[ID_TYPE + line].SetLocalPosX(165);
                break;
            case 2:
                m_Parts[ID_TYPE + line].SetUV(0.3f, 0.36f, 0.41f, 0.46f);
                m_Parts[ID_TYPE + line].SetW(50);
                m_Parts[ID_TYPE + line].SetLocalPosX(167);
                break;
            case 3:
                m_Parts[ID_TYPE + line].SetUV(0.17f, 0.48f, 0.27f, 0.58f);
                m_Parts[ID_TYPE + line].SetW(47);
                m_Parts[ID_TYPE + line].SetLocalPosX(165);
                break;
            case 5:
                m_Parts[ID_TYPE + line].SetUV(0.3f, 0.48f, 0.41f, 0.59f);
                m_Parts[ID_TYPE + line].SetW(47);
                m_Parts[ID_TYPE + line].SetLocalPosX(165);
                break;
            }
        }
        SetDisp(ID_TYPE + line, isDisp);
    }
}

void ColiseumEmSelectId::SetEmNum(u16 line, int num, int isDisp) {
    if (line < LINE_NUM) {
        int x;
        if (num < 10) {
            x = -17;
        } else if (num < 100) {
            x = -10;
        } else {
            x = 0;
        }
        int no = ID_EM_NUM + line;
        m_Parts[no].SetOffsetPosX(x);
        m_Parts[no].SetNumber(num);
        SetDisp(no, isDisp);
    }
}

void ColiseumEmSelectId::SetDummy(u16 line, int unused, int isDisp) {
}

void ColiseumEmSelectId::SetTime(u16 line, int time, int isDisp) {
    if (line < LINE_NUM) {
        SetDisp(ID_TIME + line * 3, 0);
        SetDisp(ID_TIME + line * 3 + 1, 0);
        SetDisp(ID_TIME + line * 3 + 2, 0);
        SetDisp(ID_NO_TIME + line, 0);
        if (time) {
            int min = time / 60;
            int sec = time % 60;
            m_Parts[ID_TIME + line * 3].SetNumber(min);
            m_Parts[ID_TIME + line * 3 + 1].SetNumber(sec);
            SetDisp(ID_TIME + line * 3, isDisp);
            SetDisp(ID_TIME + line * 3 + 1, isDisp);
            SetDisp(ID_TIME + line * 3 + 2, isDisp);
        } else {
            m_Parts[ID_NO_TIME + line].SetMessNo(MESS_NO_TIME);
            SetDisp(ID_NO_TIME + line, isDisp);
        }
    }
}

void ColiseumEmSelectId::SetPrize(u16 line, int prize, int isDisp) {
    if (line < LINE_NUM) {
        m_Parts[ID_PRIZE + line].SetNumber(prize);
        SetDisp(ID_PRIZE + line, isDisp);
    }
}

void ColiseumEmSelectId::SetLocked(u16 line, int isDisp) {
    if (line < LINE_NUM) {
        SetDisp(ID_LOCKED + line, isDisp);
    }
}

void ColiseumEmSelectId::SetCursor(u16 line, int isDisp) {
    if (line < LINE_NUM) {
        int cursorY[LINE_NUM] = { 158, 187, 215, 246, 274, 305, 332 };
        m_Parts[ID_CURSOR].SetLocalPosY(cursorY[line]);
        int barY[LINE_NUM] = { 158, 187, 215, 245, 273, 304, 333 };
        m_Parts[ID_CURSOR_BAR].SetLocalPosY(barY[line]);
        SetDisp(ID_CURSOR, isDisp);
        SetDisp(ID_CURSOR_BAR, isDisp);
    }
}

void ColiseumEmSelectId::SetCursorAnim(int isAnim) {
    if (isAnim) {
        m_Parts[ID_CURSOR].SetMoveOffsetPosXSin(3, 16);
        COL from;
        COL to;
        from.r = 0x80;
        from.g = 0x80;
        from.b = 0x80;
        from.a = 0x80;
        to.r = 0xC0;
        to.g = 0xC0;
        to.b = 0xC0;
        to.a = 0x80;
        m_Parts[ID_CURSOR_BAR].SetColorAnimSin(from, to, 4);
    } else {
        m_Parts[ID_CURSOR].ResetMoveOffsetPos();
        m_Parts[ID_CURSOR_BAR].ResetColorAnim();
    }
}

void ColiseumEmSelectId::SetDispScroll(int isDisp) {
    SetDisp(ID_SCROLL_UP, isDisp);
    SetDisp(ID_SCROLL_DOWN, isDisp);
    SetDisp(0x63, isDisp);
    SetDisp(ID_SCROLL_BACK, isDisp);
    SetDisp(0x65, isDisp);
    SetDisp(ID_SCROLL_BAR, isDisp);
    SetDisp(0x67, isDisp);
}

void ColiseumEmSelectId::InitScroll(int num, int lineNum) {
    f32 h;
    m_Parts[ID_SCROLL_BACK].GetH(&h);
    f32 rate = (f32)lineNum / num;
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    m_Parts[ID_SCROLL_BAR].SetH((int)(h * rate));
    m_Parts[ID_SCROLL_UP].SetMoveOffsetPosYSin(-3, 16);
    m_Parts[ID_SCROLL_DOWN].SetMoveOffsetPosYSin(3, 16);
}

void ColiseumEmSelectId::SetScroll(int num, int lineNum, int top) {
    f32 h;
    f32 barH; /* not used */
    m_Parts[ID_SCROLL_BACK].GetH(&h);
    m_Parts[ID_SCROLL_BAR].GetH(&barH);
    f32 step = h / num;
    m_Parts[ID_SCROLL_BAR].SetOffsetPosY((int)(step * top));
}

void ColiseumEmSelectId::SetStatus(u8 status, s16 vitalMax, s16 vital, s16 heatMax, s16 heat, s16 reelItem, s16 reelNum) {
    SetDisp(ID_REEL_ITEM, 0);
    SetDisp(ID_REEL_ITEM + 1, 0);
    SetDisp(ID_REEL_ITEM + 2, 0);
    SetDisp(ID_REEL_ITEM + 3, 0);
    SetDisp(ID_REEL_ITEM + 4, 0);
    SetDisp(ID_REEL_ITEM + 5, 0);
    SetDisp(ID_STATUS, 0);
    SetDisp(ID_VITAL_MAX, 0);
    SetDisp(ID_VITAL, 0);
    SetDisp(0x59, 0);
    SetDisp(0x5A, 0);
    SetDisp(ID_HEAT_MAX, 0);
    SetDisp(ID_HEAT, 0);
    SetDisp(0x5D, 0);
    SetDisp(0x5E, 0);
    SetDisp(0x5F, 0);
    SetDisp(ID_STATUS_BACK, 0);
    switch (status) {
    case 0:
        break;
    case STATUS_LOCKED:
        SetDisp(ID_STATUS_BACK, 1);
        break;
    case STATUS_OPEN: {
        f32 vitalMaxRate = vitalMax / 100.0f;
        m_Parts[ID_VITAL_MAX].SetScaleXAnimNormal(vitalMaxRate, vitalMaxRate, 1);
        f32 vitalRate = vital / 100.0f;
        m_Parts[ID_VITAL].SetScaleXAnimNormal(vitalRate, vitalRate, 1);
        f32 heatMaxRate = heatMax / 100.0f;
        m_Parts[ID_HEAT_MAX].SetScaleXAnimNormal(heatMaxRate, heatMaxRate, 1);
        f32 heatRate = heat / 100.0f;
        m_Parts[ID_HEAT].SetScaleXAnimNormal(heatRate, heatRate, 1);
        SetDisp(ID_STATUS, 1);
        SetDisp(ID_VITAL_MAX, 1);
        SetDisp(ID_VITAL, 1);
        SetDisp(0x59, 1);
        SetDisp(0x5A, 1);
        SetDisp(ID_HEAT_MAX, 1);
        SetDisp(ID_HEAT, 1);
        SetDisp(0x5D, 1);
        for (int i = 0; i < reelItem; i++) {
            int no = ID_REEL_ITEM + i;
            if (i < reelNum) {
                COL color;
                color.rgba = 0x80808080;
                m_Parts[ID_REEL_ITEM + i].SetColorAnimNormal(color, 1);
                m_Parts[ID_REEL_ITEM + i].SetUV(0.0f, 0.0f, 0.57f, 0.56f);
            } else {
                COL color;
                color.rgba = 0x626C6C6C;
                m_Parts[ID_REEL_ITEM + i].SetColorAnimNormal(color, 1);
                m_Parts[ID_REEL_ITEM + i].SetUV(0.49f, 0.5f, 1.0f, 1.0f);
            }
            SetDisp(no, 1);
        }
        SetDisp(0x5E, 1);
        SetDisp(0x5F, 1);
        SetDisp(ID_STATUS_BACK, 1);
        break;
    }
    }
}
