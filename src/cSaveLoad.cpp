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
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_SAVE) || bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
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
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED)) {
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
            bitOn(Sys.m_Flag584, cSys::FLAG584_LOADED);
            Snd.BgmEventFade(BGM_REQ_0, 10.0f, 0.0f, -1.0f);
            bitOn(Snd.m_SuspendFlag2, 21);
            bitOn(Snd.m_SuspendFlag, 21);
            bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_TITLE);
            if (Sys.m_NextRoomNo == 0x100) {
                SaveManager()->restartGame();
                Door.setJump(Sys.m_NextRoomNo, *Getplayer()->m_pPos, Getplayer()->m_Rot.y, DOOR_JUMP::KIND_DIRECT, DOOR_NO_FADE_IN, 1);
            } else {
                Door.setJump(Sys.m_NextRoomNo, *Getplayer()->m_pPos, Getplayer()->m_Rot.y, 0, DOOR_NO_FADE_IN, 0);
            }
        }
    }
}

int cSaveLoad::isOpenOk() {
    return 1;
}

void cSaveLoad::setStopFlag2() {
    memcpy(&m_StopFlag2, &Sys.m_StopFlag2, sizeof(m_StopFlag2));
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP_PAD2);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_MODEL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SHADOW);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL01);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
}

void cSaveLoad::resetStopFlag2() {
    Sys.m_StopFlag2 = m_StopFlag2;
}

void cSaveLoad::setStopFlag() {
    memcpy(m_StopFlag, Sys.m_StopFlag, sizeof(m_StopFlag));
    bitOff(Sys.m_StopFlag[0], cSys::STOP_KEY);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_OBJ);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_TIME);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_COCKPIT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_CAMERA);
}

void cSaveLoad::resetStopFlag() {
    memcpy(Sys.m_StopFlag, m_StopFlag, sizeof(m_StopFlag));
}
