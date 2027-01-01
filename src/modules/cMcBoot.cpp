#include <new>
#include "cMcBoot.h"
#include "bit.h"
#include "cHeap.h"
#include "cMcPort.h"
#include "cSnd.h"
#include "memory.h"
#include "include_asm.h"
#include "pad.h"
#include "Sys.h"

cMcBoot McBoot;

void cMcBoot::Initialize() {
    cMcSys::Initialize();
    m_Flag |= FLAG_BOOT;
    workInit();
}

void cMcBoot::End() {
    if (m_pInfo) {
        SubScrHeap.free(m_pInfo);
    }
    cMcSys::End();
}

void cMcBoot::workInit() {
    m_Error = ERROR_NONE;
    m_CheckNo = 0;
    m_IsYes = 0;
    setEnd(0);
    field_0x0d = 0;
    m_IsFree = 0;
    m_pInfo = 0;
    m_pInfo = (u8 *)_MemoryAlloc(INFO_SIZE * FILE_NUM, 0x40, SubScrHeap);
    if (!m_pInfo) {
        setEnd(1);
        return;
    }
    clearInfo();
    m_Count = 0;
    DispInit(DISP_BOOT);
    setStep(STEP_SLOT_CHECK);
}

void cMcBoot::Main() {
    Initialize();
    while (!McBoot.m_IsEnd) {
        Control();
        Sleep(1);
    }
    End();
}

void cMcBoot::Control() {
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
    case STEP_ERROR:
        errorProc();
        break;
    }
    SetDisp();
    m_Count++;
}

void cMcBoot::slotCheck() {
    int ret;

    switch (m_SubStep) {
    case SLOT_START:
        setMess(MESS_CHECK_BOOT);
        clearInfo();
        bitOff(Sys.m_Flag584, cSys::FLAG584_MC_FILE);
        m_IsFree = 0;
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
            case CHECK_OK:
            case CHECK_CHANGED:
                if (McPort.m_Type != sceMcTypePS2) {
                    setError(ERROR_NO_CARD);
                    return;
                }
                if (!McPort.m_IsFormat) {
                    m_Retry++;
                    if (m_Retry >= RETRY_NUM) {
                        setEnd(1);
                        waitCheck();
                    } else {
                        m_SubStep = SLOT_INFO;
                    }
                    return;
                }
                if (McPort.m_Free >= FILE_CLUSTER) {
                    m_IsFree = 1;
                    waitCheck();
                    setStep(STEP_FILE_CHECK);
                } else {
                    setStep(STEP_FILE_CHECK);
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

void cMcBoot::fileCheck() {
    int ret;

    switch (m_SubStep) {
    case SEARCH_START:
        m_SubStep = SEARCH_FILE;
        m_CheckNo = 0;
    case SEARCH_FILE:
    /* FAKE: the jumps to this place, for the next file in the same frame; with a loop, or with the block in a function, the code of the game is not the same */
    next:
        McPort.SetDirName(m_CheckNo);
        ret = McPort.SearchFile("icon.sys", false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = SEARCH_FILE_WAIT;
    case SEARCH_FILE_WAIT:
        if (McPort.CheckCommand(&ret) == true) {
            switch (SearchFileCheck(ret)) {
            case CHECK_OK:
                m_IsFile.on(m_CheckNo);
            case CHECK_NO_FILE:
                m_CheckNo++;
                if (m_CheckNo >= FILE_NUM) {
                    setStep(STEP_FILE_LOAD);
                    break;
                }
                m_SubStep = SEARCH_FILE;
                goto next;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}

void cMcBoot::fileLoad() {
    int ret;

    switch (m_SubStep) {
    case READ_OPEN:
    /* FAKE: the jumps to this place, for the next file in the same frame; with a loop, or with the block in a function, the code of the game is not the same */
    next:
        for (;;) {
            if (m_LoadNo >= FILE_NUM) {
                omakeStatusSet();
                if (isFile(-1)) {
                    bitOn(Sys.m_Flag584, cSys::FLAG584_MC_FILE);
                    if (!m_IsFree) {
                        setError(ERROR_FULL_FILE);
                        return;
                    }
                    setEnd(1);
                } else {
                    if (!m_IsFree) {
                        setError(ERROR_FULL);
                        return;
                    }
                    setEnd(1);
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
            switch (McBoot.ReadOpenCheck(ret)) {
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
            switch (McBoot.ReadFileCheck(ret)) {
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

void cMcBoot::errorProc() {
    switch (m_SubStep) {
    case ASK_START:
        m_SubStep = ASK_TEXT;
        m_IsYes = 0;
    case ASK_TEXT:
        switch (m_Error) {
        case ERROR_NO_CARD:
            setMess(MESS_NO_CARD_BOOT);
            break;
        case ERROR_FULL:
            setMess(MESS_FULL_BOOT);
            break;
        case ERROR_FULL_FILE:
            setMess(MESS_FULL_FILE_BOOT);
            break;
        }
        if (Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) {
            Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
            m_SubStep = ASK_ANSWER;
        }
        break;
    case ASK_ANSWER:
        setMess(MESS_CANCEL_BOOT);
        if (Sys.m_Key.m_Onon & (KEY_CURSOR_LEFT | KEY_CURSOR_RIGHT)) {
            Snd.SeCall(SE_BLK_CORE, SE_CURSOR, -1, -1, 0, 0);
            m_IsYes = m_IsYes != 1;
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_IsYes == 1) {
                Snd.SeCall(SE_BLK_CORE, SE_DECIDE, -1, -1, 0, 0);
                setEnd(1);
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
                setStep(STEP_SLOT_CHECK);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_CANCEL, -1, -1, 0, 0);
            m_IsYes = 0;
            setStep(STEP_SLOT_CHECK);
        }
        break;
    }
}

int cMcBoot::ASyncCommandCheck(int ret) {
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
    return 0;
}

int cMcBoot::GetInfoCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResChangedCard:
    case sceMcResNoFormat:
        return CHECK_CHANGED;
    case sceMcResDeniedPermit:
    default:
        m_Error = ERROR_NO_CARD;
        return CHECK_ERROR;
    }
}

int cMcBoot::SearchFileCheck(int ret) {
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

int cMcBoot::ReadOpenCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoEntry:
    case sceMcResDeniedPermit:
        m_Error = ERROR_FULL;
        break;
    case sceMcResFullDevice:
        m_Error = ERROR_FULL;
        break;
    case sceMcResUpLimitHandle:
        m_Error = ERROR_FULL;
        break;
    case sceMcResNoFormat:
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}

int cMcBoot::ReadFileCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret >= 0) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResFullDevice:
        m_Error = ERROR_FULL;
        break;
    case sceMcResNoEntry:
        m_Error = ERROR_FULL;
        break;
    case sceMcResDeniedPermit:
        m_Error = ERROR_FULL;
        break;
    case sceMcResNoFormat:
        m_Error = ERROR_NO_CARD;
        break;
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}

int cMcBoot::ReadFileCloseCheck(int ret) {
    m_Error = ERROR_NONE;
    if (ret == sceMcResSucceed) {
        return CHECK_OK;
    }
    switch (ret) {
    case sceMcResNoEntry:
        m_Error = ERROR_FULL;
        break;
    case sceMcResNoFormat:
        m_Error = ERROR_NO_CARD;
        break;
    case sceMcResDeniedPermit:
    default:
        m_Error = ERROR_NO_CARD;
        break;
    }
    return CHECK_ERROR;
}
