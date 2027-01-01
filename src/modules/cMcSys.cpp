#include <new>
#include "cMcSys.h"
#include "cDvd.h"
#include "cMc.h"
#include "cMcPort.h"
#include "cTaskManager.h"
#include "memory.h"
#include "Sys.h"

void cMcSys::Initialize() {
    m_pIdData = 0;
    m_Flag = 0;
    field_0xbc = 0;
    field_0xc0 = 0;
    field_0xc8 = 0;
    field_0xcc = 0;
    field_0xd0 = 0;
    m_FrameRate = Sys.m_FrameRate;
    ClockTimeInit();
    bitOn(Sys.m_Flag584, cSys::FLAG584_LOADING);
    if (Sys.m_Pad[0].m_StickToCross == 0) {
        Sys.m_Pad[0].m_StickToCross = 1;
        m_Flag |= FLAG_STICK;
    }
    m_Flag |= FLAG_ACTIVE;
}

void cMcSys::End() {
    if (m_Flag & FLAG_STICK) {
        Sys.m_Pad[0].m_StickToCross = 0;
    }
    ReleseIdData();
    bitOff(Sys.m_Flag584, cSys::FLAG584_LOADING);
}

void cMcSys::SetDisp() {
    if (!(m_Flag & FLAG_DISP)) {
        return;
    }
    m_Flag &= ~FLAG_FILTER;
    SetIdMess(MARK_YES, TEXT_EMPTY);
    SetIdMess(MARK_NO, TEXT_EMPTY);
    SetIdMess(MARK_SMALL_YES, TEXT_EMPTY);
    SetIdMess(MARK_SMALL_NO, TEXT_EMPTY);
    SetIdMess(MARK_SMALL_YES2, TEXT_EMPTY);
    SetIdMess(MARK_SMALL_NO2, TEXT_EMPTY);
    SetIdDisp(MARK_WINDOW, false);
    SetIdDisp(MARK_WINDOW_TEXT, false);
    SetIdDisp(MARK_SMALL, false);
    SetIdDisp(MARK_SMALL_TEXT, false);
    SetIdDisp(MARK_SMALL_TEXT2, false);
    SetIdDisp(MARK_CHOICE_CURSOR, false);
    SetIdDisp(MARK_ROW_CURSOR, false);
    SetIdDisp(MARK_ARROW_UP, false);
    SetIdDisp(MARK_ARROW_DOWN, false);
    switch (m_Mess) {
    case MESS_CHECK:
    case MESS_CHECK_BOOT:
        setProgressCheck();
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_CHECK, true);
        break;
    case MESS_SAVE:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_SAVE, true);
        setProgressSave();
        break;
    case MESS_LOAD:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_LOAD, true);
        setProgressTime(20.0f);
        break;
    case MESS_FORMAT:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_FORMAT, true);
        setProgressTime(160.0f);
        break;
    case MESS_FORMAT_CHOICE:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_FORMAT_CHOICE, true);
        setChoise(MARK_WINDOW);
        break;
    case MESS_OVER_WRITE_CHOICE:
        SetIdDisp(MARK_ROW_CURSOR, true);
        CopyIdWorldPos(MARK_ROW_CURSOR, (eMcIdMarkNo)(m_CursorNo + MARK_ROW_POS));
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_OVER_WRITE_CHOICE, 1);
        setChoise(MARK_SMALL);
        break;
    case MESS_SAVE_CHOICE:
        SetIdDisp(MARK_ROW_CURSOR, true);
        CopyIdWorldPos(MARK_ROW_CURSOR, (eMcIdMarkNo)(m_CursorNo + MARK_ROW_POS));
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_SAVE_CHOICE, 1);
        setChoise(MARK_SMALL);
        break;
    case MESS_LOAD_CHOICE:
        SetIdDisp(MARK_ROW_CURSOR, true);
        CopyIdWorldPos(MARK_ROW_CURSOR, (eMcIdMarkNo)(m_CursorNo + MARK_ROW_POS));
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_LOAD_CHOICE, 1);
        setChoise(MARK_SMALL);
        break;
    case MESS_SAVE_END:
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_SAVE_END, 1);
        break;
    case MESS_LOAD_END:
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_LOAD_END, 1);
        break;
    case MESS_FORMAT_END:
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_FORMAT_END, 1);
        break;
    case MESS_SAVE_ERROR:
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_SAVE_ERROR, 1);
        break;
    case MESS_LOAD_ERROR:
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_LOAD_ERROR, 1);
        break;
    case MESS_FORMAT_ERROR:
        SetIdDisp(MARK_SMALL, true);
        SetIdWinMessSmall(TEXT_FORMAT_ERROR, 1);
        break;
    case MESS_NO_CARD_SAVE:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_NO_CARD_SAVE, true);
        setChoise(MARK_WINDOW);
        break;
    case MESS_NO_CARD:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_NO_CARD, true);
        setChoise(MARK_WINDOW);
        break;
    case MESS_NO_CARD_BOOT:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_NO_CARD_BOOT, false);
        break;
    case MESS_FULL:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_FULL, false);
        break;
    case MESS_FULL_BOOT:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_FULL_BOOT, false);
        break;
    case MESS_FULL_FILE_BOOT:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_FULL_FILE_BOOT, false);
        break;
    case MESS_CANCEL_SAVE:
        SetIdDisp(MARK_ROW_CURSOR, true);
        CopyIdWorldPos(MARK_ROW_CURSOR, (eMcIdMarkNo)(m_CursorNo + MARK_ROW_POS));
        SetIdDisp(MARK_SMALL, true);
        if (Sys.m_RoomNo == ROOM_CLEAR) {
            SetIdWinMessSmall(TEXT_CANCEL_SAVE_TITLE, 1);
        } else {
            SetIdWinMessSmall(TEXT_CANCEL_SAVE, 1);
        }
        setChoise(MARK_SMALL);
        break;
    case MESS_CANCEL:
        SetIdDisp(MARK_ROW_CURSOR, true);
        CopyIdWorldPos(MARK_ROW_CURSOR, (eMcIdMarkNo)(m_CursorNo + MARK_ROW_POS));
        SetIdDisp(MARK_SMALL, true);
        if (Sys.m_Flag5e4[0] & 0x4000) {
            SetIdWinMessSmall(TEXT_CANCEL_LOAD_TITLE, 2);
        } else {
            SetIdWinMessSmall(TEXT_CANCEL_LOAD, 2);
        }
        setChoise(MARK_SMALL);
        break;
    case MESS_CANCEL_BOOT:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_CANCEL_BOOT, false);
        setChoise(MARK_WINDOW);
        break;
    case MESS_NO_FILE:
        SetIdDisp(MARK_WINDOW, true);
        SetIdWinMess(TEXT_NO_FILE, true);
        break;
    default:
        SetIdDisp(MARK_ROW_CURSOR, true);
        CopyIdWorldPos(MARK_ROW_CURSOR, (eMcIdMarkNo)(m_CursorNo + MARK_ROW_POS));
        SetIdDisp(MARK_ARROW_UP, true);
        SetIdDisp(MARK_ARROW_DOWN, true);
        break;
    }
    CursorAnim();
    FilterAnim();
}

