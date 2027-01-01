#include <new>
#include "cRoomSave.h"
#include "cScenario.h"
#include "Sys.h"
#include "fpu.h"
#include "string.h"

cRoomSave g_RoomSave;
ROOM_SAVE_WORK RoomSaveWork;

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
            Sys.m_NextAngY = RAD(pPos->angY);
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
    Sys.m_NextDoorNo = 0;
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
    if (m_SaveNo == 0 && !(Sys.m_Flag584 & cSys::MASK584_CONTINUE)) {
        memset(m_pSave, 0, sizeof(ROOM_SAVE));
    }
}

void cRoomSave::setOmBreak(u64 name) {
    if (name == 0) {
        return;
    }
    for (u32 i = 0; i < ROOM_SAVE::OM_NUM; i++) {
        if (m_pSave->m_Om[i].m_Name == 0) {
            (m_pSave->m_Om + i)->m_Name = name;
            (m_pSave->m_Om + i)->m_Break = 1;
            return;
        }
    }
}

bool cRoomSave::isOmBreak(u64 name) {
    if (name == 0) {
        return false;
    }
    for (u32 i = 0; i < ROOM_SAVE::OM_NUM; i++) {
        if (m_pSave->m_Om[i].m_Name == name) {
            return (m_pSave->m_Om + i)->m_Break == 1;
        }
    }
    return false;
}

bool cRoomSave::isOmBreak(u16 room, u64 name) {
    if (Sys.m_Stage != room >> 8) {
        return false;
    }
    ROOM_SAVE *pSave = m_pSave;
    setRoom(room);
    bool result = isOmBreak(name);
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
    pEm->m_Flag = pSet->flag;
    pEm->m_KindFlag = pSet->kindFlag;
    pEm->m_AppPattern = pSet->appPattern;
    pEm->m_Kind = pSet->kind;
    pEm->m_IdLow = pSet->idLow;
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
