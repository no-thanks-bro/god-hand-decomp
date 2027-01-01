#include <new>
#include "cMcSave.h"
#include "cDoor.h"
#include "cDvd.h"
#include "cEvent.h"
#include "cGame.h"
#include "cHeap.h"
#include "classFADE.h"
#include "cMc.h"
#include "cMcPort.h"
#include "cSnd.h"
#include "memory.h"
#include "pad.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"

cMcSave McSave;

void cMcSave::Initialize() {
    cMcSys::Initialize();
    m_Flag |= FLAG_SAVE;
    workInit();
}

void cMcSave::End() {
    if (m_pCheck) {
        RoomHeap.free(m_pCheck);
    }
    if (m_pSave) {
        RoomHeap.free(m_pSave);
    }
    if (m_pInfo) {
        RoomHeap.free(m_pInfo);
    }
    if (m_pMcFile) {
        RoomHeap.free(m_pMcFile);
    }
    cMcSys::End();
}

void cMcSave::workInit() {
    m_Error = ERROR_NONE;
    m_IsYes = 0;
    setEnd(0);
    field_0x0d = 0;
    m_SaveRetry = 0;
    m_Count = 0;
    m_pInfo = 0;
    m_pMcFile = 0;
    Game.setReleaseActiveHeap(0);
    while (!Game.isReleaseActiveHeap()) {
        Sleep(1);
    }
    m_pInfo = (u8 *)_MemoryAlloc(INFO_SIZE * FILE_NUM, 0x40, RoomHeap);
    if (!m_pInfo) {
        setEnd(1);
        return;
    }
    m_pSave = (GH_SAVE_WORK *)_MemoryAlloc(SAVE_SIZE, 0x80, RoomHeap);
    if (!m_pSave) {
        setEnd(1);
        return;
    }
    m_pCheck = (GH_SAVE_WORK *)_MemoryAlloc(SAVE_SIZE, 0x80, RoomHeap);
    if (!m_pCheck) {
        setEnd(1);
        return;
    }
    clearInfo();
    setStep(STEP_SLOT_CHECK);
}

int cMcSave::iconDataLoad() {
    eDvdId id;

    id = Dvd.ReadAlloc("etc/McFile.dat", (void **)&m_pMcFile, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    while (Dvd.Check(id)) {
        Sleep(1);
    }
    if (!m_pMcFile) {
        return 0;
    }
    m_pIcon[0] = (u8 *)(m_pMcFile[1] + (u32)m_pMcFile);
    m_pIconSys = (u8 *)(m_pMcFile[2] + (u32)m_pMcFile);
    m_IconSize[0] = ICON_SIZE;
    return 1;
}

void cMcSave::Main() {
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

void cMcSave::modeInit() {
    Fade.start(0, 10, FADE_BLEND_NORMAL, 0, 0xFF000000, 10);
    m_Mode = MODE_FADE_IN_WAIT;
}

void cMcSave::modeFadeInWait() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    DispSet();
    if (!iconDataLoad()) {
        m_Mode = MODE_FADE_OUT_WAIT;
        return;
    }
    if (!DispInit(DISP_SAVE)) {
        m_Mode = MODE_FADE_OUT_WAIT;
        return;
    }
    Fade.start(0, 10, FADE_BLEND_NORMAL, 0xFF000000, 0, 10);
    m_Mode = MODE_MAIN;
}

void cMcSave::modeMain() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    Control();
    if (m_IsEnd == 1) {
        Fade.start(0, 10, FADE_BLEND_NORMAL, 0, 0xFF000000, 10);
        m_Mode = MODE_FADE_OUT_WAIT;
    }
}

void cMcSave::modeFadeOutWait() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    DispReset();
    End();
    m_Mode = MODE_EXIT;
}

void cMcSave::modeExit() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    StopReset();
    bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK);
}