void cMcSys::CursorAnim() {
    if (m_Flag & FLAG_DISP) {
        m_Id.getIDWork(MARK_ARROW_UP)->m_Y -= 0.5f;
        if (m_Id.getIDWork(MARK_ARROW_UP)->m_Y < 75.0f) {
            m_Id.getIDWork(MARK_ARROW_UP)->m_Y = 81.0f;
        }
        m_Id.getIDWork(MARK_ARROW_DOWN)->m_Y += 0.5f;
        if (m_Id.getIDWork(MARK_ARROW_DOWN)->m_Y > 342.0f) {
            m_Id.getIDWork(MARK_ARROW_DOWN)->m_Y = 336.0f;
        }
    }
}

void cMcSys::FilterAnim() {
    if (!(m_Flag & FLAG_DISP)) {
        return;
    }
    s16 a = m_Id.getIDWork(MARK_FILTER)->m_Color.c.a;
    if (m_Flag & FLAG_FILTER) {
        a += 3;
        if (a > 18) {
            a = 18;
        }
    } else {
        a -= 3;
        if (a < 0) {
            a = 0;
        }
    }
    m_Id.getIDWork(MARK_FILTER)->m_Color.c.a = a;
}

void cMcSys::ClearProgressCnt() {
    memset(m_ProgressCnt, 0, sizeof(m_ProgressCnt));
    m_Progress = 0.0f;
    m_ProgressAdd = 0.0f;
    m_ProgressNo = 0;
}

