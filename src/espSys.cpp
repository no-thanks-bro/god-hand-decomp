#include <new>
#include <stdio.h>
#include <string.h>
#include "espSys.h"
#include "stageData.h"
#include "effEvent.h"
#include "espEmitter.h"
#include "espWork.h"
#include "cPlBase.h"
#include "cEmManage.h"
#include "cIDManager.h"
#include "moji.h"
#include "Sys.h"
#include "bit.h"

espSys EspSys;
cEspModel EspModel;
cEspVecPool EspVecPool;

void EFF_DATA::set(u32 *pFile) {
    m_pTex = (int *)SearchData(pFile, "TBL", 0);
    m_pEst = (int *)SearchData(pFile, "TBL", 1);
}

void getEffTypeString(char *pText, eEffDataType type) {
    if (type < eEffDataType_Pl00) {
        switch (type) {
        case eEffDataType_Core:
            strcpy(pText, "EFF_CORE");
            break;
        case eEffDataType_Room:
            strcpy(pText, "EFF_ROOM");
            break;
        case eEffDataType_Fude:
            strcpy(pText, "EFF_FUDE");
            break;
        case eEffDataType_Sst:
            strcpy(pText, "EFF_SST");
            break;
        case eEffDataType_Debug:
            strcpy(pText, "EFF_DEBUG");
            break;
        case eEffDataType_Invalid:
            strcpy(pText, "EFF_INVALED");
            break;
        case eEffDataType_Event:
            strcpy(pText, "EFF_EVENT");
            break;
        default:
            sprintf(pText, "EFF_[%d]", type);
            break;
        }
    } else if (type < eEffDataType_Wp00) {
        sprintf(pText, "EFF_PL%02x", type - eEffDataType_Pl00);
    } else if (type < eEffDataType_IdCommon) {
        sprintf(pText, "EFF_WP%02x", type - eEffDataType_Wp00);
    } else if (type == eEffDataType_IdCommon) {
        sprintf(pText, "EFF_IDCORE");
    } else if (type < eEffDataType_Em00) {
        sprintf(pText, "EFF_DMY%02x", type - eEffDataType_IdCommon);
    } else if (type < eEffDataType_Om00) {
        sprintf(pText, "EFF_EM%02x", type - eEffDataType_Em00);
    } else if (type < eEffDataType_Ol00) {
        sprintf(pText, "EFF_OM%02x", type - eEffDataType_Om00);
    } else if (type < eEffDataType_Ut00) {
        sprintf(pText, "EFF_OL%02x", type - eEffDataType_Ol00);
    } else if (type < eEffDataType_An00) {
        sprintf(pText, "EFF_UT%02x", type - eEffDataType_Ut00);
    } else if (type < eEffDataType_Et1f) {
        sprintf(pText, "EFF_AN%02x", type - eEffDataType_An00);
    } else if (type == eEffDataType_Et1f) {
        sprintf(pText, "EFF_ET1F");
    } else if (type == eEffDataType_Et25) {
        sprintf(pText, "EFF_ET25");
    } else if (type == eEffDataType_Et29) {
        sprintf(pText, "EFF_ET29");
    } else if (type == eEffDataType_Et74) {
        sprintf(pText, "EFF_ET74");
    } else if (type == eEffDataType_Hm44) {
        sprintf(pText, "EFF_HM44");
    } else if (type == eEffDataType_Hm3f) {
        sprintf(pText, "EFF_HM3F");
    } else {
        sprintf(pText, "EFF[%d]", type);
    }
}

void espSys::effDataRegist(eEffDataType type, void *pFile) {
    addSlot(type, (u32 *)pFile);
}

void espSys::effDataRelease(eEffDataType type) {
    releaseSlot(type, 0);
}

/* The name of an effect. GUESS: nothing calls this function, all that is left of it in the game is its text */
void getEffIdString(char *pText, eEffId id) {
    sprintf(pText, "Co_");
}

void espSys::clearSlot() {
    for (u32 i = 0; i < SLOT_NUM; i++) {
        m_Slot[i].clear();
    }
}

void EFF_DATA_SLOT::add(eEffDataType type, u32 *pFile) {
    m_Type = type;
    if (m_RefCnt == 0) {
        m_Data.set(pFile);
        EMD_FILE *pModel = (EMD_FILE *)SearchData(pFile, "EMD", 0);
        if (pModel) {
            EspModel.addFile(type, pModel);
        }
    }
    m_RefCnt++;
}