void cMcSave::Control() {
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
    case STEP_FORMAT_MENU:
        formatMenu();
        break;
    case STEP_FORMAT_PROC:
        formatProc();
        break;
    case STEP_FORMAT_COMPLETE:
        formatComplete();
        break;
    case STEP_SAVE_MENU:
        saveMenu();
        break;
    case STEP_WRITE_CHOISE:
        writeChoise();
        break;
    case STEP_OVER_WRITE_CHOISE:
        overWriteChoise();
        break;
    case STEP_DELETE_FILE:
        deleteFile();
        break;
    case STEP_WRITE_FILE:
        writeFile();
        break;
    case STEP_WRITE_ICON_DATA:
        writeIconData();
        break;
    case STEP_WRITE_CHECK:
        writeCheck();
        break;
    case STEP_WRITE_ICON_SYS:
        writeIconSys();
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

void cMcSave::slotCheck() {
    int ret;

    m_Count++;
    switch (m_SubStep) {
    case SLOT_START:
        setMess(MESS_CHECK);
        ClockTimeInit();
        clearInfo();
        m_Count = 0;
        m_SaveRetry = 0;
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
            case CHECK_OK:
            case CHECK_CHANGED:
                if (McPort.m_Type != sceMcTypePS2) {
                    setError(ERROR_NO_CARD);
                    return;
                }
                if (!McPort.m_IsFormat) {
                    m_SaveRetry++;
                    if (m_SaveRetry >= RETRY_NUM) {
                        setStep(STEP_SAVE_MENU);
                        return;
                    }
                    m_SubStep = SLOT_INFO;
                    return;
                }
                setStep(STEP_FILE_CHECK);
                break;
            case CHECK_NO_FORMAT:
                m_SaveRetry++;
                if (m_SaveRetry >= RETRY_NUM) {
                    setStep(STEP_SAVE_MENU);
                } else {
                    m_SubStep = SLOT_INFO;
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

void cMcSave::fileCheck() {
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
                if (McPort.m_Free < FILE_CLUSTER && !isFile(-1)) {
                    m_Error = ERROR_FULL;
                    clearLastNo();
                    setStep(STEP_ERROR);
                }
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
                if (McPort.m_Free < FILE_CLUSTER && !isFile(-1)) {
                    m_Error = ERROR_FULL;
                    clearLastNo();
                    setStep(STEP_ERROR);
                }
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
    }
}

void cMcSave::fileLoad() {
    int ret;

    switch (m_SubStep) {
    case READ_OPEN:
    /* FAKE: the jumps to this place, for the next file in the same frame; with a loop, or with the block in a function, the code of the game is not the same */
    next:
        for (;;) {
            if (m_LoadNo >= FILE_NUM) {
                setStep(STEP_SAVE_MENU);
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
            switch (McSave.ReadOpenCheck(ret)) {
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
            switch (McSave.ReadFileCheck(ret)) {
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

void cMcSave::formatMenu() {
    int ret;

    switch (m_SubStep) {
    case MENU_START:
        setMess(MESS_FORMAT_CHOICE);
        m_SubStep = MENU_CONNECT;
        m_IsYes = 0;
    case MENU_CONNECT:
        ret = McPort.GetConnect(false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = MENU_CONNECT_WAIT;
    case MENU_CONNECT_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (GetInfoCheck(ret)) {
            case CHECK_NO_FORMAT:
                m_SubStep = MENU_CONNECT;
                break;
            case CHECK_OK:
                if (!McPort.m_IsFormat) {
                    m_SubStep = MENU_CONNECT;
                } else {
                    m_SubStep = MENU_CARD_CHANGED;
                }
                break;
            default:
                m_SubStep = MENU_CARD_CHANGED;
                return;
            }
        }
        break;
    case MENU_CARD_CHANGED:
        if (McPort.CheckCommand(&ret) == true) {
            setStep(STEP_ERROR);
        }
        return;
    case MENU_DECIDED:
        if (McPort.CheckCommand(&ret) == true) {
            setStep(STEP_FORMAT_PROC);
        }
        return;
    case MENU_CANCELED:
        if (McPort.CheckCommand(&ret) == true) {
            setStep(STEP_SAVE_MENU);
        }
        return;
    }
    if (Sys.m_Key.m_Onon & (KEY_CURSOR_LEFT | KEY_CURSOR_RIGHT)) {
        Snd.SeCall(SE_BLK_CORE, SE_CURSOR, -1, -1, 0, 0);
        m_IsYes = m_IsYes != 1;
    } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        if (m_IsYes == 1) {
            Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
            m_SubStep = MENU_DECIDED;
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
            m_SubStep = MENU_CANCELED;
        }
    } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
        Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
        m_IsYes = 0;
        m_SubStep = MENU_CANCELED;
    }
}

void cMcSave::formatProc() {
    int ret;

    m_Count++;
    switch (m_SubStep) {
    case FORMAT_START:
        setMess(MESS_FORMAT);
        clearInfo();
        ret = McPort.Format(false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = FORMAT_WAIT;
    case FORMAT_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (FormatCheck(ret) == CHECK_OK) {
                ret = McPort.GetInfo(false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = FORMAT_INFO_WAIT;
            } else {
                setStep(STEP_ERROR);
            }
        }
        break;
    case FORMAT_INFO_WAIT:
        if (m_Count < 160) {
            return;
        }
        if (McPort.CheckCommand(&ret) == true) {
            setMess(MESS_NONE);
            switch (GetInfoCheck(ret)) {
            case CHECK_OK:
                if (!McPort.m_IsFormat) {
                    setError(ERROR_FORMAT);
                    return;
                }
                setStep(STEP_WRITE_FILE);
                setMess(MESS_SAVE);
                break;
            case CHECK_CHANGED:
            case CHECK_NO_FORMAT:
                m_Error = ERROR_FORMAT;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}

void cMcSave::formatComplete() {
    int ret;

    switch (m_SubStep) {
    case MENU_START:
        setMess(MESS_FORMAT_END);
        m_Count = 90;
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
            setStep(STEP_SAVE_MENU);
            m_TopNo = 0;
            m_CursorNo = 0;
        }
        return;
    }
    if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Count == 0) {
        Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
        m_SubStep = MENU_DECIDED;
    } else {
        m_Count--;
    }
}

void cMcSave::saveMenu() {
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
            if (m_SaveRetry >= RETRY_NUM) {
                setStep(STEP_FORMAT_MENU);
            } else if (isFile(getFileNo()) == true) {
                setStep(STEP_OVER_WRITE_CHOISE);
            } else if (McPort.m_Free >= FILE_CLUSTER) {
                setStep(STEP_WRITE_CHOISE);
            } else {
                setError(ERROR_FULL);
            }
        }
        return;
    }
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
        m_SubStep = MENU_DECIDED;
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

void cMcSave::writeChoise() {
    int ret;

    switch (m_SubStep) {
    case MENU_START:
        setMess(MESS_SAVE_CHOICE);
        m_SubStep = MENU_CONNECT;
        m_IsYes = 0;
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
                setStep(STEP_WRITE_FILE);
                setMess(MESS_SAVE);
            } else {
                setStep(STEP_SAVE_MENU);
            }
        }
        return;
    }
    if (m_SubStep == MENU_DECIDED) {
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

void cMcSave::overWriteChoise() {
    int ret;

    switch (m_SubStep) {
    case MENU_START:
        setMess(MESS_OVER_WRITE_CHOICE);
        m_SubStep = MENU_CONNECT;
        m_IsYes = 0;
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
                setStep(STEP_DELETE_FILE);
                setMess(MESS_SAVE);
            } else {
                setStep(STEP_SAVE_MENU);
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

void cMcSave::deleteFile() {
    int ret;

    switch (m_SubStep) {
    case DELETE_START:
        setMess(MESS_SAVE);
        ret = McPort.DeleteFile("icon.sys", false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = DELETE_WAIT;
    case DELETE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (DeleteFileCheck(ret) == CHECK_OK) {
                setStep(STEP_WRITE_FILE);
            } else {
                setStep(STEP_ERROR);
            }
        }
        break;
    }
}

void cMcSave::writeFile() {
    int ret;

    switch (m_SubStep) {
    case WRITE_SEARCH:
        setMess(MESS_SAVE);
        ret = McPort.SearchDir(McPort.m_DirName, false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = WRITE_SEARCH_WAIT;
    case WRITE_SEARCH_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (SearchFileCheck(ret)) {
            case CHECK_NO_FILE:
                ret = McPort.Mkdir(McPort.m_DirName, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = WRITE_DIR_WAIT;
                break;
            case CHECK_OK:
                ret = McPort.WriteOpen(McPort.m_DirName, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = WRITE_OPEN_WAIT;
                break;
            case CHECK_NO_FORMAT:
                m_Error = ERROR_WRITE;
            default:
                setStep(STEP_ERROR);
                return;
            }
        }
        break;
    case WRITE_DIR_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (MkdirCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            ret = McPort.WriteOpen(McPort.m_DirName, false);
            if (!ASyncCommandCheck(ret)) {
                setStep(STEP_ERROR);
                return;
            }
            m_SubStep = WRITE_OPEN_WAIT;
        }
        break;
    case WRITE_OPEN_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteOpenCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            makeSaveData();
            m_Fd = ret;
            ret = McPort.WriteFile(m_Fd, m_pSave, SAVE_SIZE, false);
            if (!ASyncCommandCheck(ret)) {
                setStep(STEP_ERROR);
                return;
            }
            m_SubStep = WRITE_WAIT;
        }
        break;
    case WRITE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteFileCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            ret = McPort.FileClose(m_Fd, false);
            if (!ASyncCommandCheck(ret)) {
                setStep(STEP_ERROR);
                return;
            }
            m_SubStep = WRITE_CLOSE_WAIT;
        }
        break;
    case WRITE_CLOSE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteFileCloseCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            setStep(STEP_WRITE_ICON_DATA);
        }
        break;
    }
    AddProgressCnt(0);
}

void cMcSave::writeIconData() {
    char name[0x40];
    int ret;

    switch (m_SubStep) {
    case ICON_DATA_START:
        m_IconNo = 0;
    case ICON_DATA_OPEN:
        sprintf(name, "%s%d.ico", "godh", m_IconNo);
        ret = McPort.WriteOpen(name, false);
        if (ASyncCommandCheck(ret)) {
            m_SubStep = ICON_DATA_OPEN_WAIT;
        } else {
            setStep(STEP_ERROR);
            return;
        }
        break;
    case ICON_DATA_OPEN_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteOpenCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            m_Fd = ret;
            ret = McPort.WriteFile(m_Fd, m_pIcon[m_IconNo], m_IconSize[m_IconNo], false);
            if (ASyncCommandCheck(ret)) {
                m_SubStep = ICON_DATA_WRITE_WAIT;
            } else {
                setStep(STEP_ERROR);
                return;
            }
        }
        break;
    case ICON_DATA_WRITE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteFileCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            ret = McPort.FileClose(m_Fd, false);
            if (ASyncCommandCheck(ret)) {
                m_SubStep = ICON_DATA_CLOSE_WAIT;
            } else {
                setStep(STEP_ERROR);
                return;
            }
        }
        break;
    case ICON_DATA_CLOSE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteFileCloseCheck(ret) == CHECK_OK) {
                m_IconNo++;
                if (m_IconNo >= ICON_NUM) {
                    setStep(STEP_WRITE_CHECK);
                    return;
                }
                m_SubStep = ICON_DATA_OPEN;
            } else {
                setStep(STEP_ERROR);
                return;
            }
        }
        break;
    }
    AddProgressCnt(m_IconNo + 1);
}

void cMcSave::writeCheck() {
    int ret;

    switch (m_SubStep) {
    case READ_OPEN:
        ret = McPort.ReadOpen(McPort.m_DirName, false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = READ_OPEN_WAIT;
    case READ_OPEN_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (ReadOpenCheck(ret) != CHECK_OK) {
                setError(ERROR_WRITE);
                return;
            }
            m_Fd = ret;
            ret = McPort.ReadFile(m_Fd, m_pCheck, SAVE_SIZE, false);
            if (!ASyncCommandCheck(ret)) {
                setStep(STEP_ERROR);
                return;
            }
            m_SubStep = READ_WAIT;
        }
        break;
    case READ_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (ReadFileCheck(ret) != CHECK_OK) {
                setError(ERROR_WRITE);
                return;
            }
            ret = McPort.FileClose(m_Fd, false);
            if (!ASyncCommandCheck(ret)) {
                setStep(STEP_ERROR);
                return;
            }
            m_SubStep = READ_CLOSE_WAIT;
        }
        break;
    case READ_CLOSE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (ReadFileCloseCheck(ret) != CHECK_OK) {
                setError(ERROR_WRITE);
                return;
            }
            if (saveDataCheck(m_pSave, m_pCheck, SAVE_SIZE)) {
                setStep(STEP_WRITE_ICON_SYS);
            } else {
                setError(ERROR_WRITE);
            }
            return;
        }
        break;
    }
    AddProgressCnt(4);
}

void cMcSave::writeIconSys() {
    int ret;

    switch (m_SubStep) {
    case ICON_SYS_OPEN:
        ret = McPort.WriteOpen("icon.sys", false);
        if (ASyncCommandCheck(ret)) {
            m_SubStep = ICON_SYS_OPEN_WAIT;
        } else {
            setStep(STEP_ERROR);
            return;
        }
        break;
    case ICON_SYS_OPEN_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteOpenCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            m_Fd = ret;
            ret = McPort.WriteFile(m_Fd, m_pIconSys, ICON_SYS_SIZE, false);
            if (ASyncCommandCheck(ret)) {
                m_SubStep = ICON_SYS_WRITE_WAIT;
            } else {
                setStep(STEP_ERROR);
                return;
            }
        }
        break;
    case ICON_SYS_WRITE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteFileCheck(ret) != CHECK_OK) {
                setStep(STEP_ERROR);
                return;
            }
            ret = McPort.FileClose(m_Fd, false);
            if (ASyncCommandCheck(ret)) {
                m_SubStep = ICON_SYS_CLOSE_WAIT;
            } else {
                setStep(STEP_ERROR);
                return;
            }
        }
        break;
    case ICON_SYS_CLOSE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            if (WriteFileCloseCheck(ret) == CHECK_OK) {
                setStep(STEP_COMPLETE);
            } else {
                setStep(STEP_ERROR);
            }
            return;
        }
        break;
    }
    AddProgressCnt(5);
}