void cMcSys::AddProgressCnt(int no) {
    if (no < PROGRESS_NUM) {
        m_ProgressCnt[no]++;
    }
}

void cMcSys::setProgressSave() {
    f32 frames[PROGRESS_NUM] = { 80.0f, 100.0f, 100.0f, 100.0f, 30.0f, 80.0f };
    f32 now = 0.0f;
    int no = 0;
    f32 sum = 0.0f;
    for (int i = 0; i < PROGRESS_NUM; i++) {
        sum += frames[i];
    }
    do {
        if (!m_ProgressCnt[no]) {
            break;
        }
        now += frames[no];
        no++;
    } while (no < PROGRESS_NUM);
    if (no == 0) {
        return;
    }
    if (no != m_ProgressNo) {
        m_ProgressAdd = (now / sum - m_Progress) / frames[no - 1];
        m_ProgressNo = no;
    }
    f32 progress = m_Progress + m_ProgressAdd;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
    setProgress(progress);
}

void cMcSys::setProgressTime(f32 frames) {
    f32 progress = m_Progress + 1.0f / frames;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
    setProgress(progress);
}

void cMcSys::setProgressCheck() {
    if (m_CheckNo + m_LoadNo == 0) {
        return;
    }
    f32 checkRate = 0.5f;
    f32 loadRate = 1.0f;
    f32 sum = m_CheckNo * checkRate;
    for (int i = 0; i < m_CheckNo; i++) {
        if (!isFile(i)) {
            sum += loadRate;
        }
    }
    for (int i = 0; i < m_LoadNo; i++) {
        if (isFile(i) == true) {
            sum += loadRate;
        }
    }
    f32 total = checkRate * 20.0f + loadRate * 20.0f;
    setProgress(sum / total);
}

void cMcSys::setProgress(f32 progress) {
    m_Progress = progress;
}

void cMcSys::setChoise(eMcIdMarkNo window) {
    if (!(m_Flag & FLAG_DISP)) {
        return;
    }
    switch (window) {
    case MARK_WINDOW:
        SetIdMess(MARK_YES, TEXT_YES);
        SetIdMess(MARK_NO, TEXT_NO);
        SetIdDisp(MARK_CHOICE_CURSOR, true);
        if (m_IsYes) {
            CopyIdWorldPos(MARK_CHOICE_CURSOR, MARK_YES_POS);
        } else {
            CopyIdWorldPos(MARK_CHOICE_CURSOR, MARK_NO_POS);
        }
        break;
    case MARK_SMALL:
        SetIdMess(MARK_SMALL_YES, TEXT_YES);
        SetIdMess(MARK_SMALL_NO, TEXT_NO);
        SetIdMess(MARK_SMALL_YES2, TEXT_YES);
        SetIdMess(MARK_SMALL_NO2, TEXT_NO);
        SetIdDisp(MARK_CHOICE_CURSOR, true);
        if (m_IsYes) {
            CopyIdWorldPos(MARK_CHOICE_CURSOR, MARK_SMALL_YES_POS);
        } else {
            CopyIdWorldPos(MARK_CHOICE_CURSOR, MARK_SMALL_NO_POS);
        }
        break;
    }
}

