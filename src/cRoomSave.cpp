#include <new>
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSaveManager.h"
#include "cPlBase.h"
#include "classFADE.h"
#include "cDoor.h"
#include "cSnd.h"
#include "cMc.h"
#include "bg_mode.h"
#include "Sys.h"
#include "bit.h"
#include "fpu.h"
#include "string.h"
#include "include_asm.h"

cRoomSave g_RoomSave;
ROOM_SAVE_WORK RoomSaveWork;

static cSaveLoad SaveLoadWork;
cSaveLoad *SaveLoad = &SaveLoadWork;

cRoomJump::cRoomJump() {
    m_pTbl = Sys.m_pRoomJumpTbl;
}

cRoomJump::cRoomJump(u32 *tbl) {
    m_pTbl = tbl;
}

void cRoomJump::setTblAddr(u32 *tbl) {
    m_pTbl = tbl;
}

void cRoomJump::setNextPos(u16 room, u8 no, cVec *pos) {
    ROOM_JUMP_POS *pPos = getPos(room, no);
    if (pPos) {
        Sys.m_NextPos.x = pPos->x;
        Sys.m_NextPos.y = pPos->y;
        Sys.m_NextPos.z = pPos->z;
        if (pPos->angY < -PI || pPos->angY > PI) {
            Sys.m_NextAngY = pPos->angY * (PI / 180.0f);
        } else {
            Sys.m_NextAngY = pPos->angY;
        }
    } else {
        Sys.m_NextPos.x = 0.0f;
        Sys.m_NextPos.y = 0.0f;
        Sys.m_NextPos.z = 0.0f;
        Sys.m_NextAngY = 0.0f;
    }
    if (pos) {
        pos->set(Sys.m_NextPos.x, Sys.m_NextPos.y, Sys.m_NextPos.z, Sys.m_NextAngY);
    }
    Sys.m_NextRoomNo = room;
    Sys.m_Unknown5BA = 0;
}

ROOM_JUMP_ROOM *cRoomJump::getRoom(u16 room) {
    ROOM_JUMP_TBL *pTbl = (ROOM_JUMP_TBL *)m_pTbl;
    if (pTbl) {
        for (u32 i = 0; i < pTbl->roomNum; i++) {
            if (pTbl->room[i].room == room) {
                return &pTbl->room[i];
            }
        }
    }
    return 0;
}

ROOM_JUMP_POS *cRoomJump::getPos(u16 room, u8 no) {
    ROOM_JUMP_ROOM *pRoom = getRoom(room);
    ROOM_JUMP_POS *pPos = 0;
    if (pRoom && no < pRoom->posNum) {
        pPos = (ROOM_JUMP_POS *)((u8 *)m_pTbl + ((ROOM_JUMP_TBL *)m_pTbl)->posOffset);
        pPos += pRoom->posTop + no;
    }
    return pPos;
}

void cRoomSave::systemInit() {
    memset(&RoomSaveWork, 0, sizeof(RoomSaveWork));
    memset(&m_Local, 0, sizeof(m_Local));
    m_pSave = 0;
}

void cRoomSave::setRoom(u16 room) {
    SCE_ROOM_DATA *pData = SceRoomTable;
    while (pData->room != 0xFFFF && pData->room != room) {
        pData++;
    }
    if (pData->saveNo == 0xFFFF) {
        memset(&m_Local, 0, sizeof(m_Local));
        m_pSave = &m_Local;
    } else {
        m_pSave = &RoomSaveWork.m_Room[pData->saveNo];
    }
    m_SaveNo = pData->saveNo;
    if (m_SaveNo == 0 && !(Sys.m_Flag584 & 0x4000000)) {
        memset(m_pSave, 0, sizeof(ROOM_SAVE));
    }
}

void cRoomSave::setOmBreak(u64 name) {
    if (name == 0) {
        return;
    }
    for (u32 i = 0; i < 256; i++) {
        if (m_pSave->m_Om[i].m_Name == 0) {
            (m_pSave->m_Om + i)->m_Name = name;
            (m_pSave->m_Om + i)->m_Break = 1;
            return;
        }
    }
}

int cRoomSave::isOmBreak(u64 name) {
    if (name == 0) {
        return 0;
    }
    for (u32 i = 0; i < 256; i++) {
        if (m_pSave->m_Om[i].m_Name == name) {
            return (m_pSave->m_Om + i)->m_Break == 1;
        }
    }
    return 0;
}

int cRoomSave::isOmBreak(u16 room, u64 name) {
    if (Sys.m_Stage != room >> 8) {
        return 0;
    }
    ROOM_SAVE *pSave = m_pSave;
    setRoom(room);
    int result = isOmBreak(name);
    m_pSave = pSave;
    return result;
}

void cRoomSave::setEmNum(u32 num) {
    m_pSave->m_EmNum = num;
}

u32 cRoomSave::getEmNum() {
    return m_pSave->m_EmNum;
}

/* GUESS: the name; an enemy as the file of the room has it */
inline void setEm(EM_SAVE *pEm, const EM_SET *pSet) {
    pEm->m_Pos[0] = ftoi(pSet->pos.x * EM_POS_SCALE);
    pEm->m_Pos[1] = ftoi(pSet->pos.y * EM_POS_SCALE);
    pEm->m_Pos[2] = ftoi(pSet->pos.z * EM_POS_SCALE);
    pEm->m_AngY = (s16)(pSet->ang.y * (180.0f / PI));
    pEm->m_Flag = pSet->field_0x20;
    pEm->field_0x0c = pSet->field_0x24;
    pEm->m_AppPattern = pSet->field_0x28;
    pEm->m_Kind = pSet->field_0x29;
    pEm->m_IdLow = pSet->field_0x2a;
    pEm->m_No = pSet->no;
}

void cRoomSave::initEm(u32 num, const EM_SET *pSet) {
    memset(m_pSave->m_Em, 0, sizeof(m_pSave->m_Em));
    setEmNum(num);
    for (u32 i = 0; i < num; i++) {
        setEm(&m_pSave->m_Em[i], &pSet[i]);
    }
}

EM_SAVE *cRoomSave::getEm(u32 index) {
    if (index < getEmNum()) {
        return &m_pSave->m_Em[index];
    }
    return 0;
}

EM_SAVE *cRoomSave::searchEm(u32 no) {
    if (no == 0xFF) {
        return 0;
    }
    for (u32 i = 0; i < getEmNum(); i++) {
        EM_SAVE *pEm = getEm(i);
        if (pEm && pEm->m_No == no) {
            return pEm;
        }
    }
    return 0;
}

int cRoomSave::setEmDeadFlag(u32 no) {
    for (u32 i = 0; i < getEmNum(); i++) {
        EM_SAVE *pEm = getEm(i);
        if (pEm && pEm->m_No == no) {
            pEm->m_Dead = 1;
            return 1;
        }
    }
    return 0;
}

int cRoomSave::clearEmDeadFlag(u32 no) {
    for (u32 i = 0; i < getEmNum(); i++) {
        EM_SAVE *pEm = getEm(i);
        if (pEm && pEm->m_No == no) {
            pEm->m_Dead = 0;
            return 1;
        }
    }
    return 0;
}

int &cRoomSave::getFree(u32 no) {
    if (no >= 16) {
        return m_Local.m_Free[no];
    }
    return m_pSave->m_Free[no];
}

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

INCLUDE_ASM(debugMove__9cSaveLoad);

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
