#include <new>
#include "cMcLoad.h"
#include "cHeap.h"
#include "classFADE.h"
#include "cMc.h"
#include "cMcPort.h"
#include "cSnd.h"
#include "memory.h"
#include "pad.h"
#include "string.h"
#include "Sys.h"

cMcLoad McLoad;

void cMcLoad::Initialize() {
    cMcSys::Initialize();
    m_Flag |= FLAG_LOAD;
    workInit();
}

void cMcLoad::End() {
    if (m_pInfo) {
        RoomHeap.free(m_pInfo);
    }
    if (m_pSave) {
        RoomHeap.free(m_pSave);
    }
    cMcSys::End();
}

void cMcLoad::workInit() {
    m_Error = ERROR_NONE;
    m_IsYes = 0;
    setEnd(0);
    field_0x0d = 0;
    m_pInfo = 0;
    m_pSave = 0;
    m_Count = 0;
    clearInfo();
    setMess(MESS_CHECK);
    m_pInfo = (u8 *)_MemoryAlloc(INFO_SIZE * FILE_NUM, 0x40, RoomHeap);
    if (!m_pInfo) {
        setEnd(1);
        return;
    }
    memset(m_pInfo, 0, INFO_SIZE * FILE_NUM);
    for (int i = 0; i < FILE_NUM; i++) {
        SetInfoSavePoint(i, SAVE_POINT_NONE);
    }
    m_pSave = (GH_SAVE_WORK *)_MemoryAlloc(SAVE_SIZE, 0x80, RoomHeap);
    if (!m_pSave) {
        setEnd(1);
        return;
    }
    setStep(STEP_SLOT_CHECK);
}

void cMcLoad::Main() {
    Initialize();
    m_Mode = MODE_INIT;
    while (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK)) {
        switch (m_Mode) {
        case MODE_INIT:
            modeInit();
            break;
        case MODE_FADE_IN_WAIT:
            modeFadeInWait();
            break;
        case MODE_MAIN:
            modeMain();
            break;
        case MODE_FADE_OUT_WAIT:
            modeFadeOutWait();
            break;
        case MODE_EXIT:
            modeExit();
            break;
        }
        Sleep(1);
    }
}

void cMcLoad::modeInit() {
    Fade.start(0, 10, FADE_BLEND_NORMAL, 0, 0xFF000000, 10);
    m_Mode = MODE_FADE_IN_WAIT;
}

void cMcLoad::modeFadeInWait() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    DispSet();
    if (!DispInit(DISP_LOAD)) {
        m_Mode = MODE_FADE_OUT_WAIT;
        return;
    }
    Fade.start(0, 10, FADE_BLEND_NORMAL, 0xFF000000, 0, 10);
    m_Mode = MODE_MAIN;
}

void cMcLoad::modeMain() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    Control();
    if (m_IsEnd == 1) {
        Fade.start(0, 10, FADE_BLEND_NORMAL, 0, 0xFF000000, 10);
        m_Mode = MODE_FADE_OUT_WAIT;
    }
}

void cMcLoad::modeFadeOutWait() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    DispReset();
    End();
    m_Mode = MODE_EXIT;
}

void cMcLoad::modeExit() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    StopReset();
    bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK);
}

void cMcLoad::Control() {
    switch (m_Step) {
    case STEP_SLOT_CHECK:
        slotCheck();
        break;
    case STEP_FILE_CHECK:
        fileCheck();
        break;
    case STEP_FILE_LOAD:
        fileLoad();
        break;
    case STEP_LOAD_MENU:
        loadMenu();
        break;
    case STEP_READ_CHOISE:
        readChoise();
        break;
    case STEP_READ_FILE:
        readFile();
        break;
    case STEP_COMPLETE:
        complete();
        break;
    case STEP_ERROR:
        errorProc();
        break;
    }
    SetDisp();
}