void cMcSys::SetPrintSaveData(int top, int move) {
    for (int i = 0; i < ROW_NUM; i++) {
        int hour, minute, second;
        int no = (top + FILE_NUM + i) % FILE_NUM;
        GetInfoPlayTime(no, hour, minute, second);
        int point = GetInfoSavePoint(no);
        s8 level = GetInfoGameLevel(no);
        u16 room = GetInfoRoomNum(no);
        SetPrintSaveDataSub(i, no, point, hour, minute, second, level, room, GetInfoClearNum(no));
    }
}

void cMcSys::SetPrintSaveDataSub(int row, int no, int savePoint, int hour, int minute, int second, s8 level, u16 room, u16 clearNum) {
    int stage = room >> 8;
    int roomNo = room & 0xFF;
    f32 scale[3] = { 0.75f, 0.75f, 0.75f };
    f32 scaleUS[3] = { 1.1f, 1.0f, 1.1f };
    SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_NO), true);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_NO), no + 1);
    if (savePoint == SAVE_POINT_NONE) {
        SetIdDisp((eMcIdMarkNo)(row + MARK_ROW), false);
        SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_NO_DATA), true);
        SetIdMess((eMcIdMarkNo)(row + MARK_ROW_NO_DATA), TEXT_NO_DATA);
        SetIdColor((eMcIdMarkNo)(row + MARK_ROW_NO), 0x801E1C1E);
        return;
    }
    SetIdDisp((eMcIdMarkNo)(row + MARK_ROW), true);
    SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_NO_DATA), false);
    SetIdColor((eMcIdMarkNo)(row + MARK_ROW_NO), 0x80808080);
    u32 mess;
    if (stage) {
        u32 no = roomNo + TEXT_PLACE;
        mess = (stage - 1) * 16 + no;
    } else {
        mess = TEXT_PLACE_CASINO;
    }
    if (mess > TEXT_PLACE_CASINO) {
        mess = TEXT_PLACE_CASINO;
    }
    SetIdMess((eMcIdMarkNo)(row + MARK_ROW_PLACE), mess);
    SetIdScale((eMcIdMarkNo)(row + MARK_ROW_PLACE), 0.75f, 0.75f);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_HOUR), hour);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_MINUTE), minute);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_SECOND), second);
    f32 *pScale = Sys.m_Language == cSys::LANGUAGE_US ? scaleUS : scale;
    SetIdMess((eMcIdMarkNo)(row + MARK_ROW_LEVEL), level + TEXT_LEVEL);
    SetIdScale((eMcIdMarkNo)(row + MARK_ROW_LEVEL), pScale[level], 1.0f);
    if (clearNum) {
        SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_CLEAR_NUM), clearNum);
        SetIdMess((eMcIdMarkNo)(row + MARK_ROW_CLEAR), TEXT_CLEARED);
    } else {
        SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_CLEAR_NUM), false);
        SetIdMess((eMcIdMarkNo)(row + MARK_ROW_CLEAR), TEXT_EMPTY);
    }
}

int cMcSys::SetIdData(const char *path, bool unused) {
    eDvdId id = Dvd.ReadAlloc(path, &m_pIdData, SubScrHeap, DVD_ID_NONE, 0, 0, 0);
    if (m_pIdData) {
        while (Dvd.Check(id)) {
            Sleep(1);
        }
        IDManager->setIDData(ID_DATA_SAVE, (unsigned int *)m_pIdData);
        if (m_Id.initialize(ID_DATA_SAVE, ID_NO_NONE)) {
            m_Id.setPackedMessData(ID_DATA_SAVE, ID_NO_SAVE_MESS);
            m_Flag |= FLAG_DISP;
            return 1;
        }
    }
    return 0;
}

void cMcSys::ReleseIdData() {
    if (m_pIdData) {
        m_Id.release();
        IDManager->releaseIDData(ID_DATA_SAVE);
        cHeap *heap = &SubScrHeap;
        if (m_pIdData) {
            heap->free(m_pIdData);
        }
        m_pIdData = 0;
        m_Flag &= ~FLAG_DISP;
        m_Flag &= ~FLAG_GAME_MOVE;
    }
}

