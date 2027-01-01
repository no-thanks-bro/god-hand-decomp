#include <new>
#include "JukeBox.h"
#include "CasinoWork.h"
#include "bg_mode.h"
#include "cCoreSave.h"
#include "cDvd.h"
#include "cGame.h"
#include "cHeatSys.h"
#include "cIDManager.h"
#include "cScenario.h"
#include "classFADE.h"
#include "memory.h"
#include "pl00.h"
#include "Sys.h"

/* the music of each page */
static const int BgmTbl0[] = { 2, 3, 4, 5, 6, 7, 8, 9, 26, 52, 53 };
static const int BgmTbl1[] = { 0, 10, 29, 33, 47, 32, 35, 36, 37, 39, 42, 43 };
static const int BgmTbl2[] = { 11, 12, 14, 15, 16, 20, 22, 27, 38, 48, 1, 46 };
static const int BgmTbl3[] = { 19, 30, 13, 21, 17, 23, 18, 44, 24, 25, 54, 55 };

static const int *BgmTbl[JukeBox::PAGE_NUM] = { BgmTbl0, BgmTbl1, BgmTbl2, BgmTbl3 };

static int BgmNumTbl[JukeBox::PAGE_NUM] = {
    sizeof(BgmTbl0) / sizeof(BgmTbl0[0]),
    sizeof(BgmTbl1) / sizeof(BgmTbl1[0]),
    sizeof(BgmTbl2) / sizeof(BgmTbl2[0]),
    sizeof(BgmTbl3) / sizeof(BgmTbl3[0])
};

static void (JukeBox::*MoveTbl[])() = {
    &JukeBox::MoveStart,
    &JukeBox::MoveMain,
    &JukeBox::MoveEnd
};

static void (JukeBox::*SelectTbl[])() = {
    &JukeBox::SelectPage,
    &JukeBox::SelectBgm,
    &JukeBox::SelectEnd
};

CasinoWork g_CasinoWork;

JukeBox::JukeBox() : m_IsEnd(0) {
    m_pFile = 0;
}

int JukeBox::Initialize() {
    char path[64];
    IDManager->getLocalFileName(path, "idJukebox", -1);
    Dvd.CheckWait(Dvd.ReadAlloc(path, &m_pFile, RoomHeap, DVD_ID_NONE, 0, 0, 0));
    IDSys->pManager->setIDData(ID_DATA_JUKE_BOX, (u32 *)m_pFile);
    if (!m_ID.initialize(ID_DATA_JUKE_BOX, ID_NO_NONE) || !m_ID.setPackedMessData(ID_DATA_JUKE_BOX, ID_NO_JUKE_BOX_MESS)) {
        return 0;
    }
    Sys.m_Pad[0].m_StickToCross = 1;
    m_IsEnd = 0;
    m_Page = 1;
    m_Cursor = 0;
    m_IsFade = 0;
    m_BgmNo = BGM_REQ_ROOM;
    m_Wait = 10;
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_0)) {
        m_IsOpen[0] = 1;
    } else {
        m_IsOpen[0] = 0;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1)) {
        m_IsOpen[1] = 1;
    } else {
        m_IsOpen[1] = 0;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_2)) {
        m_IsOpen[2] = 1;
    } else {
        m_IsOpen[2] = 0;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_3)) {
        m_IsOpen[3] = 1;
    } else {
        m_IsOpen[3] = 0;
    }
    PrevPage();
    setRno(MOVE_START, CURSOR_PAGE, 0, 0);
    return 1;
}

void JukeBox::Release() {
    Sys.m_Pad[0].m_StickToCross = 0;
    Snd.BgmEventFade(m_BgmNo, 20.0f, 0.0f, -1.0f);
    m_ID.release();
    IDManager->releaseIDData(ID_DATA_JUKE_BOX);
    if (m_pFile) {
        cHeap::owner(m_pFile)->free(m_pFile);
    }
}

void JukeBox::Execute() {
    bitOn(Sys.m_StopFlag, cSys::STOP_LIGHT);
    u32 bgColor = Sys.m_BgColor;
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    Game.m_NoSubScrTime = 30;
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    g_Sce->sleep(15);
    ((pl00 *)Getplayer())->reset();
    SetDispStop(1);
    SetMoveStop(1);
    if (Initialize()) {
        while (!m_IsEnd) {
            Move();
            g_Sce->sleep(1);
        }
    }
    Release();
    Game.m_NoSubScrTime = 30;
    Snd.BattleBgmAllPauseOff(20.0f);
    SetDispStop(0);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    g_Sce->sleep(15);
    Fade.kill();
    Set_bg_mode(BG_MODE_COLOR, bgColor, bgColor >> 8, bgColor >> 16);
    SetMoveStop(0);
}

void JukeBox::Move() {
    (this->*MoveTbl[m_Rno0])();
    Game.m_NoSubScrTime = 10;
    m_ID.move();
    m_ID.trans();
}