void cMcLoad::slotCheck() {
    int ret;

    switch (m_SubStep) {
    case SLOT_START:
        setMess(MESS_CHECK);
        clearInfo();
        m_Retry = 0;
    case SLOT_INFO:
        ret = McPort.GetInfo(false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = SLOT_INFO_WAIT;
        break;
    case SLOT_INFO_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (GetInfoCheck(ret)) {
            case CHECK_NO_FORMAT:
                m_Retry++;
                if (m_Retry >= RETRY_NUM) {
                    m_Error = ERROR_NO_FILE;
                } else {
                    m_SubStep = SLOT_INFO;
                }
                break;
            case CHECK_OK:
            case CHECK_CHANGED:
                if (McPort.m_Type != sceMcTypePS2) {
                    setError(ERROR_NO_CARD);
                    return;
                }
                if (!McPort.m_IsFormat) {
                    setError(ERROR_NO_FILE);
                    return;
                }
                setStep(STEP_FILE_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}

void cMcLoad::fileCheck() {
    int ret;

    switch (m_SubStep) {
    case FILE_SEARCH:
    /* FAKE: the jumps to this place, for the next file in the same frame; with a loop, or with the block in a function, the code of the game is not the same */
    next:
        McPort.SetDirName(m_CheckNo);
        ret = McPort.SearchFile(McPort.m_DirName, false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = FILE_SEARCH_WAIT;
    case FILE_SEARCH_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (SearchFileCheck(ret)) {
            case CHECK_OK:
                ret = McPort.GetFileSizeCmd("icon.sys", false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = FILE_SIZE_WAIT;
                break;
            case CHECK_NO_FILE:
                m_CheckNo++;
                if (m_CheckNo < FILE_NUM) {
                    goto next;
                }
                setStep(STEP_FILE_LOAD);
                if (!isFile(-1)) {
                    m_Error = ERROR_NO_FILE;
                    clearLastNo();
                    setStep(STEP_ERROR);
                }
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    case FILE_SIZE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (SearchFileCheck(ret)) {
            case CHECK_OK:
                if (McPort.m_Dir[0].FileSizeByte == ICON_SYS_SIZE) {
                    m_IsFile.on(m_CheckNo);
                }
            case CHECK_NO_FILE:
                m_CheckNo++;
                if (m_CheckNo < FILE_NUM) {
                    goto next;
                }
                setStep(STEP_FILE_LOAD);
                if (!isFile(-1)) {
                    m_Error = ERROR_NO_FILE;
                    clearLastNo();
                    setStep(STEP_ERROR);
                }
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}

void cMcLoad::fileLoad() {
    int ret;

    switch (m_SubStep) {
    case READ_OPEN:
    /* FAKE: the jumps to this place, for the next file in the same frame; with a loop, or with the block in a function, the code of the game is not the same */
    next:
        for (;;) {
            if (m_LoadNo >= FILE_NUM) {
                if (!isFile(-1)) {
                    m_Error = ERROR_NO_FILE;
                    clearLastNo();
                    setStep(STEP_ERROR);
                    return;
                }
                setStep(STEP_LOAD_MENU);
                if (Mc.m_TopNo == -1) {
                    m_TopNo = ClockTimeCheck();
                    m_CursorNo = 1;
                } else {
                    m_TopNo = Mc.m_TopNo;
                    m_CursorNo = Mc.m_CursorNo;
                }
                if (m_TopNo == FILE_NUM - 1) {
                    m_TopNo = 0;
                    m_CursorNo = 0;
                    return;
                }
                if (m_TopNo >= FILE_NUM - 2) {
                    m_CursorNo = m_TopNo - (FILE_NUM - 4);
                    m_TopNo = FILE_NUM - 3;
                }
                return;
            }
            if (isFile(m_LoadNo) == true) {
                break;
            }
            m_LoadNo++;
        }
        McPort.SetDirName(m_LoadNo);
        ret = McPort.ReadOpen(McPort.m_DirName, false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = READ_OPEN_WAIT;
        break;
    case READ_OPEN_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (ReadOpenCheck(ret)) {
            case CHECK_OK:
                m_Fd = ret;
                ret = McPort.ReadFile(m_Fd, GetInfoDataAddr(m_LoadNo), INFO_SIZE, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = READ_WAIT;
                break;
            case CHECK_NO_FILE:
                m_IsFile.off(m_LoadNo);
                goto next;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    case READ_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (ReadFileCheck(ret)) {
            case CHECK_OK:
                ret = McPort.FileClose(m_Fd, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = READ_CLOSE_WAIT;
                break;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    case READ_CLOSE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (ReadFileCloseCheck(ret)) {
            case CHECK_OK:
                if (GetInfoDataAddr(m_LoadNo)->m_Version != 0.1f) {
                    memset(GetInfoDataAddr(m_LoadNo), 0, INFO_SIZE);
                    SetInfoSavePoint(m_LoadNo, SAVE_POINT_NONE);
                    m_IsFile.off(m_LoadNo);
                }
                m_LoadNo++;
                goto next;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}

void cMcLoad::loadMenu() {
    int ret;
    int move = 0;

    switch (m_SubStep) {
    case MENU_START:
        setMess(MESS_NONE);
        SetPrintSaveData(m_TopNo, 0);
        m_SubStep = MENU_CONNECT;
    case MENU_CONNECT:
        ret = McPort.GetConnect(false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = MENU_CONNECT_WAIT;
    case MENU_CONNECT_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (GetInfoCheck(ret) == CHECK_OK) {
                m_SubStep = MENU_CONNECT;
            } else {
                m_SubStep = MENU_CARD_CHANGED;
                return;
            }
        }
        break;
    case MENU_CARD_CHANGED:
        if (McPort.CheckCommand(&ret) == true) {
            setStep(STEP_SLOT_CHECK);
        }
        return;
    case MENU_DECIDED:
        if (McPort.CheckCommand(&ret) == true) {
            McPort.SetDirName(getFileNo());
            setStep(STEP_READ_CHOISE);
        }
        return;
    }
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        if (isFile(getFileNo()) == true) {
            Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
            m_SubStep = MENU_DECIDED;
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_BEEP, -1, -1, 0, 0);
        }
    } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
        Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
        setError(ERROR_NONE);
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_UP) {
        Snd.SeCall(SE_BLK_CORE, SE_CURSOR, -1, -1, 0, 0);
        if (m_CursorNo > 0) {
            m_CursorNo--;
        } else {
            m_TopNo--;
            if (m_TopNo < 0) {
                m_TopNo = FILE_NUM - ROW_NUM;
                m_CursorNo = ROW_NUM - 1;
            }
            move = 1;
        }
    } else if (Sys.m_Key.m_Onon & KEY_CURSOR_DOWN) {
        Snd.SeCall(SE_BLK_CORE, SE_CURSOR, -1, -1, 0, 0);
        if (m_CursorNo < ROW_NUM - 1) {
            m_CursorNo++;
        } else {
            m_TopNo++;
            if (m_TopNo > FILE_NUM - ROW_NUM) {
                m_TopNo = 0;
                m_CursorNo = 0;
            }
            move = -1;
        }
    }
    SetIdDisp(MARK_ROW_CURSOR, true);
    CopyIdWorldPos(MARK_ROW_CURSOR, MARK_ROW_POS);
    SetPrintSaveData(m_TopNo, move);
}

void cMcLoad::readChoise() {
    int ret;

    switch (m_SubStep) {
    case MENU_START:
        setMess(MESS_LOAD_CHOICE);
        m_IsYes = 1;
        m_SubStep = MENU_CONNECT;
    case MENU_CONNECT:
        ret = McPort.GetConnect(false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = MENU_CONNECT_WAIT;
    case MENU_CONNECT_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (GetInfoCheck(ret) == CHECK_OK) {
                m_SubStep = MENU_CONNECT;
            } else {
                m_SubStep = MENU_CARD_CHANGED;
                return;
            }
        }
        break;
    case MENU_CARD_CHANGED:
        if (McPort.CheckCommand(&ret) == true) {
            setStep(STEP_SLOT_CHECK);
        }
        return;
    case MENU_DECIDED:
        if (McPort.CheckCommand(&ret) == true) {
            if (m_IsYes == 1) {
                setMess(MESS_LOAD);
                setStep(STEP_READ_FILE);
            } else {
                setStep(STEP_LOAD_MENU);
            }
        }
        return;
    }
    if (Sys.m_Key.m_Onon & (KEY_CURSOR_LEFT | KEY_CURSOR_RIGHT)) {
        Snd.SeCall(SE_BLK_CORE, SE_CURSOR, -1, -1, 0, 0);
        m_IsYes = m_IsYes != 1;
    } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        if (m_IsYes == 1) {
            Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
        }
        m_SubStep = MENU_DECIDED;
    } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
        Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
        m_IsYes = 0;
        m_SubStep = MENU_DECIDED;
    }
}

void cMcLoad::readFile() {
    int ret;

    m_Count++;
    switch (m_SubStep) {
    case READ_OPEN:
        setMess(MESS_LOAD);
        ret = McPort.ReadOpen(McPort.m_DirName, false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = READ_OPEN_WAIT;
    case READ_OPEN_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (ReadOpenCheck(ret) == CHECK_OK) {
                m_Fd = ret;
                ret = McPort.ReadFile(m_Fd, m_pSave, SAVE_SIZE, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = READ_WAIT;
            } else {
                setError(ERROR_READ);
            }
        }
        break;
    case READ_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (ReadFileCheck(ret) == CHECK_OK) {
                ret = McPort.FileClose(m_Fd, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = READ_CLOSE_WAIT;
            } else {
                setError(ERROR_READ);
            }
        }
        break;
    case READ_CLOSE_WAIT:
        if (m_Count < 20) {
            return;
        }
        if (McPort.CheckCommand(&ret) == true) {
            if (ReadFileCloseCheck(ret) == CHECK_OK && m_pSave->m_CheckSum == MakeCheckSum(m_pSave) && m_pSave->m_Version == 0.1f) {
                setStep(STEP_COMPLETE);
            } else {
                setError(ERROR_READ);
            }
        }
        break;
    }
}

void cMcLoad::complete() {
    switch (m_SubStep) {
    case COMPLETE_START:
        Mc.m_TopNo = m_TopNo;
        Mc.m_CursorNo = m_CursorNo;
        m_Count = 90;
        setMess(MESS_LOAD_END);
        bitOn(Sys.m_Flag584, cSys::FLAG584_MC_FILE);
        bitOff(Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
        m_SubStep = COMPLETE_WAIT;
    case COMPLETE_WAIT:
        if (m_Count == 0 || (m_Count < 80 && (Sys.m_Key.m_Push & (KEY_MENU_DECIDE2 | KEY_MENU_DECIDE | KEY_MENU_CANCEL)))) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_LOADED);
            setLoadData();
            setEnd(1);
        } else {
            m_Count--;
        }
        break;
    }
}

void cMcLoad::errorProc() {
    int ret;

    switch (m_SubStep) {
    case ASK_START:
        m_IsYes = 0;
        if (m_Error != ERROR_NONE) {
            for (int i = 0; i < ROW_NUM; i++) {
                SetIdDisp((eMcIdMarkNo)(i + MARK_ROW), false);
            }
        }
        m_SubStep = ASK_TEXT;
        switch (m_Error) {
        case ERROR_READ:
            setMess(MESS_LOAD_ERROR);
            break;
        case ERROR_NO_FILE:
            setMess(MESS_NO_FILE);
            break;
        case ERROR_NO_CARD:
        default:
            m_SubStep = ASK_ANSWER;
            break;
        }
    case ASK_TEXT:
        if (Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) {
            m_IsYes = 0;
            if (m_Error == ERROR_READ) {
                setStep(STEP_SLOT_CHECK);
            } else {
                m_SubStep = ASK_ANSWER;
            }
        }
        break;
    case ASK_ANSWER:
        if (m_Error == ERROR_NO_CARD) {
            setMess(MESS_NO_CARD);
        } else {
            setMess(MESS_CANCEL);
        }
        if (Sys.m_Key.m_Onon & (KEY_CURSOR_LEFT | KEY_CURSOR_RIGHT)) {
            Snd.SeCall(SE_BLK_CORE, SE_CURSOR, -1, -1, 0, 0);
            m_IsYes = m_IsYes != 1;
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_IsYes == 1) {
                Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
                setEnd(1);
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
                m_SubStep = ASK_RETRY;
            }
        }
        break;
    case ASK_RETRY:
        m_SubStep = ASK_RETRY_WAIT;
    case ASK_RETRY_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            setStep(STEP_SLOT_CHECK);
        }
        break;
    }
}

void cMcLoad::setLoadData() {
    *(SAVE_BLOCK<CORE_SAVE> *)&SaveManager()->m_Core = *(SAVE_BLOCK<CORE_SAVE> *)&m_pSave->m_Core;
    *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&SaveManager()->m_Room = *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&m_pSave->m_Room;
    *(SAVE_BLOCK<CHECK_POINT> *)&SaveManager()->m_CheckPoint = *(SAVE_BLOCK<CHECK_POINT> *)&m_pSave->m_CheckPoint;
    bitOn(Sys.m_Flag584, cSys::FLAG584_LOAD_DATA);
    CheckOmakeFlag(m_pSave);
    SaveManager()->getCheckPoint(true);
}

int cMcLoad::ASyncCommandCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return 1;
    }
    switch (ret) {
    case -200:
    case -210:
    case -100:
    case -91:
        m_Error = ERROR_COMMAND;
        break;
    default:
        m_Error = ERROR_COMMAND;
        break;
    }
    clearLastNo();
    return 0;
}

int cMcLoad::GetInfoCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResChangedCard:
        return CHECK_CHANGED;
    case sceMcResNoFormat:
        return CHECK_NO_FORMAT;
    case sceMcResFullDevice:
    default:
        m_Error = ERROR_NO_CARD;
        clearLastNo();
        return CHECK_ERROR;
    }
}

int cMcLoad::SearchFileCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret > 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResSucceed:
    case sceMcResNoEntry:
    case sceMcResNotEmpty:
        return CHECK_NO_FILE;
    case sceMcResNoFormat:
        m_Error = ERROR_NO_FILE;
        break;
    case sceMcResChangedCard:
    case sceMcResFullDevice:
    case sceMcResDeniedPermit:
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}

int cMcLoad::ReadOpenCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
        m_Error = ERROR_NO_FILE;
        return CHECK_NO_FORMAT;
    case sceMcResNoEntry:
    case sceMcResDeniedPermit:
    case sceMcResUpLimitHandle:
        m_Error = ERROR_READ;
        return CHECK_NO_FILE;
    case sceMcResFullDevice:
        m_Error = ERROR_FULL;
        break;
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}

int cMcLoad::ReadFileCloseCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
        m_Error = ERROR_NO_FILE;
        return CHECK_NO_FORMAT;
    case sceMcResNoEntry:
        m_Error = ERROR_READ;
        break;
    case sceMcResDeniedPermit:
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}

int cMcLoad::ReadFileCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
        m_Error = ERROR_NO_FILE;
        return CHECK_NO_FORMAT;
    case sceMcResFullDevice:
        m_Error = ERROR_READ;
        break;
    case sceMcResNoEntry:
        m_Error = ERROR_READ;
        break;
    case sceMcResDeniedPermit:
        m_Error = ERROR_READ;
        break;
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}