int cMcSys::DispInit(unsigned int kind) {
    char path[0x40];

    IDManager->getLocalFileName(path, "idsavecore", -1);
    if (!SetIdData(path, true)) {
        return 0;
    }
    if (kind == DISP_SAVE) {
        SetIdDisp(MARK_TITLE_SAVE, true);
        SetIdDisp(MARK_TITLE_LOAD, false);
    } else if (kind == DISP_LOAD) {
        SetIdDisp(MARK_TITLE_SAVE, false);
        SetIdDisp(MARK_TITLE_LOAD, true);
    }
    SetIdDisp(MARK_LIST, true);
    for (int i = 0; i < ROW_NUM; i++) {
        SetIdNumber((eMcIdMarkNo)(i + MARK_ROW_NO), i);
        SetIdDisp((eMcIdMarkNo)(i + MARK_ROW), false);
        SetIdDisp((eMcIdMarkNo)(i + MARK_ROW_NO_DATA), false);
    }
    SetIdDisp(MARK_FILTER, true);
    SetIdDisp(MARK_ROW_CURSOR, false);
    m_Id.restartAnim();
    if (kind == DISP_BOOT) {
        SetIdDisp(MARK_LIST, false);
        SetIdDisp(MARK_FILTER, false);
        SetIdDisp(MARK_14, false);
        SetIdDisp(MARK_TITLE_SAVE, false);
        SetIdDisp(MARK_TITLE_LOAD, false);
        SetIdScale(MARK_WINDOW, 1.0f, 1.4f);
        m_Id.getIDWork(MARK_WINDOW)->m_Y += 100.0f;
        m_Id.getIDWork(MARK_WINDOW_TEXT)->m_Y += 80.0f;
        m_Id.getIDWork(MARK_YES_POS)->m_Y += 125.0f;
        m_Id.getIDWork(MARK_NO_POS)->m_Y += 125.0f;
        m_Id.getIDWork(MARK_YES)->m_Y += 125.0f;
        m_Id.getIDWork(MARK_NO)->m_Y += 125.0f;
    } else {
        SetIdDisp(MARK_HELP0, true);
        SetIdDisp(MARK_HELP1, true);
        SetIdDisp(MARK_HELP2, true);
        SetIdDisp(MARK_HELP3, true);
        SetIdMess(MARK_HELP0, TEXT_HELP_DECIDE);
        SetIdMess(MARK_HELP1, TEXT_HELP_CANCEL);
        SetIdMess(MARK_HELP2, TEXT_HELP_DECIDE);
        SetIdMess(MARK_HELP3, TEXT_HELP_CANCEL);
    }
    return 1;
}

void cMcSys::SetIdMess(eMcIdMarkNo no, unsigned int mess) {
    if (m_Flag & FLAG_DISP) {
        m_Id.getIDWork(no)->m_MessageNo = mess;
        m_Id.showFamily(no);
        m_Id.setDispFamily(no, true);
    }
}

void cMcSys::SetIdWinMessSmall(unsigned int mess, int unused) {
    SetIdMess(MARK_SMALL_TEXT, mess);
    SetIdMess(MARK_SMALL_TEXT2, mess);
}

void cMcSys::SetIdWinMess(unsigned int mess, bool isFilter) {
    SetIdMess(MARK_WINDOW_TEXT, mess);
    m_Flag |= FLAG_FILTER;
}

void cMcSys::SetIdNumber(eMcIdMarkNo no, int num) {
    if (m_Flag & FLAG_DISP) {
        m_Id.getIDWork(no)->m_Number = num;
        m_Id.setDispFamily(no, true);
    }
}