void cMcSave::complete() {
    switch (m_SubStep) {
    case COMPLETE_START:
        SetPrintSaveDataSub(m_CursorNo, getFileNo(), m_pSave->m_SavePoint, m_Hour, m_Minute, m_Second, m_pSave->m_GameLevel,
                            m_pSave->m_RoomNo, m_pSave->m_ClearNum);
        clearLastNo();
        m_Count = 90;
        setMess(MESS_SAVE_END);
        bitOn(Sys.m_Flag584, cSys::FLAG584_MC_FILE);
        m_SubStep = COMPLETE_WAIT;
    case COMPLETE_WAIT:
        if (m_Count == 0 || (m_Count < 80 && (Sys.m_Key.m_Push & (KEY_MENU_DECIDE2 | KEY_MENU_DECIDE | KEY_MENU_CANCEL)))) {
            setEnd(1);
        } else {
            m_Count--;
        }
        break;
    }
}

void cMcSave::errorProc() {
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
        case ERROR_FULL:
            setMess(MESS_FULL);
            break;
        case ERROR_FORMAT:
            setMess(MESS_FORMAT_ERROR);
            break;
        case ERROR_READ:
            setMess(MESS_LOAD_ERROR);
            break;
        case ERROR_WRITE:
            setMess(MESS_SAVE_ERROR);
            break;
        case ERROR_NO_CARD:
        default:
            m_SubStep = ASK_ANSWER;
            break;
        }
    case ASK_TEXT:
        if (Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) {
            m_IsYes = 0;
            switch (m_Error) {
            case ERROR_READ:
            case ERROR_WRITE:
            case ERROR_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                m_SubStep = ASK_ANSWER;
                break;
            }
        }
        break;
    case ASK_ANSWER:
        if (m_Error == ERROR_NO_CARD) {
            setMess(MESS_NO_CARD_SAVE);
        } else {
            setMess(MESS_CANCEL_SAVE);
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
        if (McPort.CheckCommand(&ret) == true) {
            setStep(STEP_SLOT_CHECK);
        }
        break;
    }
}

