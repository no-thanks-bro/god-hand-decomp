#include <new>
#include "cSaveLoad.h"
#include "cSaveManager.h"
#include "cPlBase.h"
#include "classFADE.h"
#include "cDoor.h"
#include "cSnd.h"
#include "cMc.h"
#include "bg_mode.h"
#include "Sys.h"
#include "bit.h"
#include "string.h"

static cSaveLoad SaveLoadWork;
cSaveLoad *SaveLoad = &SaveLoadWork;

void cSaveLoad::systemInit() {
    clear();
}

void cSaveLoad::init() {
    clear();
}

void cSaveLoad::clear() {
    field_0x06 = 0;
    field_0x07 = 0;
    field_0x09 = 0;
    field_0x04 = 0;
    field_0x0a = 0;
    m_IsLoaded = 0;
    field_0x0d = 0;
    startMode(MODE_NONE);
}

int cSaveLoad::openSave(eSavePoint point) {
    if (bitCk(Sys.m_Flag58c, 127) || bitCk(Sys.m_Flag58c, 75)) {
        bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD);
        return 1;
    }
    if (!isOpenOk()) {
        return 0;
    }
    clear();
    if (point != SAVE_POINT_NONE) {
        Mc.m_SavePoint = point;
    }
    bitOn(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD);
    setMode(MODE_SAVE, 1);
    return 1;
}

int cSaveLoad::openLoad() {
    if (!isOpenOk()) {
        return 0;
    }
    clear();
    bitOn(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD);
    startMode(MODE_LOAD);
    return 1;
}

void cSaveLoad::move() {
    debugMove();
    if (!bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD)) {
        return;
    }
    Set_bg_mode(1, 0, 0, 0);
    switch (m_Mode) {
    case MODE_NONE:
    case MODE_1:
        break;
    case MODE_LOAD:
        moveLoad();
        break;
    case MODE_SAVE:
        moveSave();
        break;
    case MODE_LOADED:
        moveLoaded();
        break;
    case MODE_END:
        moveEnd();
        break;
    }
}

void cSaveLoad::debugMove() {
}

void cSaveLoad::moveLoad() {
    switch (m_Step) {
    case 0:
        loadStart();
        break;
    case 1:
        loadWait();
        break;
    }
}

void cSaveLoad::loadStart() {
    setStopFlag2();
    setStopFlag();
    SaveManager()->execLoad();
    setMode(m_Mode, 1);
}

void cSaveLoad::loadWait() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK)) {
        return;
    }
    if (flagTest(Sys.m_Flag584, 6)) {
        m_IsLoaded = 1;
        startMode(MODE_LOADED);
    } else {
        startMode(MODE_END);
    }
}

void cSaveLoad::moveSave() {
    switch (m_Step) {
    case 1:
        saveStart();
        break;
    case 2:
        saveWait();
        break;
    }
}

void cSaveLoad::saveStart() {
    setStopFlag2();
    setStopFlag();
    SaveManager()->execSave();
    setMode(m_Mode, 2);
}

void cSaveLoad::saveWait() {
    if (!bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK)) {
        startMode(MODE_END);
    }
}

void cSaveLoad::moveLoaded() {
    switch (m_Step) {
    case 0:
        startMode(MODE_END);
        break;
    }
}

void cSaveLoad::moveEnd() {
    if (Fade.m_Status == 0 || Fade.isEnd()) {
        field_0x0a = 0;
        bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD);
        resetStopFlag();
        resetStopFlag2();
        startMode(MODE_NONE);
        if (m_IsLoaded == 1) {
            bitOn(Sys.m_Flag584, 6);
            Snd.BgmEventFade(BGM_REQ_0, 10.0f, 0.0f, -1.0f);
            bitOn(Snd.m_SuspendFlag2, 21);
            bitOn(Snd.m_SuspendFlag, 21);
            bitOff(Sys.m_Flag5e4, 14);
            if (Sys.m_NextRoomNo == 0x100) {
                SaveManager()->restartGame();
                Door.setJump(Sys.m_NextRoomNo, *Getplayer()->m_pPos, Getplayer()->m_Rot.y, 1, 0x80000000, 1);
            } else {
                Door.setJump(Sys.m_NextRoomNo, *Getplayer()->m_pPos, Getplayer()->m_Rot.y, 0, 0x80000000, 0);
            }
        }
    }
}

int cSaveLoad::isOpenOk() {
    return 1;
}

void cSaveLoad::setStopFlag2() {
    memcpy(&m_StopFlag2, &Sys.m_StopFlag2, sizeof(m_StopFlag2));
    bitOn(Sys.m_StopFlag2, 31);
    bitOn(Sys.m_StopFlag2, 30);
    bitOn(Sys.m_StopFlag2, 29);
    bitOn(Sys.m_StopFlag2, 28);
    bitOn(Sys.m_StopFlag2, 27);
    bitOn(Sys.m_StopFlag2, 26);
    bitOn(Sys.m_StopFlag2, 25);
    bitOn(Sys.m_StopFlag2, 24);
    bitOn(Sys.m_StopFlag2, 23);
    bitOn(Sys.m_StopFlag2, 22);
    bitOn(Sys.m_StopFlag2, 21);
    bitOn(Sys.m_StopFlag2, 20);
}

void cSaveLoad::resetStopFlag2() {
    Sys.m_StopFlag2 = m_StopFlag2;
}

void cSaveLoad::setStopFlag() {
    memcpy(m_StopFlag, Sys.m_StopFlag, sizeof(m_StopFlag));
    bitOff(Sys.m_StopFlag[0], 25);
    bitOn(Sys.m_StopFlag[0], 31);
    bitOn(Sys.m_StopFlag[0], 30);
    bitOn(Sys.m_StopFlag[0], 31);
    bitOn(Sys.m_StopFlag[0], 17);
    bitOn(Sys.m_StopFlag[0], 28);
    bitOn(Sys.m_StopFlag[0], 13);
    bitOn(Sys.m_StopFlag[0], 18);
    bitOn(Sys.m_StopFlag[0], 27);
    bitOn(Sys.m_StopFlag[0], 23);
}

void cSaveLoad::resetStopFlag() {
    memcpy(Sys.m_StopFlag, m_StopFlag, sizeof(m_StopFlag));
}