void cMcSys::SetIdDisp(eMcIdMarkNo no, bool isDisp) {
    if (m_Flag & FLAG_DISP) {
        cIDWork *pWork = m_Id.getIDWork(no);
        bool isHide = isDisp != true;
        if (isHide) {
            pWork->hideFamily();
        } else {
            pWork->showFamily();
        }
        m_Id.setDispFamily(no, isDisp);
    }
}

void cMcSys::CopyIdWorldPos(eMcIdMarkNo to, eMcIdMarkNo from) {
    if (m_Flag & FLAG_DISP) {
        cIDWork *pTo = m_Id.getIDWork(to);
        cIDWork *pFrom = m_Id.getIDWork(from);
        pTo->m_X = pFrom->m_X;
        pTo->m_Y = pFrom->m_Y;
    }
}

void cMcSys::SetIdColor(eMcIdMarkNo no, unsigned int color) {
    if (m_Flag & FLAG_DISP) {
        m_Id.getIDWork(no)->m_Color.rgba = color;
    }
}

void cMcSys::SetIdScale(eMcIdMarkNo no, f32 x, f32 y) {
    if (m_Flag & FLAG_DISP) {
        m_Id.getIDWork(no)->m_ScaleX = x;
        m_Id.getIDWork(no)->m_ScaleY = y;
    }
}

void cMcSys::DispSet() {
}

void cMcSys::DispReset() {
}

void cMcSys::StopSet() {
}

void cMcSys::StopReset() {
}

void cMcSys::Sleep(int frames) {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK)) {
        for (int i = 0; i < frames; i++) {
            Move();
            Trans();
            GlobalTask.sleep(1);
        }
        if (m_Flag & FLAG_GAME_MOVE_ON) {
            m_Flag |= FLAG_GAME_MOVE;
        }
    }
}

void cMcSys::Move() {
    if (m_Flag & FLAG_DISP) {
        m_Id.move();
    }
    if (m_Flag & FLAG_GAME_MOVE) {
        Mc.Move();
    }
}

void cMcSys::Trans() {
    if (m_Flag & FLAG_DISP) {
        m_Id.trans();
    }
    if (m_Flag & FLAG_GAME_MOVE) {
        Mc.Trans();
    }
}

void cMcSys::GameTaskSuspend() {
}

void cMcSys::GameTaskSignal() {
}

u64 cMcSys::MakeCheckSum(GH_SAVE_WORK *pSave) {
    u64 sum = 0x9BE6FA3B72AFDA1DUL;
    u64 *p = (u64 *)pSave;
    while (p < (u64 *)((u8 *)pSave + GH_SAVE_WORK::CHECK_SIZE)) {
        sum ^= *p++;
    }
    return sum;
}

void cMcSys::ClockTimeInit() {
    memset(&m_NewClock, 0, sizeof(m_NewClock));
}

/* GUESS: the name. A clock as one number, the later one is the greater */
#define CLOCK_NUMBER(clock) \
    ((u64)(clock).year << 40 | (u64)(clock).month << 32 | (u64)(clock).day << 24 | (u64)(clock).hour << 16 | \
     (u64)(clock).minute << 8 | (u64)(clock).second)

int cMcSys::GetNewFile() {
    int no = 0;
    for (int i = 0; i < FILE_NUM; i++) {
        if (isFile(i)) {
            if (CLOCK_NUMBER(m_NewClock) < CLOCK_NUMBER(GetInfoDataAddr(i)->m_Clock)) {
                m_NewClock = GetInfoDataAddr(i)->m_Clock;
                no = i;
            }
        }
    }
    return no;
}

int cMcSys::ClockTimeCheck() {
    return (GetNewFile() + FILE_NUM - 1) % FILE_NUM;
}

GH_SAVE_WORK *cMcSys::GetInfoDataAddr(int no) {
    return (GH_SAVE_WORK *)(m_pInfo + no * INFO_SIZE);
}

int cMcSys::GetInfoSavePoint(int no) {
    return GetInfoDataAddr(no)->m_SavePoint;
}

