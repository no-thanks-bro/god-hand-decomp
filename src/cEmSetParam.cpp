#include <new>

#include "cEmSetParam.h"
#include "cEm00.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEmManage.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "fpu.h"
#include "Sys.h"
#include "memory.h"
#include "rnd.h"
#include "string.h"

cEmSetParam g_EmSet;

/* loads the data of an enemy that can come later, with its sounds */
static inline void loadEm(eObjId id) {
    g_EmdManager.loadWait(id, RoomHeap, true);
    g_EmdManager.loadSeWait(id, id, 0);
}

void cEmSetParam::roomInit() {
    m_pFile = 0;
    m_pSet = 0;
    initSlot();
}

void cEmSetParam::rewriteDataSet(void *data) {
    g_RoomSave.m_pSave->m_State &= ~ROOM_SAVE::STATE_EM_SET;
    setData(data);
}

int cEmSetParam::setData(void *data) {
    if (!(g_RoomSave.m_pSave->m_State & ROOM_SAVE::STATE_EM_SET)) {
        if (data == 0) {
            return 0;
        }
        EM_SET_FILE *pFile = (EM_SET_FILE *)data;
        m_pFile = pFile;
        if (pFile->magic != EM_SET_FILE::MAGIC) {
            m_pFile = 0;
            return 0;
        }
        if (pFile->num == 0) {
            g_RoomSave.setEmNum(0);
            g_RoomSave.m_pSave->m_State |= ROOM_SAVE::STATE_EM_SET;
            m_pFile = 0;
            return 0;
        }
        m_pSet = pFile->getSet();
        g_RoomSave.initEm(pFile->num, m_pSet);
        initSlot();
        g_RoomSave.m_pSave->m_State |= ROOM_SAVE::STATE_EM_SET;
    }
    return 1;
}

void cEmSetParam::setEmData(void *data) {
    if (setData(data)) {
        setEmAll();
    }
}

void cEmSetParam::setEmAll() {
    if (m_Stop1Time == 1) {
        m_Stop1Time = 0;
        return;
    }
    SET_EM_DATA data;
    int num = 0;
    u32 i;
    for (i = 0; i < g_RoomSave.getEmNum(); i++) {
        EM_SAVE *pSave = g_RoomSave.getEm(i);
        if (!pSave->isAlive()) {
            continue;
        }
        if (!g_EmdManager.isLoaded((eObjId)(pSave->m_IdLow | OBJ_ID_EM))) {
            g_EmdManager.loadWait((eObjId)(pSave->m_IdLow | OBJ_ID_EM), RoomHeap, true);
        }
        g_EmdManager.loadSeWait((eObjId)(pSave->m_IdLow | OBJ_ID_EM), (eObjId)(pSave->m_Kind | OBJ_ID_EM), pSave->m_KindFlag);
        int id = pSave->m_IdLow + OBJ_ID_EM;
        if (id < OBJ_ID_DEVIL && id != OBJ_ID_EM3B) {
            num++;
        }
    }
    if (setKeptEm() == true || num != 0) {
        loadExtraEm();
    }
    for (i = 0; i < g_RoomSave.getEmNum(); i++) {
        EM_SAVE *pSave = g_RoomSave.getEm(i);
        if (!pSave->isAlive()) {
            continue;
        }
        if (pSave->m_Flag & SET_EM_DATA::FLAG_LATER) {
            continue;
        }
        data.m_Id = (eObjId)(pSave->m_IdLow + OBJ_ID_EM);
        data.m_Pos = pSave->getPos();
        data.m_AngY = RAD(pSave->m_AngY);
        data.m_Kind = pSave->m_Kind + OBJ_ID_EM;
        data.m_Flag = pSave->m_Flag;
        data.m_KindFlag = pSave->m_KindFlag;
        data.m_AppPattern = pSave->m_AppPattern;
        data.m_No = pSave->m_No;
        cEmBase *pEm = g_EmManage.EntryEm(&data, 0, 0);
        if (pEm && pSave->m_Hp > 0) {
            pEm->setHp(pSave->m_Hp);
        }
    }
}

void cEmSetParam::loadExtraEm() {
    if (Sys.m_RoomNo == 0x506) {
        return;
    }
    switch (m_ExtraId) {
    case OBJ_ID_EM09:
        loadEm(OBJ_ID_EM09);
        return;
    case OBJ_ID_EM20:
        loadEm(OBJ_ID_EM20);
        return;
    case OBJ_ID_EM23:
        loadEm(OBJ_ID_EM23);
        return;
    }
    switch (Sys.m_RoomNo) {
    case 0x801:
        loadEm(OBJ_ID_EM20);
        return;
    case 0x600:
    case 0x604:
    case 0x702:
        loadEm(OBJ_ID_EM09);
        return;
    case 0x409:
    case 0x802:
        loadEm(OBJ_ID_EM23);
        return;
    }
    if (Sys.m_Stage >= 5 && (Rnd() & 3) == 0 && CoreSave.getGameLevel() >= GAME_LEVEL_3) {
        loadEm(OBJ_ID_EM23);
        return;
    }
    loadEm(OBJ_ID_EM20);
}