void cMcSave::makeSaveData() {
    const DOOR_JUMP *pJump;

    SaveManager()->setCheckPoint(true, 0, 0);
    if (Sys.m_RoomNo == 0 || Sys.m_RoomNo == ROOM_RESULT) {
        pJump = Door.getCasinoJump();
    } else {
        pJump = Door.getJump();
    }
    SaveManager()->m_CheckPoint.m_Pos[0] = pJump->m_Pos[0];
    SaveManager()->m_CheckPoint.m_Pos[1] = pJump->m_Pos[1];
    SaveManager()->m_CheckPoint.m_Pos[2] = pJump->m_Pos[2];
    SaveManager()->m_CheckPoint.m_Ang[1] = pJump->m_AngY;
    SaveManager()->m_Core.m_RoomNo = pJump->m_RoomNo;
    SaveManager()->m_Core.m_LastRoomNo = Sys.m_RoomNo;
    memset(m_pSave, 0, SAVE_SIZE);
    if (Mc.m_SavePoint == 1) {
        *(SAVE_BLOCK<CORE_SAVE> *)&m_pSave->m_Core = *(SAVE_BLOCK<CORE_SAVE> *)&SaveManager()->m_Core;
        *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&m_pSave->m_Room = *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&SaveManager()->m_Room;
        *(SAVE_BLOCK<CHECK_POINT> *)&m_pSave->m_CheckPoint = *(SAVE_BLOCK<CHECK_POINT> *)&SaveManager()->m_CheckPoint;
        m_pSave->m_Core.m_GlobalTime = 0;
        m_pSave->m_Core.m_StageTime = 0;
        m_pSave->m_Core.m_RoomNo = 0x100;

        cRoomJump jump;
        cVec pos;
        jump.setTblAddr(Sys.m_pRoomJumpTbl);
        jump.setNextPos(m_pSave->m_Core.m_RoomNo, 0, &pos);
        m_pSave->m_CheckPoint.m_Pos[0] = pos.x;
        m_pSave->m_CheckPoint.m_Pos[1] = pos.y;
        m_pSave->m_CheckPoint.m_Pos[2] = pos.z;
        m_pSave->m_CheckPoint.m_Ang[1] = pos.w;
    } else {
        *(SAVE_BLOCK<CORE_SAVE> *)&m_pSave->m_Core = *(SAVE_BLOCK<CORE_SAVE> *)&SaveManager()->m_Core;
        *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&m_pSave->m_Room = *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&SaveManager()->m_Room;
        *(SAVE_BLOCK<CHECK_POINT> *)&m_pSave->m_CheckPoint = *(SAVE_BLOCK<CHECK_POINT> *)&SaveManager()->m_CheckPoint;
    }
    SetOmakeFlag(m_pSave);
    m_pSave->m_Version = 0.1f;
    int point = Mc.m_SavePoint;
    m_pSave->m_SavePoint = point;
    m_pSave->m_GameLevel = m_pSave->m_Core.m_Difficulty;
    if (Mc.m_SavePoint == 1) {
        m_pSave->m_RoomNo = m_pSave->m_Core.m_RoomNo;
    } else {
        u16 room;
        if ((Event.m_pReserve->m_Flag & (1 << EVENT_RESERVE::RESERVE_ON)) == 0) {
            room = pJump->m_RoomNo;
        } else {
            room = Event.m_pReserve->m_RoomNo;
        }
        m_pSave->m_RoomNo = room;
    }
    m_pSave->m_ClearNum = m_pSave->m_Core.m_ClearNum;
    if (!sceCdReadClock(&m_pSave->m_Clock) || m_pSave->m_Clock.stat) {
        ClockTimeInit();
        int no = GetNewFile();
        GH_SAVE_WORK *pSave = m_pSave;
        pSave->m_Clock = GetInfoDataAddr(no)->m_Clock;
        m_pSave->m_Clock.second++;
    }
    m_pSave->m_CheckSum = MakeCheckSum(m_pSave);
    makeIconSys();
}