void cMcSys::SetInfoSavePoint(int no, eSavePoint point) {
    GetInfoDataAddr(no)->m_SavePoint = point;
}

void cMcSys::GetInfoPlayTime(int no, int &hour, int &minute, int &second) {
    GetInfoPlayTime(GetInfoDataAddr(no), hour, minute, second);
}

void cMcSys::GetInfoPlayTime(GH_SAVE_WORK *pSave, int &hour, int &minute, int &second) {
    u32 time = pSave->m_Core.m_GlobalTime / 30;
    hour = time / 3600;
    if (hour > 99) {
        hour = 99;
    }
    minute = time / 60 % 60;
    second = time % 60;
}

void cMcSys::omakeStatusSet() {
    for (int i = 0; i < FILE_NUM; i++) {
        CheckOmakeFlag(i);
    }
}

void cMcSys::CheckOmakeFlag(int no) {
    CheckOmakeFlag(GetInfoDataAddr(no % FILE_NUM));
}

void cMcSys::CheckOmakeFlag(GH_SAVE_WORK *pSave) {
    if (pSave->m_Core.m_ClearNum) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_CLEAR) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR);
    }
    if (pSave->m_OmakeFlag & 0x2) {
        bitOn(&Sys.m_Flag584, 62);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_ALL_PAPER) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_ALL_PAPER);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_CLEAR_NORMAL) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_CLEAR_HARD) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_HARD);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_JUKE_BOX_0) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_0);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_JUKE_BOX_1) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_JUKE_BOX_2) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_2);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_JUKE_BOX_3) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_3);
    }
    if (pSave->m_OmakeFlag & GH_SAVE_WORK::OMAKE_BONUS_MOVIE) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_BONUS_MOVIE);
    }
    if (pSave->m_Core.m_ClearNum >= 99) {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_HARD);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_ALL_PAPER);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_HARD);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_0);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_2);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_3);
        bitOn(&Sys.m_Flag584, cSys::FLAG584_BONUS_MOVIE);
    }
}

void cMcSys::SetOmakeFlag(GH_SAVE_WORK *pSave) {
    if (pSave->m_Core.m_ClearNum) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_CLEAR;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_CLEAR;
    }
    if (bitCk(&Sys.m_Flag584, 62)) {
        pSave->m_OmakeFlag |= 0x2;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_ALL_PAPER)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_ALL_PAPER;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_CLEAR_NORMAL;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR_HARD)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_CLEAR_HARD;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_0)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_JUKE_BOX_0;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_JUKE_BOX_1;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_2)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_JUKE_BOX_2;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_3)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_JUKE_BOX_3;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_BONUS_MOVIE)) {
        pSave->m_OmakeFlag |= GH_SAVE_WORK::OMAKE_BONUS_MOVIE;
    }
}

s8 cMcSys::GetInfoGameLevel(int no) {
    return GetInfoDataAddr(no)->m_GameLevel;
}

void cMcSys::SetInfoGameLevel(int no, s8 level) {
    GetInfoDataAddr(no)->m_GameLevel = level;
}

u16 cMcSys::GetInfoRoomNum(int no) {
    return GetInfoDataAddr(no)->m_RoomNo;
}

void cMcSys::SetInfoRoomNum(int no, u16 room) {
    GetInfoDataAddr(no)->m_RoomNo = room;
}

u16 cMcSys::GetInfoClearNum(int no) {
    return GetInfoDataAddr(no)->m_ClearNum;
}

void cMcSys::SetInfoClearNum(int no, u16 num) {
    GetInfoDataAddr(no)->m_ClearNum = num;
}

int cMcSys::GetSaveFileIndex() {
    for (int i = FILE_NUM - 1; i >= 0; i--) {
        if (GetInfoSavePoint(i) != SAVE_POINT_NONE) {
            return i + 1;
        }
    }
    return 0;
}

int cMcSys::isNewSave() {
    if (!(m_Flag & FLAG_SAVE)) {
        return 1;
    }
    return McPort.m_Free >= FILE_CLUSTER;
}