void JukeBox::MoveStart() {
    m_ID.restartAnim();
    setRno(MOVE_MAIN, CURSOR_BGM, 0, 0);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 10);
    g_Sce->sleep(10);
}

void JukeBox::MoveMain() {
    (this->*SelectTbl[m_Rno1])();
    if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
        setRno1(CURSOR_END);
    }
    DispPage();
    DispBgm();
    DispEnd();
    if (--m_Wait < 0) {
        if (m_IsFade) {
            if (m_BgmNo != BGM_REQ_ROOM) {
                m_IsFade = 0;
                Snd.BgmEventStart(m_BgmNo, 0, 0);
            }
        } else if (m_BgmNo != BGM_REQ_ROOM) {
            if (!Snd.BgmEventCheck(m_BgmNo)) {
                Snd.BgmEventStart(m_BgmNo, 0, 0);
            }
        }
    }
}

void JukeBox::MoveEnd() {
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 10);
    g_Sce->sleep(10);
    m_IsEnd = 1;
}

void JukeBox::SelectPage() {
    if (Sys.m_Key.m_Onon & KEY_CURSOR_LEFT) {
        PrevPage();
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_RIGHT) {
        NextPage();
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_DOWN) {
        m_Cursor = 0;
        setRno1(CURSOR_BGM);
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_UP) {
        setRno1(CURSOR_END);
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_PAGE_PREV) {
        PrevPage();
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_PAGE_NEXT) {
        NextPage();
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    }
}

void JukeBox::SelectBgm() {
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        if (m_BgmNo != BgmTbl[m_Page][m_Cursor]) {
            if (m_BgmNo == BGM_REQ_ROOM) {
                Snd.BattleBgmAllPause(20.0f);
            }
            Snd.BgmEventFade(m_BgmNo, 20.0f, 0.0f, -1.0f);
            m_IsFade = 1;
            m_Wait = 10;
            m_BgmNo = (eBgmReqNo)BgmTbl[m_Page][m_Cursor];
        }
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_LEFT) {
        if (BgmNumTbl[m_Page] > LINE_NUM) {
            if (m_Cursor >= LINE_NUM) {
                m_Cursor -= LINE_NUM;
            } else {
                m_Cursor += LINE_NUM;
                if (m_Cursor > BgmNumTbl[m_Page] - 1) {
                    m_Cursor = BgmNumTbl[m_Page] - 1;
                }
            }
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_RIGHT) {
        if (BgmNumTbl[m_Page] > LINE_NUM) {
            if (m_Cursor >= LINE_NUM) {
                m_Cursor -= LINE_NUM;
            } else {
                m_Cursor += LINE_NUM;
                if (m_Cursor > BgmNumTbl[m_Page] - 1) {
                    m_Cursor = BgmNumTbl[m_Page] - 1;
                }
            }
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_DOWN) {
        m_Cursor++;
        if (m_Cursor == LINE_NUM || m_Cursor == BgmNumTbl[m_Page]) {
            m_Cursor--;
            setRno1(CURSOR_END);
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_UP) {
        m_Cursor--;
        if (m_Cursor == -1 || m_Cursor == LINE_NUM - 1) {
            m_Cursor++;
            setRno1(CURSOR_END);
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_PAGE_PREV) {
        PrevPage();
        if (m_Cursor > BgmNumTbl[m_Page] - 1) {
            m_Cursor = BgmNumTbl[m_Page] - 1;
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_PAGE_NEXT) {
        NextPage();
        if (m_Cursor > BgmNumTbl[m_Page] - 1) {
            m_Cursor = BgmNumTbl[m_Page] - 1;
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    }
}

void JukeBox::SelectEnd() {
    if (Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) {
        setRno(MOVE_END, CURSOR_PAGE, 0, 0);
        Snd.SeCall(SE_BLK_CORE, SE_NO_BEEP, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_DOWN) {
        m_Cursor = 0;
        setRno1(CURSOR_BGM);
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_UP) {
        m_Cursor = LINE_NUM - 1;
        setRno1(CURSOR_BGM);
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_PAGE_PREV) {
        PrevPage();
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    } else if (Sys.m_Key.m_Onon & KEY_PAGE_NEXT) {
        NextPage();
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
    }
}

void JukeBox::DispPage() {
    for (int i = 0; i < PAGE_NUM; i++) {
        if (m_IsOpen[i]) {
            m_ID.setDisp(i, true);
        } else {
            m_ID.setDisp(i, false);
        }
        if (i == m_Page) {
            m_ID.setDisp(i + 4, true);
        } else {
            m_ID.setDisp(i + 4, false);
        }
    }
}

void JukeBox::DispBgm() {
    for (int i = 0; i < PAGE_BGM_NUM; i++) {
        if (i < BgmNumTbl[m_Page]) {
            m_ID.setDisp(i + 0x10, true);
            m_ID.setDisp(i + 0x30, true);
            m_ID.getIDWork(i + 0x30)->m_MessageNo = BgmTbl[m_Page][i] + 0x2000;
        } else {
            m_ID.setDisp(i + 0x10, false);
            m_ID.setDisp(i + 0x30, false);
        }
        if (i == m_Cursor && m_Rno1 == CURSOR_BGM) {
            m_ID.setDisp(i + 0x1C, true);
        } else {
            m_ID.setDisp(i + 0x1C, false);
        }
    }
    if (m_Rno1 == CURSOR_BGM) {
        if (m_Cursor < LINE_NUM) {
            m_ID.setDisp(8, true);
            m_ID.setDisp(9, false);
            m_ID.getIDWork(8)->m_Y = m_Cursor * 40.2f + 153.0f;
        } else {
            m_ID.setDisp(8, false);
            m_ID.setDisp(9, true);
            m_ID.getIDWork(9)->m_Y = (m_Cursor - LINE_NUM) * 40.2f + 153.0f;
        }
    } else {
        m_ID.setDisp(8, false);
        m_ID.setDisp(9, false);
    }
}

void JukeBox::DispEnd() {
    if (m_Rno1 == CURSOR_END) {
        m_ID.setDisp(10, true);
    } else {
        m_ID.setDisp(10, false);
    }
}

void JukeBox::PrevPage() {
    for (int i = m_Page - 1; i >= 0; i--) {
        if (m_IsOpen[i]) {
            m_Page = i;
            return;
        }
    }
    for (int i = PAGE_NUM - 1; i > m_Page; i--) {
        if (m_IsOpen[i]) {
            m_Page = i;
            return;
        }
    }
}

void JukeBox::NextPage() {
    for (int i = m_Page + 1; i < PAGE_NUM; i++) {
        if (m_IsOpen[i]) {
            m_Page = i;
            return;
        }
    }
    for (int i = 0; i < m_Page; i++) {
        if (m_IsOpen[i]) {
            m_Page = i;
            return;
        }
    }
}

void JukeBox::SetDispStop(int isStop) {
    if (isStop) {
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_FILTER);
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_EM);
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_PL);
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_PL01);
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_OM);
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_EFFECT);
        bitOn(&Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    } else {
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_FILTER);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_EM);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_PL);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_PL01);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_OM);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_EFFECT);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    }
}