void cMcSave::makeIconSys() {
    /* the digits as wide characters */
    const char *digit[10] = {"\202O", "\202P", "\202Q", "\202R", "\202S", "\202T", "\202U", "\202V", "\202W", "\202X"};
    int no = getFileNo() + 1;

    GetInfoPlayTime(m_pSave, m_Hour, m_Minute, m_Second);
    sprintf((char *)m_pIconSys + ICON_SYS_TITLE, "\202f\202n\202c\201@\202g\202`\202m\202c\201@%s%s\201@%s%s\201F%s%s\201F%s%s",
            digit[no / 10], digit[no % 10], digit[m_Hour / 10], digit[m_Hour % 10], digit[m_Minute / 10], digit[m_Minute % 10],
            digit[m_Second / 10], digit[m_Second % 10]);
}

int cMcSave::saveDataCheck(void *pData0, void *pData1, u32 size) {
    u32 byteNum = size % 4;
    u32 *pWord0 = (u32 *)pData0;
    u32 *pWord1 = (u32 *)pData1;
    for (u32 i = 0; i < size / 4; i++) {
        if (*pWord0++ != *pWord1++) {
            return 0;
        }
    }
    for (u32 i = 0; i < byteNum; i++) {
        if (*((u8 *)pWord0)++ != *((u8 *)pWord1)++) {
            return 0;
        }
    }
    return 1;
}