cEmBase *cEmSetParam::createEm(EM_SAVE *pSave) {
    SET_EM_DATA data;
    data.m_Id = (eObjId)(pSave->m_IdLow + OBJ_ID_EM);
    data.m_Pos = pSave->getPos();
    data.m_AngY = RAD(pSave->m_AngY);
    data.m_Kind = pSave->m_Kind + OBJ_ID_EM;
    data.m_Flag = pSave->m_Flag;
    data.m_KindFlag = pSave->m_KindFlag;
    data.m_AppPattern = pSave->m_AppPattern;
    data.m_No = pSave->m_No;
    return g_EmManage.EntryEm(&data, 0, 0);
}

int cEmSetParam::setEm(u8 no) {
    if (!(g_RoomSave.m_pSave->m_State & ROOM_SAVE::STATE_EM_SET)) {
        return 0;
    }
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave == 0) {
        return 0;
    }
    if (!pSave->isAlive() || g_EmManage.GetEm(pSave->m_No)) {
        return 0;
    }
    if (pSave->m_Flag & SET_EM_DATA::FLAG_LATER) {
        pSave->m_Flag &= ~SET_EM_DATA::FLAG_LATER;
    }
    return (int)createEm(pSave);
}

void cEmSetParam::updateSetDataPos(u32 no, const cVec &pos) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_Pos[0] = ftoi(pos.x * EM_POS_SCALE);
        pSave->m_Pos[1] = ftoi(pos.y * EM_POS_SCALE);
        pSave->m_Pos[2] = ftoi(pos.z * EM_POS_SCALE);
    }
}

void cEmSetParam::updateSetDataRot(u32 no, f32 angY) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_AngY = (s16)(angY * (180.0f / PI));
    }
}

void cEmSetParam::updateSetDataAppPattern(u32 no, u8 pattern) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_AppPattern = pattern;
    }
}

void cEmSetParam::updateSetDataFlag(u32 no, u32 flag) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_Flag = flag;
    }
}

void cEmSetParam::updateSetDataHp(u32 no, int hp) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        if (hp > 0) {
            pSave->m_Hp = hp;
        } else {
            pSave->m_Hp = 0;
        }
    }
}

cVec cEmSetParam::getSetDataPos(u32 no) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        return pSave->getPos();
    }
    return ZeroVec;
}

void cEmSetParam::stopEmSet1Time() {
    m_Stop1Time = 1;
}

void cEmSetParam::initSlot() {
    if (!(Sys.m_Flag584 & cSys::MASK584_EXTRA_GAME_END) && g_Sce->m_IsExtraGame != 1) {
        memset(m_Keep, 0, sizeof(m_Keep));
        m_ExtraId = 0xFFFF;
    }
}

EM_SAVE *cEmSetParam::getFreeSlot() {
    for (u32 i = 0; i < KEEP_NUM; i++) {
        if (m_Keep[i].m_No == 0) {
            return &m_Keep[i];
        }
    }
    return 0;
}

void cEmSetParam::saveHp(cEmBase *pEm) {
    u32 no = pEm->m_DeadFlagNo;
    if (no < 0x40) {
        int hp = pEm->m_Hp;
        if (hp > 0) {
            updateSetDataHp(no, hp);
        } else {
            updateSetDataHp(no, 1);
        }
    }
}

void cEmSetParam::keepEm(cEmBase *pEm) {
    if (g_Sce->m_IsExtraGame == 1) {
        return;
    }
    if (pEm == 0 || !isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) || pEm->m_Hp <= 0) {
        return;
    }
    if (pEm->m_Id != OBJ_ID_EM20 && pEm->m_Id != OBJ_ID_EM23) {
        return;
    }
    EM_SAVE *pSave = getFreeSlot();
    if (pSave == 0) {
        return;
    }
    SET_EM_DATA *pSet = &((cEm00 *)pEm)->m_Set;
    int id = pEm->m_Id;
    pSave->m_IdLow = id - OBJ_ID_EM;
    int kind = pEm->m_EmKind;
    pSave->m_Kind = kind - OBJ_ID_EM;
    pSave->m_Flag = pSet->m_Flag;
    pSave->m_KindFlag = pSet->m_KindFlag;
    pSave->m_AppPattern = cEm00::APP_AGAIN;
    cVec *pPos = pEm->getPos();
    pSave->m_Pos[0] = ftoi(pPos->x * EM_POS_SCALE);
    pSave->m_Pos[1] = ftoi(pPos->y * EM_POS_SCALE);
    pSave->m_Pos[2] = ftoi(pPos->z * EM_POS_SCALE);
    pSave->m_AngY = (s16)(pEm->getRot()->y * (180.0f / PI));
    int hp = pEm->m_Hp;
    if (hp > 0) {
        pSave->m_Hp = hp;
    } else {
        pSave->m_Hp = 0;
    }
    pSave->m_No = 0xFF;
}

bool cEmSetParam::setKeptEm() {
    if (g_Sce->m_IsExtraGame == 1) {
        return false;
    }
    int num = 0;
    for (u32 i = 0; i < KEEP_NUM; i++) {
        EM_SAVE *pSave = &m_Keep[i];
        if (pSave->m_No) {
            cEmBase *pEm = createEm(pSave);
            pEm->setHp(pSave->m_Hp);
            num++;
            m_ExtraId = pSave->m_IdLow + OBJ_ID_EM;
            pSave->m_No = 0;
        }
    }
    return num != 0;
}