void JukeBox::SetMoveStop(int isStop) {
    if (isStop) {
        bitOn(Sys.m_StopFlag, cSys::STOP_PL);
        bitOn(Sys.m_StopFlag, cSys::STOP_EM);
        bitOn(Sys.m_StopFlag, cSys::STOP_OM);
        bitOn(Sys.m_StopFlag, cSys::STOP_EFFECT);
        bitOn(Sys.m_StopFlag, cSys::STOP_MESSAGE);
        bitOn(Sys.m_StopFlag, cSys::STOP_COCKPIT);
    } else {
        bitOff(Sys.m_StopFlag, cSys::STOP_PL);
        bitOff(Sys.m_StopFlag, cSys::STOP_EM);
        bitOff(Sys.m_StopFlag, cSys::STOP_OM);
        bitOff(Sys.m_StopFlag, cSys::STOP_EFFECT);
        bitOff(Sys.m_StopFlag, cSys::STOP_MESSAGE);
        bitOff(Sys.m_StopFlag, cSys::STOP_COCKPIT);
    }
}

CasinoWork::CasinoWork() {
    m_Flag = 0;
}

void CasinoWork::init() {
    m_HeatGage = 0.0f;
    m_LevelPoint = 0;
    m_GodItem = 0;
    m_EntryNo = 0;
    m_EntryTop = 0;
    m_Flag = 0;
}

void CasinoWork::SetWarmUpRoom(int vital, f32 heatGage, s16 levelPoint, u16 godItem) {
    m_Vital = vital;
    m_HeatGage = heatGage;
    m_LevelPoint = levelPoint;
    m_GodItem = godItem;
    bitOn(&m_Flag, BIT_WARM_UP);
}

void CasinoWork::ResetWarmUpRoom() {
    cPlBase *pPl = Getplayer();
    int vital = m_Vital;
    if (vital >= pPl->m_HpMax) {
        pPl->m_Hp = pPl->m_HpMax;
    } else {
        pPl->m_Hp = vital;
    }
    CoreSave.setVital(m_Vital);
    g_HeatSys.SetHeatGage(m_HeatGage);
    CoreSave.setGameLevelPoint(m_LevelPoint);
    CoreSave.clearGodItem();
    for (int i = 0; i < m_GodItem; i++) {
        CoreSave.addGodItem(1);
    }
    bitOff(&m_Flag, BIT_WARM_UP);
}