int cMcSave::ASyncCommandCheck(int ret) {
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

int cMcSave::GetInfoCheck(int ret) {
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

int cMcSave::SearchFileCheck(int ret) {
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
        return CHECK_NO_FORMAT;
    case sceMcResChangedCard:
    case sceMcResFullDevice:
    case sceMcResDeniedPermit:
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}

int cMcSave::ReadOpenCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
        return CHECK_NO_FORMAT;
    case sceMcResNoEntry:
    case sceMcResDeniedPermit:
    case sceMcResUpLimitHandle:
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

int cMcSave::WriteOpenCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResFullDevice:
        m_Error = ERROR_FULL;
        break;
    case sceMcResNoFormat:
    case sceMcResNoEntry:
    case sceMcResDeniedPermit:
    case sceMcResUpLimitHandle:
    default:
        m_Error = ERROR_WRITE;
        break;
    }
    return CHECK_ERROR;
}

int cMcSave::ReadFileCloseCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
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

int cMcSave::WriteFileCloseCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResNoEntry:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResDeniedPermit:
    default:
        m_Error = ERROR_WRITE;
        break;
    }
    return CHECK_ERROR;
}

int cMcSave::ReadFileCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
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

int cMcSave::FormatCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    m_Error = ERROR_FORMAT;
    return CHECK_ERROR;
}

int cMcSave::MkdirCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoEntry:
        return CHECK_OK;
    case sceMcResFullDevice:
        m_Error = ERROR_FULL;
        break;
    case sceMcResNoFormat:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResDeniedPermit:
    default:
        m_Error = ERROR_WRITE;
        break;
    }
    return CHECK_ERROR;
}

int cMcSave::WriteFileCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResFullDevice:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResNoEntry:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResDeniedPermit:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResFailReplace:
        m_Error = ERROR_WRITE;
        break;
    default:
        m_Error = ERROR_WRITE;
        break;
    }
    return CHECK_ERROR;
}

int cMcSave::DeleteFileCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoFormat:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResNoEntry:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResDeniedPermit:
        m_Error = ERROR_WRITE;
        break;
    case sceMcResFailReplace:
        m_Error = ERROR_WRITE;
        break;
    default:
        m_Error = ERROR_WRITE;
        break;
    }
    return CHECK_ERROR;
}