int EFF_DATA_SLOT::release(int isAll) {
    int cnt = --m_RefCnt;
    if (isAll == 1) {
        cnt = 0;
    }
    if (cnt <= 0) {
        if (cnt == 0) {
            EspModel.removeFile(m_Type);
            KillEffectOfType(m_Type, eEspEraseMode_Both);
            clear();
            return 1;
        }
    }
    return 0;
}

EFF_DATA_SLOT *espSys::getSlot(eEffDataType type) {
    for (u32 i = 0; i < SLOT_NUM; i++) {
        if (m_Slot[i].m_Type == type) {
            return &m_Slot[i];
        }
    }
    return 0;
}

int espSys::addSlot(eEffDataType type, u32 *pFile) {
    EFF_DATA_SLOT *pSlot = getSlot(type);
    if (pSlot) {
        pSlot->m_RefCnt++;
    } else {
        for (u32 i = 0; i < SLOT_NUM; i++) {
            if (m_Slot[i].m_Type == eEffDataType_Invalid) {
                m_Slot[i].add(type, pFile);
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

int espSys::releaseSlot(eEffDataType type, int isAll) {
    int ret;
    if (type == eEffDataType_Invalid) {
        ret = 0;
    } else {
        EFF_DATA_SLOT *pSlot = getSlot(type);
        if (pSlot == 0) {
            char text[16]; /* for a message that is not printed any more */
            getEffTypeString(text, type);
            ret = 0;
        } else {
            ret = pSlot->release(isAll);
        }
    }
    return ret;
}

/* What lies in the slots and how many use it, on the screen. GUESS: nothing calls this function, all that is left of it in the game are its texts */
void espSys::dispSlot(s16 x, s16 y) {
    EFF_DATA_SLOT *pSlot = m_Slot;
    for (u32 i = 0; i < SLOT_NUM; i++) {
        if (pSlot->m_Type == eEffDataType_Invalid) {
            DebugPrintf(x, y++, 0, "[NONE]");
        } else {
            char text[16];
            getEffTypeString(text, pSlot->m_Type);
            DebugPrintf(x, y++, 0, "[%s : %d]", text, pSlot->m_RefCnt);
        }
        pSlot++;
    }
}

espSys::espSys() {
    m_SpeedRate = 1.0f;
}

espSys::~espSys() {
}

void espSys::roomInit() {
    m_IsEventData = 0;
    EmitterAllKill();
    EspAllKill();
    clearSlot();
    clearSst();
    EspModel.init();
    effDataRegist(eEffDataType_Core, (void *)(Sys.m_pRoomHead[5] + (u32)Sys.m_pRoomHead));
    effDataRegist(eEffDataType_Em00, (void *)(Sys.m_pRoomHead[7] + (u32)Sys.m_pRoomHead));
    effDataRegist(eEffDataType_Debug, (void *)(Sys.m_pRoomHead[5] + (u32)Sys.m_pRoomHead));
    u32 *pFile = SearchData(Sys.m_pRoomData, "EFF", 0);
    if (pFile) {
        effDataRegist(eEffDataType_Room, pFile);
    }
    pFile = SearchData(Sys.m_pRoomData, "SSD", 0);
    if (pFile) {
        setSst((EFF_BLOCK *)pFile);
    }
    pFile = SearchData(Sys.m_pRoomData, "EAR", 0);
    if (pFile) {
        setArea((EAR_FILE *)pFile);
    }
    EspVecPool.init();
}

void espSys::roomExit() {
    EmitterAllKill();
    EspAllKill();
}

void espSys::clearSst() {
    m_SstUsed = 0;
    m_pSst = 0;
    m_pArea = 0;
    m_SstFlag = -1;
    m_AreaFlag = -1;
}

void espSys::sstClearSetFlag() {
    KillEffectOfFlag(tagEFF_PARAM::FLAG_NO_SPEED_RATE, eEspEraseMode_Both);
    m_SstUsed = 0;
}

void espSys::setSst(EFF_BLOCK *pFile) {
    m_pSst = pFile;
}

void espSys::setArea(EAR_FILE *pFile) {
    m_pArea = pFile;
}

void espSys::checkArea() {
    m_IsInArea = 0;
    if (m_pArea) {
        m_InArea = 0;
        cVec pos;
        pos = cVec(*Getplayer()->getPos());
        pos.y += 0.5f;
        for (u32 i = 0; i < m_pArea->m_Num; i++) {
            int isIn = m_pArea->m_Area[i].m_Area.HitCheck(pos);
            if ((!(m_pArea->m_Area[i].m_Flag & EAR_AREA::FLAG_OUTSIDE) && isIn == 1) || ((m_pArea->m_Area[i].m_Flag & EAR_AREA::FLAG_OUTSIDE) && isIn == 0)) {
                m_InArea |= 1 << m_pArea->m_Area[i].m_No;
            }
            if (!(m_pArea->m_Area[i].m_Flag & EAR_AREA::FLAG_OUTSIDE) && isIn == 1) {
                if (m_pArea->m_Area[i].m_Flag & EAR_AREA::FLAG_SHOW) {
                    m_IsInArea = 1;
                }
            }
        }
    }
    if (m_pSst) {
        EFF_BLOCK *pBlock = m_pSst->getBlock(0);
        bool isDark = g_EmManage.DarkWorldCk();
        for (u32 i = 0; i < pBlock->m_Num; i++) {
            SST_INFO *pInfo = (SST_INFO *)pBlock->getBlock(i);
            int no = pInfo->m_No;
            int bit = 1 << no;
            int areaBit = 1 << pInfo->m_AreaNo;
            int isOff;
            if (!isDark) {
                isOff = pInfo->m_Flag & SST_INFO::FLAG_NOT_LIGHT;
            } else {
                isOff = pInfo->m_Flag & SST_INFO::FLAG_NOT_DARK;
            }
            if (isOff || !(m_SstFlag & bit) || (pInfo->m_AreaNo != SST_INFO::AREA_NONE && (!(m_AreaFlag & areaBit) || !(m_InArea & areaBit)))) {
                stopSst(no);
            } else {
                startSst(no);
            }
        }
    }
}

void espSys::startSst(int no) {
    int bit = 1 << no;
    if (!(m_SstUsed & bit)) {
        m_SstUsed |= bit;
        tagEFF_PARAM param;
        param.m_Flag |= tagEFF_PARAM::FLAG_NO_SPEED_RATE;
        SetEffect(eEffDataType_Sst, (eEffId)no, 0, &param, no + SST_OWNER, EFF_OWNER_SAME);
    }
}

void espSys::stopSst(int no) {
    int bit = 1 << no;
    if (m_SstUsed & bit) {
        m_SstUsed &= ~bit;
        KillEffect(0, no + SST_OWNER, eEspEraseMode_Both);
    }
}

EST_FILE *espSys::getSst(int no) {
    if (m_pSst == 0) {
        return 0;
    }
    EFF_BLOCK *pInfo = m_pSst->getBlock(0);
    EFF_BLOCK *pData = m_pSst->getBlock(1);
    for (u32 i = 0; i < pInfo->m_Num; i++) {
        if (((SST_INFO *)pInfo->getBlock(i))->m_No == no) {
            return (EST_FILE *)pData->getBlock(i);
        }
    }
    return 0;
}

EST_FILE *espSys::getEst(int type, int no) {
    if (type == eEffDataType_Sst) {
        return getSst(no);
    }
    EFF_DATA_SLOT *pSlot = getSlot((eEffDataType)type);
    if (pSlot == 0) {
        return 0;
    }
    int *pTable = pSlot->m_Data.m_pEst;
    if (pTable == 0 || no - 1 >= pTable[0]) {
        return 0;
    }
    return pTable[no] ? (EST_FILE *)(pTable[no] + (int)pTable) : 0;
}

int espSys::getEffT32Addr(eEffDataType type, int no) {
    if (type == eEffDataType_IdCommon) {
        return (int)IDManager->getTexAddr(ID_DATA_COMMON, no);
    }
    EFF_DATA_SLOT *pSlot = getSlot(type);
    if (pSlot == 0) {
        return 0;
    }
    int *pTable = pSlot->m_Data.m_pTex;
    if (pTable == 0 || no >= pTable[0]) {
        return 0;
    }
    return pTable[no + 1] ? pTable[no + 1] + (int)pTable : 0;
}

void KillScenarioEffect() {
    KillEspOfFlag(tagEFF_PARAM::FLAG_SCENARIO);
    KillEmitterOfFlag(tagEFF_PARAM::FLAG_SCENARIO, true);
}

void KillEffect(eEffDataType type, eEffId id, eEspEraseMode mode) {
    switch (mode) {
    case eEspEraseMode_Emitter:
        KillEmitter(type, id);
        break;
    case eEspEraseMode_Esp:
        KillEsp(type, id);
        break;
    case eEspEraseMode_Both:
        KillEsp(type, id);
        KillEmitter(type, id);
        break;
    }
}

void KillEffect(const cObj *pOwner, int ownerId, eEspEraseMode mode) {
    if (pOwner == 0 && ownerId == -1) {
        return;
    }
    switch (mode) {
    case eEspEraseMode_Emitter:
        KillEmitterOf((cObj *)pOwner, ownerId);
        break;
    case eEspEraseMode_Esp:
        KillEspOf((cObj *)pOwner, ownerId);
        break;
    case eEspEraseMode_Both:
        KillEspOf((cObj *)pOwner, ownerId);
        KillEmitterOf((cObj *)pOwner, ownerId);
        break;
    }
}

void KillEffectOfType(eEffDataType type, int mode) {
    switch (mode) {
    case eEspEraseMode_Emitter:
        KillEmitterOfType(type, false);
        break;
    case eEspEraseMode_Esp:
        KillEspOfType(type);
        break;
    case eEspEraseMode_Both:
        KillEspOfType(type);
        KillEmitterOfType(type, false);
        break;
    }
}

void KillEffectOfFlag(int flag, int mode) {
    switch (mode) {
    case eEspEraseMode_Emitter:
        KillEmitterOfFlag(flag, true);
        break;
    case eEspEraseMode_Esp:
        KillEspOfFlag(flag);
        break;
    case eEspEraseMode_Both:
        KillEspOfFlag(flag);
        KillEmitterOfFlag(flag, true);
        break;
    }
}

void VanishEffect(cObj *pOwner, int ownerId, int mode, u8 frame) {
    if (pOwner == 0 && ownerId == -1) {
        return;
    }
    switch (mode) {
    case eEspEraseMode_Emitter:
        KillEmitterOf(pOwner, ownerId);
        break;
    case eEspEraseMode_Esp:
        VanishEspOf(pOwner, ownerId, frame);
        break;
    case eEspEraseMode_Both:
        VanishEspOf(pOwner, ownerId, frame);
        KillEmitterOf(pOwner, ownerId);
        break;
    }
}

void VanishEffect(eEffDataType type, eEffId id, eEspEraseMode mode, u8 frame, bool isOthers) {
    switch (mode) {
    case eEspEraseMode_Emitter:
        KillEmitterOfType(type, isOthers);
        break;
    case eEspEraseMode_Esp:
        VanishEsp(type, id, frame, isOthers);
        break;
    case eEspEraseMode_Both:
        VanishEsp(type, id, frame, isOthers);
        KillEmitterOfType(type, isOthers);
        break;
    }
}

int createEmitters(u32 num, EST_DATA *pEst, cObj *pObj, cObj *pOwner, tagEFF_PARAM *pParam, int type, int ownerId, u16 effId);

int SetEffect(eEffDataType type, eEffId id, cObj *pObj, tagEFF_PARAM *pParam, int ownerId, cObj *pOwner) {
    if ((Sys.m_StopFlag[0] & cSys::STOPFLAG_EFFECT) || (id == eEffId_0 && type != eEffDataType_Sst)) {
        return 1;
    }
    if (pOwner == EFF_OWNER_SAME) {
        pOwner = pObj;
    }
    EST_FILE *pFile = EspSys.getEst(type, id);
    if (pFile == 0) {
        char text[16]; /* for a message that is not printed any more */
        getEffTypeString(text, type);
        return 0;
    }
    EST_FILE *pHead = pFile;
    pFile++; /* the data stand behind it */
    if (pHead->m_Magic != EST_MAGIC) {
        return 0;
    }
    tagEFF_PARAM param;
    if (pParam == 0) {
        pParam = &param;
    }
    if (flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT) && type != eEffDataType_Sst) {
        pParam->m_Flag |= tagEFF_PARAM::FLAG_EVENT;
    }
    return createEmitters(pHead->m_Num, (EST_DATA *)pFile, pObj, pOwner, pParam, type, ownerId, id);
}

int createEmitters(u32 num, EST_DATA *pEst, cObj *pObj, cObj *pOwner, tagEFF_PARAM *pParam, int type, int ownerId, u16 effId) {
    for (; num--; pEst++) {
        if ((!pParam && !pEst->m_Group) || (pParam && pParam->m_Group == pEst->m_Group)) {
            cObj *pTarget = pObj;
            if (pParam && (pParam->m_Flag & tagEFF_PARAM::FLAG_EVENT_OBJ)) {
                pTarget = getEventObjPtr(pEst->m_EventObjId);
            }
            if (pTarget == 0 && pEst->m_PartsNo != EST_DATA::PARTS_OBJ && pEst->m_PartsNo != EST_DATA::PARTS_SCREEN) {
                return 0;
            }
            espEmitter *pEmitter = PullEmitter(pEst->m_EmitterId);
            if (pEmitter == 0) {
                return 0;
            }
            if (!pEmitter->init(pEst, pTarget, pOwner, pParam, type, ownerId, effId) || !pEmitter->setup()) {
                PushEmitter(pEmitter);
                return 0;
            }
        }
    }
    return 1;
}

int SetEffectPos(eEffDataType type, eEffId id, cObj *pObj, const cVec &pos, f32 scale, int ownerId) {
    tagEFF_PARAM param;
    param.m_Trans = pos;
    param.m_SizeRate = scale;
    return SetEffect(type, id, pObj, &param, ownerId, EFF_OWNER_SAME);
}

int SetEffectParts(eEffDataType type, eEffId id, cObj *pObj, int partsNo, f32 x, f32 y, f32 z, f32 scale, int ownerId) {
    tagEFF_PARAM param;
    param.m_PartsNo = partsNo;
    param.m_Trans.x = x;
    param.m_Trans.y = y;
    param.m_Trans.z = z;
    param.m_SizeRate = scale;
    return SetEffect(type, id, pObj, &param, ownerId, EFF_OWNER_SAME);
}

int EMD_MOTION::get(int no, MOTION_DATA **ppMotion) {
    *ppMotion = 0;
    if (no >= m_Num) {
        return 0;
    }
    int offset = m_Offset[no];
    if (offset == 0) {
        return 0;
    }
    *ppMotion = (MOTION_DATA *)((u8 *)this + offset);
    return 1;
}

int EMD_MODEL::getModel(int no, const SCR_HEADER **ppModel, u32 **ppTexture) {
    *ppModel = (const SCR_HEADER *)((u8 *)this + m_ModelOffset);
    *ppTexture = (u32 *)((u8 *)this + m_TextureOffset);
    return 1;
}

int EMD_MODEL::getMotion(int no, MOTION_DATA **ppMotion) {
    *ppMotion = 0;
    EMD_MOTION *pMotion = (EMD_MOTION *)((u8 *)this + m_MotionOffset);
    if (no >= pMotion->m_Num) {
        return 0;
    }
    return pMotion->get(no, ppMotion);
}

int EMD_FILE::get(int no, EMD_MODEL **ppModel) {
    *ppModel = 0;
    if (no >= m_Num) {
        return 0;
    }
    int offset = m_Offset[no];
    if (offset == 0) {
        return 0;
    }
    *ppModel = (EMD_MODEL *)((u8 *)this + offset);
    return 1;
}

void cEspModel::init() {
    clear();
}

void cEspModel::clear() {
    for (u32 i = 0; i < FILE_NUM; i++) {
        m_pFile[i] = 0;
    }
    for (u32 i = 0; i < MODEL_NUM; i++) {
        m_pModel[i] = 0;
    }
}

int cEspModel::addFile(int type, EMD_FILE *pFile) {
    if (pFile->m_Magic == EMD_MAGIC && type < FILE_NUM) {
        if (m_pFile[type] == 0) {
            m_pFile[type] = pFile;
            for (int i = 0; i < pFile->m_Num; i++) {
                EMD_MODEL *pModel;
                if (pFile->get(i, &pModel) && pModel) {
                    m_pModel[i] = pModel;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

int cEspModel::removeFile(int type) {
    if (type < FILE_NUM) {
        EMD_FILE *pFile = m_pFile[type];
        if (pFile == 0) {
            return 0;
        }
        for (int i = 0; i < pFile->m_Num; i++) {
            EMD_MODEL *pModel;
            if (pFile->get(i, &pModel) && pModel) {
                m_pModel[i] = 0;
            }
        }
        m_pFile[type] = 0;
    } else {
        return 0;
    }
    return 1;
}

int cEspModel::getModel(int no, const SCR_HEADER **ppModel, u32 *pTexture) {
    *ppModel = 0;
    *pTexture = 0;
    if ((u32)no >= MODEL_NUM) {
        return 0;
    }
    if (m_pModel[no] == 0) {
        return 0;
    }
    return m_pModel[no]->getModel(no, ppModel, (u32 **)pTexture) != 0;
}

int cEspModel::getMotion(int no, int motionNo, MOTION_DATA **ppMotion) {
    *ppMotion = 0;
    if ((u32)no >= MODEL_NUM) {
        return 0;
    }
    if (m_pModel[no] == 0) {
        return 0;
    }
    return m_pModel[no]->getMotion(motionNo, ppMotion) != 0;
}

/* does nothing; called for each frame, with the reset of the lists of packets */
void resetEspPacket() {
}

void cEspVecPool::init() {
    for (u32 i = 0; i < VEC_NUM; i++) {
        m_Vec[i] = cVec(0.0f, 0.0f, 0.0f);
    }
    for (u32 i = 0; i < BLOCK_NUM; i++) {
        m_Block[i].clear();
    }
    for (u32 i = 0; i < BLOCK_NUM; i++) {
        m_pUsed[i] = 0;
    }
    ESP_VEC_BLOCK *pBlock = getBlock();
    pBlock->set(m_Vec, VEC_NUM);
    ESP_VEC_BLOCK *pHead = &m_FreeHead;
    pHead->clear();
    pHead->m_pNext = pBlock;
    pBlock->m_pPrev = pHead;
}

void cEspVecPool::update() {
    for (u32 i = 0; i < BLOCK_NUM; i++) {
        if (m_pUsed[i]) {
            if (++m_pUsed[i]->m_Frame == FRAME_MAX) {
                addRef(i);
                release(i);
            }
        }
    }
}

int cEspVecPool::addRef(int no) {
    if (no >= BLOCK_NUM || m_pUsed[no] == 0) {
        return -1;
    }
    return ++m_pUsed[no]->m_RefCnt;
}

int cEspVecPool::release(int no) {
    if (no >= BLOCK_NUM || m_pUsed[no] == 0) {
        return -1;
    }
    int cnt = --m_pUsed[no]->m_RefCnt;
    if (cnt >= 0) {
        if (cnt == 0) {
            addFree(m_pUsed[no]);
            m_pUsed[no] = 0;
        }
    }
    return cnt;
}

ESP_VEC_BLOCK *cEspVecPool::getBlock() {
    for (u32 i = 0; i < BLOCK_NUM; i++) {
        if (!m_Block[i].m_IsUsed) {
            m_Block[i].m_IsUsed = 1;
            return &m_Block[i];
        }
    }
    return 0;
}

void cEspVecPool::deleteBlock(ESP_VEC_BLOCK *pBlock) {
    if (pBlock->m_RefCnt == 0) {
        pBlock->clear();
    }
}

void cEspVecPool::addFree(ESP_VEC_BLOCK *pBlock) {
    ESP_VEC_BLOCK *p = &m_FreeHead;
    if (p) {
        do {
            if (pBlock->m_pVec < p->m_pVec) {
                ESP_VEC_BLOCK *pPrev = p->m_pPrev;
                pBlock->m_pNext = p;
                pBlock->m_pPrev = pPrev;
                pPrev->m_pNext = pBlock;
                p->m_pPrev = pBlock;
                break;
            }
            if (p->m_pNext == 0) {
                p->m_pNext = pBlock;
                pBlock->m_pPrev = p;
                pBlock->m_pNext = 0;
                break;
            }
            p = p->m_pNext;
        } while (1);
    }
    joinFree();
}

void cEspVecPool::joinFree() {
    ESP_VEC_BLOCK *p = &m_FreeHead;
    if (p->m_pNext) {
        do {
            ESP_VEC_BLOCK *pNext = p->m_pNext;
            if (p->m_pVec + p->m_Num == pNext->m_pVec) {
                p->set(p->m_pVec, p->m_Num + pNext->m_Num);
                if (pNext->m_pNext) {
                    pNext->m_pNext->m_pPrev = pNext->m_pPrev;
                }
                p->m_pNext = pNext->m_pNext;
                deleteBlock(pNext);
                p = &m_FreeHead;
            }
            p = p->m_pNext;
        } while (p && p->m_pNext);
    }
}

int ESP_CONTROL::isValid() {
    if (m_Magic == MAGIC) {
        return 1;
    } else if (m_Magic != MAGIC) { /* FAKE: the second test is always true; without it the comparison is returned without a branch */
        return 0;
    }
    return 0;
}
