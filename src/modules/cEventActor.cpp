#include <stl_algobase.h>

#include "cEventActor.h"
#include "capVu0.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEm12.h"
#include "cEm53.h"
#include "cEm57.h"
#include "cEventCamera.h"
#include "cEventEnv.h"
#include "cHeap.h"
#include "cObjPtrArrayWrapper.h"
#include "cOmWeapon.h"
#include "manParts.h"
#include "cScenario.h"
#include "cTaskManager.h"
#include "dbObj.h"
#include "memory.h"
#include "motion.h"
#include "motion_math.h"
#include "cOmWeapon.h"
#include "pl00.h"
#include "pl01.h"
#include "setScrollFlagScrollLayer.h"
#include "string.h"

/* one part of an object becomes the parent of a part of another one */
static int linkParts(cObjBase *pParent, int parentNo, cObjBase *pObj, int no) {
    if (pParent && pObj) {
        cParts *pParentParts = 0;
        cParts *pParts = 0;
        if (parentNo < pParent->getPartsNum()) {
            cParts *pFound = pParent->getParts(parentNo);
            pParentParts = pFound;
        }
        if (no < pObj->getPartsNum()) {
            cParts *pFound = pObj->getParts(no);
            pParts = pFound;
        }
        if (pParentParts && pParts) {
            pParts->m_pParentParts = pParentParts;
            return 1;
        }
    }
    return 0;
}

static int linkType2(cObjBase *pParent, cObjSimple *pObj) {
    if (!pObj || !pParent) {
        return 0;
    }
    if (linkParts(pParent, MAN_CHEST, pObj, cObjSimple::HEAD_CHEST) &&
        linkParts(pParent, MAN_NECK, pObj, cObjSimple::HEAD_NECK) &&
        linkParts(pParent, MAN_HEAD, pObj, cObjSimple::HEAD_HEAD)) {
        pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
        pObj->m_ParentType = cObjSimple::PARENT_HEAD;
        return 1;
    }
    return 0;
}

static int linkType1(cObjBase *pParent, cObjSimple *pObj) {
    if (!pObj || !pParent) {
        return 0;
    }
    if (linkParts(pParent, MAN_FOREARM_L, pObj, cObjSimple::HANDS_FOREARM_L) &&
        linkParts(pParent, MAN_HAND_L, pObj, cObjSimple::HANDS_HAND_L) &&
        linkParts(pParent, MAN_FOREARM_R, pObj, cObjSimple::HANDS_FOREARM_R) &&
        linkParts(pParent, MAN_HAND_R, pObj, cObjSimple::HANDS_HAND_R)) {
        pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
        pObj->m_ParentType = cObjSimple::PARENT_HANDS;
        return 1;
    }
    return 0;
}

static int linkType3(cObjBase *pParent, cObjSimple *pObj) {
    if (!pObj || !pParent) {
        return 0;
    }
    if (linkParts(pParent, MAN_FOREARM_R, pObj, cObjSimple::HAND_R_FOREARM) &&
        linkParts(pParent, MAN_HAND_R, pObj, cObjSimple::HAND_R_HAND)) {
        pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
        pObj->m_ParentType = cObjSimple::PARENT_HAND_R;
        return 1;
    }
    return 0;
}

static int linkType5(cObjBase *pParent, cObjSimple *pObj) {
    if (!pObj || !pParent) {
        return 0;
    }
    pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
    pObj->m_ParentType = cObjSimple::PARENT_WHOLE;
    return 1;
}

/* GUESS: the name */
static inline bool isIdUsed(int id) { return id != OBJ_ID_NONE; }

/* min is in the range, max is not. GUESS: the name */
static inline bool isIdBetween(int id, int min, int max) {
    bool isMin = id >= min;
    return isMin && id < max;
}

/* the model of this enemy stands in a file together with others */
static int isPackEm(int id) {
    if (id == OBJ_ID_EMA0 || (id >= OBJ_ID_EM63 && id < OBJ_ID_EM65) || (id >= OBJ_ID_EM65 && id < OBJ_ID_EM67) ||
        id == OBJ_ID_EM76 || (id >= OBJ_ID_EM6A && id < OBJ_ID_EM6D)) {
        return 0;
    }
    return isIdBetween(id, OBJ_ID_EM, OBJ_ID_OM);
}

/* the model that a figure has instead, by the clothes that the player wears; OBJ_ID_NONE: its own */
static int getCostumeModelId(int id) {
    int event = EventEnv.m_EventNo;
    int model = OBJ_ID_NONE;
    int costume;

    switch (id) {
    case OBJ_ID_EL00:
        costume = CoreSave.getCostumeNo();
        switch (costume) {
        case COSTUME_ORIGINAL:
        case COSTUME_ORIGINAL_END:
            break;
        case COSTUME_DEVIL_HAND:
        case COSTUME_DEVIL_HAND_END:
            model = OBJ_ID_ELF0;
            break;
        case COSTUME_KARATE:
        case COSTUME_KARATE_END:
            model = OBJ_ID_ELF2;
            break;
        case COSTUME_CARNIVAL:
        case COSTUME_CARNIVAL_END:
            model = OBJ_ID_ELF6;
            break;
        }
        break;
    case OBJ_ID_EL02:
        costume = CoreSave.getCostumeNo();
        switch (costume) {
        case COSTUME_ORIGINAL:
        case COSTUME_ORIGINAL_END:
            break;
        case COSTUME_DEVIL_HAND:
        case COSTUME_DEVIL_HAND_END:
            model = OBJ_ID_ELF1;
            break;
        case COSTUME_KARATE:
        case COSTUME_KARATE_END:
            model = OBJ_ID_ELF3;
            break;
        case COSTUME_CARNIVAL:
        case COSTUME_CARNIVAL_END:
            model = OBJ_ID_ELF7;
            break;
        }
        break;
    case OBJ_ID_EL03:
        costume = CoreSave.getCostumeNo();
        switch (costume) {
        case COSTUME_ORIGINAL:
        case COSTUME_ORIGINAL_END:
            break;
        case COSTUME_DEVIL_HAND:
        case COSTUME_DEVIL_HAND_END:
            model = OBJ_ID_EL9A;
            break;
        case COSTUME_KARATE:
        case COSTUME_KARATE_END:
            model = OBJ_ID_EL9B;
            break;
        case COSTUME_CARNIVAL:
        case COSTUME_CARNIVAL_END:
            model = OBJ_ID_EL9C;
            break;
        }
        break;
    case OBJ_ID_EL05:
        costume = CoreSave.getCostumeNo();
        switch (costume) {
        case COSTUME_ORIGINAL:
        case COSTUME_ORIGINAL_END:
            break;
        case COSTUME_DEVIL_HAND:
        case COSTUME_DEVIL_HAND_END:
            model = OBJ_ID_EL90;
            break;
        case COSTUME_KARATE:
        case COSTUME_KARATE_END:
            model = OBJ_ID_EL93;
            break;
        case COSTUME_CARNIVAL:
        case COSTUME_CARNIVAL_END:
            model = OBJ_ID_EL96;
            break;
        }
        break;
    case OBJ_ID_EL07:
        costume = CoreSave.getCostumeNo();
        switch (costume) {
        case COSTUME_ORIGINAL:
        case COSTUME_ORIGINAL_END:
            break;
        case COSTUME_DEVIL_HAND:
        case COSTUME_DEVIL_HAND_END:
            model = OBJ_ID_EL91;
            break;
        case COSTUME_KARATE:
        case COSTUME_KARATE_END:
            model = OBJ_ID_EL94;
            break;
        case COSTUME_CARNIVAL:
        case COSTUME_CARNIVAL_END:
            model = OBJ_ID_EL97;
            break;
        }
        break;
    case OBJ_ID_EL0A:
        if (event == 0x24) {
            model = OBJ_ID_EL09;
        } else {
            costume = (u8)CoreSave.GetOliviaCostumeNo();
            switch (costume) {
            case OLIVIA_COSTUME_ORIGINAL:
                break;
            case OLIVIA_COSTUME_BUNNY:
                model = OBJ_ID_ELF4;
                break;
            }
        }
        break;
    case OBJ_ID_EL25:
        if (event == 0x34) {
            model = OBJ_ID_EL2B;
        }
        break;
    case OBJ_ID_EL52:
        costume = CoreSave.getCostumeNo();
        switch (costume) {
        case COSTUME_ORIGINAL:
        case COSTUME_ORIGINAL_END:
            break;
        case COSTUME_DEVIL_HAND:
        case COSTUME_DEVIL_HAND_END:
            model = OBJ_ID_EL92;
            break;
        case COSTUME_KARATE:
        case COSTUME_KARATE_END:
            model = OBJ_ID_EL95;
            break;
        case COSTUME_CARNIVAL:
        case COSTUME_CARNIVAL_END:
            model = OBJ_ID_EL98;
            break;
        }
        break;
    case OBJ_ID_EMA0:
        if (event == 0x24) {
            model = 0x2A1;
        }
        break;
    case OBJ_ID_EM76:
        model = OBJ_ID_EL4D;
        break;
    }
    return model;
}

/* the enemy whose file has the data of this one; OBJ_ID_NONE: its own */
static int getBaseEmId(int id) {
    int base = OBJ_ID_NONE;

    switch (id) {
    case OBJ_ID_EM27:
        base = OBJ_ID_EM00;
        break;
    case OBJ_ID_EM28:
        base = OBJ_ID_EM01;
        break;
    case OBJ_ID_EM29:
        base = OBJ_ID_EM02;
        break;
    case OBJ_ID_EM2A:
        base = OBJ_ID_EM03;
        break;
    case OBJ_ID_EM2B:
        base = OBJ_ID_EM04;
        break;
    case OBJ_ID_EM2C:
        base = OBJ_ID_EM1A;
        break;
    case OBJ_ID_EM2D:
        base = OBJ_ID_EM1B;
        break;
    case OBJ_ID_EM2E:
        base = OBJ_ID_EM1C;
        break;
    case OBJ_ID_EM43:
        base = OBJ_ID_EM42;
        break;
    case OBJ_ID_EM4A:
        base = OBJ_ID_EM40;
        break;
    case OBJ_ID_EM4B:
        base = OBJ_ID_EM16;
        break;
    case OBJ_ID_EM4C:
        base = OBJ_ID_EM48;
        break;
    case OBJ_ID_EM4D:
        base = OBJ_ID_EM25;
        break;
    case OBJ_ID_EM4E:
        base = OBJ_ID_EM49;
        break;
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
        base = OBJ_ID_EM70;
        break;
    }
    return base;
}

void cEventActor::setActorInfo(cEventActorInfo *pInfo, int num) {
    m_pInfo = pInfo;
    m_WorkNum = num;
}

void cEventActor::setActorCut(cEventActorCut *pCut, u32 base) {
    m_pCut = pCut;

    int num = EventEnv.m_CutNum;
    for (int i = 0; i < m_WorkNum; i++) {
        mapActorCut(&m_pCut[i * num], num, base);
    }
}

void cEventActor::mapActorCut(cEventActorCut *pCut, int num, u32 base) {
    int loop = -1;
    int colorLoop = -1;
    cEventActorCut *p = pCut;

    for (int i = 0; i < num; i++, p++) {
        cEventActorCut *pOld = &pCut[i - 1];
        if (p->m_pMain) {
            p->m_pMain = (MOTION_DATA *)((u32)p->m_pMain + base);
        }
        if (p->m_pLoop) {
            p->m_pLoop = (MOTION_DATA *)((u32)p->m_pLoop + base);
            p->m_LoopNo = i;
            p->m_LoopStartCut = i;
            p->m_LoopStartFrame = p->m_pMain ? p->m_pMain->getFrameNum() : 0;
            loop = i;
        }
        if (p->m_Flag & cEventActorCut::FLAG_REPEAT_MOTION) {
            if (p->m_pMain == 0 && pOld->m_pLoop) {
                p->m_LoopNo = pOld->m_LoopNo;
                p->m_pLoop = pOld->m_pLoop;
                p->m_LoopStartCut = pOld->m_LoopStartCut;
                p->m_LoopStartFrame = pOld->m_LoopStartFrame;
            } else {
                p->m_LoopNo = loop;
                p->m_pLoop = pCut[loop].m_pLoop;
                p->m_LoopStartCut = i;
                p->m_LoopStartFrame = p->m_pMain ? p->m_pMain->getFrameNum() : 0;
            }
        }
        if (p->m_pMainColor) {
            p->m_pMainColor = (MOTION_DATA *)((u32)p->m_pMainColor + base);
        }
        if (p->m_pLoopColor) {
            p->m_pLoopColor = (MOTION_DATA *)((u32)p->m_pLoopColor + base);
            p->m_ColorLoopNo = i;
            p->m_ColorLoopStartCut = i;
            p->m_ColorLoopStartFrame = p->m_pMainColor ? p->m_pMainColor->getFrameNum() : 0;
            colorLoop = i;
        }
        if (p->m_Flag & cEventActorCut::FLAG_REPEAT_COLOR) {
            if (p->m_pMainColor == 0 && pOld->m_pLoopColor) {
                p->m_ColorLoopNo = pOld->m_ColorLoopNo;
                p->m_pLoopColor = pOld->m_pLoopColor;
                p->m_ColorLoopStartCut = pOld->m_ColorLoopStartCut;
                p->m_ColorLoopStartFrame = pOld->m_ColorLoopStartFrame;
            } else {
                p->m_ColorLoopNo = colorLoop;
                p->m_pLoopColor = pCut[colorLoop].m_pLoopColor;
                p->m_ColorLoopStartCut = i;
                p->m_ColorLoopStartFrame = p->m_pMainColor ? p->m_pMainColor->getFrameNum() : 0;
            }
        }
    }
}

int cEventActor::allocateWork() {
    if (m_WorkNum == 0) {
        m_pWork = 0;
    } else {
        m_pWork = (cEventActorWork *)_MemoryAlloc(m_WorkNum * sizeof(cEventActorWork), 0x10, *MemDefalutHeapPtr);
        if (m_pWork) {
            memset(m_pWork, 0, m_WorkNum * sizeof(cEventActorWork));
            int num = EventEnv.m_CutNum;
            for (int i = 0; i < m_WorkNum; i++) {
                cEventActorWork *pWork = &m_pWork[i];
                pWork->m_pCut = &m_pCut[i * num];
                pWork->m_pChildParent = 0;
                pWork->m_pChild = 0;
                pWork->m_pPaper = 0;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

void cEventActor::suspendUnneededObj() {
    if (EventEnv.isNoCamera()) {
        return;
    }
    for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
        cObj *pObj = *p;
        int id = pObj->m_Id;
        if (id == 0) {
            continue;
        }
        if (id == OBJ_ID_OM76) {
            (*p)->m_ModelFlag |= cObj::MODEL_SUSPEND;
        } else if (!isFrom(id, OBJ_ID_OM) || id >= OBJ_ID_EF) {
            (*p)->m_ModelFlag |= cObj::MODEL_SUSPEND;
        }
    }
}

void cEventActor::unsuspendAllObj() {
    if (EventEnv.isNoCamera()) {
        return;
    }
    for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
        cObj *pObj = *p;
        int id = pObj->m_Id;
        if (id == 0) {
            continue;
        }
        if (id == OBJ_ID_OM76) {
            (*p)->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        } else if (!isFrom(id, OBJ_ID_OM) || id >= OBJ_ID_EF) {
            (*p)->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        }
    }
}

void cEventActor::startCreateObj() {
    m_Flag &= ~FLAG_ERROR;
    GlobalTask.execute(threadCreateObj, this, -1);
}

void cEventActor::threadCreateObj(void *pArg) {
    ((cEventActor *)pArg)->moveCreateObj();
    GlobalTask.m_pTask->exit();
}

static inline void setObjPos(cObjBase *pObj, cVec pos) {
    *pObj->m_pPos = pos;
    pObj->m_PosOld = *pObj->m_pPos;
}

static inline void setObjRot(cObjBase *pObj, const cVec &rot) {
    pObj->m_Rot = rot;
    pObj->m_Rot.x = Adjust_theta(pObj->m_Rot.x);
    pObj->m_Rot.y = Adjust_theta(pObj->m_Rot.y);
    pObj->m_Rot.z = Adjust_theta(pObj->m_Rot.z);
}

void cEventActor::moveCreateObj() {
    cVec zero;
    zero.set(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < m_WorkNum; i++) {
        cEventActorInfo *pInfo = &m_pInfo[i];
        cEventActorWork *pWork = &m_pWork[i];
        bool isPack = false;
        int packNo = -1;
        int id = g_Sce->getObjIdFromStr(pInfo->m_Name);

        u8 objNo = pInfo->m_ObjNo;
        m_CrntCreateObjNo = objNo;
        pWork->m_Id = id;
        pWork->m_ObjNo = objNo;
        int modelId = getCostumeModelId(id);
        if (modelId == OBJ_ID_NONE) {
            modelId = id;
        }
        int baseId = getBaseEmId(id);
        if (baseId != OBJ_ID_NONE) {
            id = baseId;
        }
        if (isPackEm(modelId)) {
            cDataHolder *pHolder = g_EmdManager.m_pHolder;
            for (int j = 0; j < g_EmdManager.m_Num; j++) {
                modelId = pHolder[j].m_Id;
                if (modelId == OBJ_ID_NONE) {
                    continue;
                }
                packNo = GetEm00CharIndex((eObjId)modelId, (eObjId)id);
                if (packNo != -1) {
                    isPack = true;
                    break;
                }
            }
            if (packNo == -1) {
                m_Flag |= FLAG_ERROR;
                pWork->m_pObj = 0;
                continue;
            }
        }
        pWork->m_ModelId = modelId;
        if (!isPack && !g_DataManager.seeDataAddress((eObjId)id)) {
            pWork->m_Flag |= cEventActorWork::FLAG_DATA;
        }
        if (id == OBJ_ID_EF) {
            pWork->m_pObj = (cObjSimple *)searchObj(OBJ_ID_EF);
            if (pWork->m_pObj) {
                continue;
            }
        }
        pWork->m_Flag |= cEventActorWork::FLAG_CREATED;
        cObjSimple *pObj = (cObjSimple *)CreateEventObj((eObjId)modelId, OBJ_ID_NONE);
        if (isPack) {
            pObj->SetPackIndex(packNo);
        }
        if (pObj && pObj->Initialize()) {
            setObjPos(pObj, zero);
            setObjRot(pObj, zero);
            pObj->m_Scale.x = pObj->m_Scale.y = pObj->m_Scale.z = 1.0f;
            pObj->R0_Init();
            pObj->calcParts();
        } else {
            if (pObj) {
                delObj(pObj);
            } else {
                pWork->m_Flag &= ~cEventActorWork::FLAG_DATA;
            }
            m_Flag |= FLAG_ERROR;
            pObj = 0;
        }
        pWork->m_pObj = pObj;
        if (pObj) {
            pObj->m_pHeap = &RoomHeap;
            pWork->m_pObj->m_ModelFlag |= cObj::MODEL_SUSPEND;
            pWork->m_pObj->m_ObjFlag |= cObj::OBJ_NO_HP_BAR;
            if (!ExtraInitialize((eObjId)pWork->m_Id, i)) {
                delObj(pWork->m_pObj);
                pWork->m_pObj = 0;
                m_Flag |= FLAG_ERROR;
            }
        }
    }

    cObjBase *pJacket = GetJacket();
    if (pJacket && !(pJacket->m_ModelFlag & cObj::MODEL_SUSPEND)) {
        for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
            cObj *pObj = *p;
            if (pObj->m_Id == OBJ_ID_PL01) {
                objArray.erase(p);
                objArray.insert(objArray.end(), pObj);
                break;
            }
        }
    }
    cObjBase *pPaper = ((pl00 *)Getplayer())->m_pPaper;
    if (pPaper && !(pPaper->m_ModelFlag & cObj::MODEL_SUSPEND)) {
        for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
            cObj *pObj = *p;
            if (pObj->m_Id == OBJ_ID_OM76) {
                objArray.erase(p);
                objArray.insert(objArray.end(), pObj);
                break;
            }
        }
    }
    m_Flag |= FLAG_END_CREATE;
}

int cEventActor::isEndCreateObj() const {
    return m_Flag & FLAG_END_CREATE;
}

int cEventActor::isEndNormal() const {
    return (m_Flag & FLAG_ERROR) == 0;
}

void cEventActor::startReleaseObj() {
    for (int i = 0; i < m_WorkNum; i++) {
        cEventActorWork *pWork = &m_pWork[i];
        if (pWork->m_Flag & cEventActorWork::FLAG_CREATED) {
            ExtraRelease(i);
            if (pWork->m_pObj) {
                pWork->m_pObj->setId((eObjId)pWork->m_ModelId);
                ReleaseObj(pWork->m_pObj);
            }
        } else if (pWork->m_pObj) {
            setRno(pWork->m_pObj, 1, 0, 0, 0);
        }
    }
}

int cEventActor::isEndReleaseObj() const {
    for (int i = 0; i < m_WorkNum; i++) {
        cEventActorWork *pWork = &m_pWork[i];
        if ((pWork->m_Flag & cEventActorWork::FLAG_DATA) && !g_DataManager.isUnload((eObjId)pWork->m_Id)) {
            return 0;
        }
    }
    return 1;
}

void cEventActor::releaseWork() {
    if (m_pWork) {
        cHeap::owner(m_pWork)->free(m_pWork);
    }
    m_WorkNum = 0;
}

int cEventActor::getCrntCreateObjNo() const {
    return m_CrntCreateObjNo;
}

void cEventActor::initPlay() {
    for (int i = 0; i < m_WorkNum; i++) {
        m_pWork[i].initPlay();
    }
}

void cEventActor::movePlay() {
    if (EventEnv.isNoCamera()) {
        return;
    }
    cObjBase *pJacket = GetJacket();
    if (pJacket) {
        pJacket->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    int cut = EventEnv.m_CutNo;
    f32 frame = EventEnv.m_CutFrame;
    for (int i = 0; i < m_WorkNum; i++) {
        m_pWork[i].movePlay(cut, frame);
    }
}

void cEventActor::quitPlay() {
    for (int i = 0; i < m_WorkNum; i++) {
        m_pWork[i].quitPlay();
    }
}

s8 cEventActor::getObjIndex(u16 id, u8 no) const {
    for (int i = 0; i < m_WorkNum; i++) {
        const cEventActorWork *pWork = &m_pWork[i];
        if (pWork->m_Id == id && pWork->m_ObjNo == no) {
            return i;
        }
    }
    return INDEX_NONE;
}

cObjBase *cEventActor::getObjPtr(u16 id, u8 no) const {
    for (int i = 0; i < m_WorkNum; i++) {
        const cEventActorWork *pWork = &m_pWork[i];
        if (pWork->m_pObj && pWork->m_Id == id && pWork->m_ObjNo == no) {
            return pWork->m_pObj;
        }
    }
    return 0;
}

int cEventActor::isMotionFrame(s8 actor, u8 cut, u8 type, f32 frame) const {
    if (actor >= m_WorkNum) {
        return 0;
    }
    return m_pWork[actor].isMotionFrame(cut, type, frame);
}

f32 cEventActor::getMotMainPassing(s8 actor, u8 cut, u8 type, f32 frame) const {
    if (actor >= m_WorkNum) {
        return 0.0f;
    }
    return m_pWork[actor].getMotMainPassing(cut, type, frame);
}

f32 cEventActor::getMotMainPassing(s8 actor) const {
    if (actor >= m_WorkNum) {
        return 0.0f;
    }
    return m_pWork[actor].getMotMainPassing();
}

cObj *cEventActor::searchObj(eObjId id) {
    for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
        cObj *pObj = *p;
        if (pObj->m_Id == id) {
            return pObj;
        }
    }
    return 0;
}

int cEventActor::getMainMotionLength(s8 actor, int cut) const {
    const cEventActorWork *pWork = &m_pWork[actor];
    if (pWork->m_pCut[cut].m_pMain == 0) {
        return 0;
    }
    return pWork->m_pCut[cut].m_pMain->m_FrameNum;
}

int cEventActor::getLoopMotionLength(s8 actor, int cut) const {
    const cEventActorWork *pWork = &m_pWork[actor];
    if (pWork->m_pCut[cut].m_pLoop == 0) {
        return 0;
    }
    return pWork->m_pCut[cut].m_pLoop->m_FrameNum;
}

int cEventActor::getLoopMotionLengthNoRepeat(s8 actor, int cut) const {
    const cEventActorWork *pWork = &m_pWork[actor];
    if (pWork->m_pCut[cut].m_Flag & cEventActorCut::FLAG_REPEAT_MOTION) {
        return 0;
    }
    if (pWork->m_pCut[cut].m_pLoop == 0) {
        return 0;
    }
    return pWork->m_pCut[cut].m_pLoop->m_FrameNum;
}

int cEventActor::isRepeatMotion(s8 actor, int cut) const {
    const cEventActorWork *pWork = &m_pWork[actor];
    return pWork->m_pCut[cut].m_Flag & cEventActorCut::FLAG_REPEAT_MOTION;
}

int cEventActor::isHaveMainMotion(s8 actor, int cut) const {
    const cEventActorWork *pWork = &m_pWork[actor];
    return pWork->m_pCut[cut].m_pMain != 0;
}

void cEventActor::setSoftColor(u16 id, u8 no) {
    int index = getObjIndex(id, no);
    m_pWork[index].m_Flag |= cEventActorWork::FLAG_SOFT_COLOR;
}

s16 cEventActor::debugGetMotionLength(s8 actor, u8 cut, u8 type) const {
    switch (type) {
    case MOTION_MAIN:
        return getMainMotionLength(actor, cut);
    case MOTION_LOOP:
        return getLoopMotionLengthNoRepeat(actor, cut);
    }
    return 0;
}

int cEventActor::debugGetLoopMotionNo(s8 actor, int cut) const {
    return m_pWork[actor].m_pCut[cut].m_LoopNo;
}

int cEventActor::ExtraInitialize(eObjId id, int no) {
    int isBust;
    int isNoMesh = 0;
    cVec pos;
    cVec rot;
    cEventActorWork *pWork = &m_pWork[no];
    int event = EventEnv.m_EventNo;
    int otOffset = 0;
    isBust = 0;
    int ret = 0;
    cObj *pParent = 0;
    int texNo = -1;
    int isOneBody = 0;
    cPlBase *pPl;
    cObj *pChild;

    pWork->m_PendulumId = OBJ_ID_NONE;
    pWork->m_pHide = 0;
    if (isIdBetween(id, OBJ_ID_EM, OBJ_ID_OM)) {
        isOneBody = 1;
    }
    if (isIdBetween(id, OBJ_ID_OM, OBJ_ID_EF)) {
        isNoMesh = 1;
        isOneBody = 0;
    }
    if (isIdBetween(id, OBJ_ID_EL30, OBJ_ID_EL40)) {
        isOneBody = 1;
    }
    if (isIdUsed(id)) {
        pWork->m_pObj->setId(id);
    }

    switch (id) {
    case OBJ_ID_EL00: {
        pPl = Getplayer();
        pl01 *pJacket = (pl01 *)GetJacket();
        if (!pJacket) {
            break;
        }
        pJacket->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pJacket->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        pJacket->SetParent(pWork->m_pObj, MAN_WAIST);
        pJacket->m_ObjFlag |= cObj::CLOTH_RESET;
        pJacket->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        cOmWeapon *pPaper = (cOmWeapon *)((pl00 *)pPl)->m_pPaper;
        if (pPaper) {
            pPaper->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
            pPaper->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            pos.x = 0.0f;
            pos.y = 0.047f;
            switch (CoreSave.getCostumeNo()) {
            case COSTUME_DEVIL_HAND:
            case COSTUME_DEVIL_HAND_END:
            case COSTUME_KARATE:
            case COSTUME_KARATE_END:
                pos.z = -0.155f;
                break;
            default:
                pos.z = -0.14f;
                break;
            }
            rot.set(0.0f, 0.0f, 0.0f);
            pPaper->setParent((cGameObj *)(cObj *)pWork->m_pObj, MAN_CHEST, pos, rot);
        }
        pWork->m_ChildId = OBJ_ID_PL01;
        pWork->m_pChild = pJacket;
        pWork->m_pChildParent = pPl;
        pWork->m_pPaper = pPaper;
        if (pWork->m_pObj) {
            pWork->m_pObj->setMeshDisplay("RH_01", false);
            pWork->m_pObj->setMeshDisplay("LH_01", false);
            pWork->m_pObj->setMeshDisplay("LH_02", false);
        }
        ret = 1;
        break;
    }
    case OBJ_ID_EL01:
        ret = linkType2(getObjPtr(OBJ_ID_EL00, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL02:
        if (!pWork->m_pObj) {
            break;
        }
        pWork->m_pObj->setMeshDisplay("RH_01", false);
        pWork->m_pObj->setMeshDisplay("LH_01", false);
        pWork->m_pObj->setMeshDisplay("LH_02", false);
        ret = linkType1(getObjPtr(OBJ_ID_EL00, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL03:
        if (CoreSave.getCostumeNo() != COSTUME_KARATE && CoreSave.getCostumeNo() != COSTUME_KARATE_END) {
            pWork->m_pHide = GetJacket();
        }
        ret = 1;
        break;
    case OBJ_ID_EL05: {
        pPl = Getplayer();
        pl01 *pJacket = (pl01 *)GetJacket();
        if (!pJacket) {
            break;
        }
        pJacket->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pJacket->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        pJacket->SetParent(pWork->m_pObj, MAN_WAIST);
        pJacket->m_ObjFlag |= cObj::CLOTH_RESET;
        pJacket->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        pWork->m_ChildId = OBJ_ID_PL02;
        pWork->m_pChild = pJacket;
        pWork->m_pChildParent = pPl;
        if (pWork->m_pObj) {
            pWork->m_pObj->setMeshDisplay("RH_01", false);
        }
        ret = 1;
        break;
    }
    case OBJ_ID_EL06:
        ret = linkType2(getObjPtr(OBJ_ID_EL05, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL07:
        ret = linkType1(getObjPtr(OBJ_ID_EL05, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL0A:
        if (pWork->m_ModelId == id) {
            pChild = CreateEventObj(OBJ_ID_EL0D, OBJ_ID_NONE);
            if (pChild) {
                if (pChild->Initialize()) {
                    if (!linkParts(pWork->m_pObj, MAN_CHEST, (cObjBase *)pChild, cObjSimple::SHOULDERS_CHEST)) {
                        break;
                    }
                    if (!linkParts(pWork->m_pObj, MAN_COLLAR_R, (cObjBase *)pChild, cObjSimple::SHOULDERS_COLLAR_R)) {
                        break;
                    }
                    if (!linkParts(pWork->m_pObj, MAN_COLLAR_R_2, (cObjBase *)pChild, cObjSimple::SHOULDERS_COLLAR_R_2)) {
                        break;
                    }
                    if (!linkParts(pWork->m_pObj, MAN_SHOULDER_R, (cObjBase *)pChild, cObjSimple::SHOULDERS_SHOULDER_R)) {
                        break;
                    }
                    if (!linkParts(pWork->m_pObj, MAN_COLLAR_L, (cObjBase *)pChild, cObjSimple::SHOULDERS_COLLAR_L)) {
                        break;
                    }
                    if (!linkParts(pWork->m_pObj, MAN_COLLAR_L_2, (cObjBase *)pChild, cObjSimple::SHOULDERS_COLLAR_L_2)) {
                        break;
                    }
                    if (!linkParts(pWork->m_pObj, MAN_SHOULDER_L, (cObjBase *)pChild, cObjSimple::SHOULDERS_SHOULDER_L)) {
                        break;
                    }
                    ((cObjSimple *)pChild)->SetParentInfo(pWork->m_pObj, -1, ZeroVec, ZeroVec);
                    ((cObjSimple *)pChild)->m_ParentType = cObjSimple::PARENT_SHOULDERS;
                    pChild->m_OtOffset = -3;
                    pWork->m_ChildId = OBJ_ID_EL0D;
                    pWork->m_pChild = pChild;
                }
            }
        }
        otOffset = event == 0x24 ? 4 : 0;
        isBust = 1;
        ret = 1;
        break;
    case OBJ_ID_EL0B:
        otOffset = event != 0x24 ? -2 : 2;
        pParent = getObjPtr(OBJ_ID_EL0A, 0);
        ret = linkType2((cObjBase *)pParent, pWork->m_pObj);
        pWork->m_PendulumId = OBJ_ID_EMA0;
        break;
    case OBJ_ID_EL0C:
        otOffset = event == 0x24 ? 4 : 0;
        ret = linkType1(getObjPtr(OBJ_ID_EL0A, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL10:
        pWork->m_PendulumId = OBJ_ID_EM50;
        if (event != 0x22) {
            pWork->m_pObj->SetRingFlag(true);
        }
        ret = 1;
        break;
    case OBJ_ID_EL11:
        ret = linkType2(getObjPtr(OBJ_ID_EL10, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL12:
        ret = linkType1(getObjPtr(OBJ_ID_EL10, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL1A:
        isOneBody = 1;
    case OBJ_ID_EL15:
        pChild = CreateEventObj(OBJ_ID_EM53, OBJ_ID_NONE);
        if (pChild) {
            if (!pChild->Initialize()) {
                break;
            }
            ((cEm53 *)pChild)->SetParent(pWork->m_pObj, MAN_CHEST);
            pChild->m_ObjFlag |= cObj::CLOTH_RESET;
            pChild->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        }
        pWork->m_ChildId = OBJ_ID_EM53;
        pWork->m_pChild = pChild;
        isBust = 1;
        ret = 1;
        break;
    case OBJ_ID_EL16:
        otOffset = -2;
        pWork->m_PendulumId = OBJ_ID_EM52;
        pParent = getObjPtr(OBJ_ID_EL15, 0);
        ret = linkType2((cObjBase *)pParent, pWork->m_pObj);
        break;
    case OBJ_ID_EL17:
        ret = linkType1(getObjPtr(OBJ_ID_EL15, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL18: {
        int index = getObjIndex(OBJ_ID_EL15, 0);
        if (index != INDEX_NONE) {
            pWork->m_pHide = m_pWork[index].m_pChild;
            ret = 1;
        }
        break;
    }
    case OBJ_ID_EL21:
        ret = linkType2(getObjPtr(OBJ_ID_EL20, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL22:
        ret = linkType1(getObjPtr(OBJ_ID_EL20, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL25:
        pChild = CreateEventObj(OBJ_ID_EL28, OBJ_ID_NONE);
        if (pChild) {
            if (!pChild->Initialize()) {
                break;
            }
            ((cEm57 *)pChild)->SetParent(pWork->m_pObj, MAN_WAIST);
            pChild->m_ObjFlag |= cObj::CLOTH_RESET;
            pChild->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        }
        pWork->m_ChildId = OBJ_ID_EM57;
        pWork->m_pChild = pChild;
        if (pWork->m_pObj) {
            pWork->m_pObj->setMeshDisplay("LH_01", false);
            pWork->m_pObj->setMeshDisplay("LH_02", false);
        }
        ret = 1;
        break;
    case OBJ_ID_EL26:
        otOffset = -2;
        pWork->m_PendulumId = OBJ_ID_EM56;
        pParent = getObjPtr(OBJ_ID_EL25, 0);
        ret = linkType2((cObjBase *)pParent, pWork->m_pObj);
        if (pWork->m_pObj) {
            pWork->m_pObj->setMeshDisplay("z_10", false);
        }
        break;
    case OBJ_ID_EL27:
        if (!pWork->m_pObj) {
            break;
        }
        pWork->m_pObj->setMeshDisplay("LH_01", false);
        ret = linkType1(getObjPtr(OBJ_ID_EL25, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL42:
        ret = linkType1(getObjPtr(OBJ_ID_EL41, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL47:
        ret = linkType1(getObjPtr(OBJ_ID_EL46, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EL4A:
        pWork->m_PendulumId = OBJ_ID_EM1C;
        isOneBody = 1;
        isBust = 1;
        ret = 1;
        break;
    case OBJ_ID_EL50:
    case OBJ_ID_EL76:
        otOffset = -10;
        ret = 1;
        break;
    case OBJ_ID_EL6E:
        ret = linkType3(getObjPtr(OBJ_ID_EL34, pWork->m_ObjNo), pWork->m_pObj);
        break;
    case OBJ_ID_EM11:
        pChild = CreateEventObj(OBJ_ID_EM12, OBJ_ID_NONE);
        if (pChild) {
            if (!pChild->Initialize()) {
                break;
            }
            ((cEm12 *)pChild)->SetParent(pWork->m_pObj, MAN_CHEST);
            pChild->m_ObjFlag |= cObj::CLOTH_RESET;
            pChild->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        }
        pWork->m_ChildId = OBJ_ID_EM12;
        pWork->m_pChild = pChild;
        ret = 1;
        break;
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM70:
    case OBJ_ID_EM74:
        pWork->m_PendulumId = id;
        ret = 1;
        break;
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM43:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM4C:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM4E:
        texNo = 0;
        ret = 1;
        break;
    case OBJ_ID_EM60:
        pChild = CreateEventObj(OBJ_ID_OM74, OBJ_ID_NONE);
        if (pChild) {
            if (!pChild->Initialize()) {
                break;
            }
            pos.set(0.0f, 0.0f, 0.0f);
            rot.set(0.0f, 0.0f, 0.0f);
            if (pWork->m_pObj) {
                ((cOmWeapon *)pChild)->setParent((cGameObj *)(cObj *)pWork->m_pObj, MAN_CHEST, pos, rot);
            }
            ((cOmWeapon *)pChild)->setWing();
        }
        pWork->m_ChildId = OBJ_ID_OM74;
        pWork->m_pChild = pChild;
    case OBJ_ID_EM65:
    case OBJ_ID_EM66:
    case OBJ_ID_EM6A:
        isOneBody = 0;
        ret = 1;
        break;
    case OBJ_ID_EM6B:
    case OBJ_ID_EM6C:
        isOneBody = 0;
        ret = linkType5(getObjPtr(OBJ_ID_EM6A, 0), pWork->m_pObj);
        break;
    case OBJ_ID_EM71:
        pWork->m_PendulumId = id;
        texNo = 0;
        ret = 1;
        break;
    case OBJ_ID_EM72:
        pWork->m_PendulumId = id;
        texNo = 1;
        ret = 1;
        break;
    case OBJ_ID_EM73:
        pWork->m_PendulumId = id;
        texNo = 2;
        ret = 1;
        break;
    case OBJ_ID_EM76:
        if (pWork->m_pObj) {
            pWork->m_pObj->setMeshDisplay("magic-h", false);
        }
        pChild = CreateEventObj(OBJ_ID_OM6E, OBJ_ID_NONE);
        if (pChild) {
            if (!pChild->Initialize()) {
                break;
            }
            pos.set(0.0f, 0.0f, 0.0f);
            rot.set(0.0f, 0.0f, 0.0f);
            if (pWork->m_pObj) {
                ((cOmWeapon *)pChild)->setParent((cGameObj *)(cObj *)pWork->m_pObj, MAN_HEAD, pos, rot);
            }
        }
        pWork->m_ChildId = OBJ_ID_OM6E;
        pWork->m_pChild = pChild;
    case OBJ_ID_EM75:
        if (pWork->m_pObj) {
            pWork->m_pObj->setMeshDisplay("misso_h", false);
            pWork->m_pObj->setMeshDisplay("misso_1", false);
            pWork->m_pObj->setMeshDisplay("misso_2", false);
            pWork->m_pObj->setMeshDisplay("misso_3", false);
            pWork->m_pObj->setMeshDisplay("misso_4", false);
            pWork->m_pObj->setMeshDisplay("dolil1", false);
            pWork->m_pObj->setMeshDisplay("dolil2", false);
            pWork->m_pObj->setMeshDisplay("Z_te_DR", true);
            pWork->m_pObj->setMeshDisplay("A_te_DR", true);
            pWork->m_pObj->setMeshDisplay("Z_te_DL", true);
            pWork->m_pObj->setMeshDisplay("A_te_DL", true);
        }
        ret = 1;
        break;
    case OBJ_ID_EM1C:
        pWork->m_PendulumId = id;
        isBust = 1;
        ret = 1;
        break;
    case OBJ_ID_OM66:
        pWork->m_pObj->m_ModelFlag |= cModel::MODEL_40000;
        ret = 1;
        break;
    case OBJ_ID_EM63:
    case OBJ_ID_EM64:
        isOneBody = 0;
        ret = 1;
        break;
    case OBJ_ID_OMB8:
    case OBJ_ID_OMB9:
    case OBJ_ID_OMBA:
        isNoMesh = 0;
        ret = 1;
        break;
    default:
        ret = 1;
        break;
    }

    if (pWork->m_PendulumId != OBJ_ID_NONE) {
        if (pParent) {
            pWork->m_pObj->SetPendulum((eObjId)pWork->m_PendulumId, pParent);
        } else {
            pWork->m_pObj->SetPendulum((eObjId)pWork->m_PendulumId, 0);
        }
    }
    if (isBust) {
        pWork->m_pObj->SetBustFlag(true);
        pWork->m_Flag |= cEventActorWork::FLAG_BUST;
    }
    if (isOneBody) {
        pWork->m_pObj->SetOneBodyFlag(true);
    }
    if (texNo != -1) {
        pWork->m_pObj->SetTexChange(texNo);
    }
    if (otOffset) {
        pWork->m_pObj->m_OtOffset = otOffset;
    }
    if (isNoMesh) {
        MESH *pMesh = pWork->m_pObj->getMeshPtr(0);
        while (pMesh) {
            if (pMesh->m_Layer >= 0x40) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
            pMesh = pMesh->m_pNext;
        }
    }
    return ret;
}

/* GUESS: the name */
static inline void hangJacket(pl01 *pJacket, cObj *pParent) {
    pJacket->SetParent(pParent, MAN_WAIST);
    pJacket->m_ObjFlag |= cObj::CLOTH_RESET;
}

void cEventActor::ExtraRelease(int no) {
    cVec pos;
    cVec rot;
    cEventActorWork *pWork = &m_pWork[no];
    pl01 *pJacket;

    switch (pWork->m_Id) {
    case OBJ_ID_PL00:
    case OBJ_ID_EL00:
        if (pWork->m_pChild) {
            pJacket = (pl01 *)pWork->m_pChild;
            hangJacket(pJacket, pWork->m_pChildParent);
            pJacket->m_ModelFlag &= ~cModel::MODEL_CLIP_OFF;
        }
        if (pWork->m_pPaper) {
            cOmWeapon *pPaper = (cOmWeapon *)pWork->m_pPaper;
            pos.x = 0.0f;
            pos.y = 0.047f;
            switch (CoreSave.getCostumeNo()) {
            case COSTUME_DEVIL_HAND:
            case COSTUME_DEVIL_HAND_END:
            case COSTUME_KARATE:
            case COSTUME_KARATE_END:
                pos.z = -0.155f;
                break;
            default:
                pos.z = -0.14f;
                break;
            }
            rot.set(0.0f, 0.0f, 0.0f);
            pPaper->setParent((cGameObj *)pWork->m_pChildParent, MAN_CHEST, pos, rot);
        }
        break;
    case OBJ_ID_EL05:
        if (pWork->m_pChild) {
            pJacket = (pl01 *)pWork->m_pChild;
            hangJacket(pJacket, pWork->m_pChildParent);
        }
        break;
    case OBJ_ID_EM11:
    case OBJ_ID_EM60:
    case OBJ_ID_EL0A:
    case OBJ_ID_EL15:
    case OBJ_ID_EL1A:
    case OBJ_ID_EL25:
        if (pWork->m_pChild) {
            ReleaseObj(pWork->m_pChild);
        }
        break;
    case OBJ_ID_EM76:
        if (pWork->m_pChild) {
            ReleaseObj(pWork->m_pChild);
        }
        break;
    }
}

void cEventActorWork::initPlay() {
}

void cEventActorWork::movePlay(int cut, f32 frame) {
    if (!m_pObj) {
        return;
    }
    movePlaySetMotionParam(cut, frame);
    movePlaySetColorParam(cut, frame);
    if (m_pMotion) {
        setRno(m_pObj, cObj::R0_SCENARIO, 0, 0, 0);
        movePlayMotion();
        movePlayColor();
        EventEnv.callExtraPlayMoveObj(m_pObj, m_ObjNo);
    } else {
        movePlaySuspend();
    }
    m_pMotionOld = m_pMotion;
}

void cEventActorWork::movePlaySetMotionParam(int cut, f32 frame) {
    MOTION_DATA *pMain = m_pCut[cut].m_pMain;
    MOTION_DATA *pLoop = m_pCut[cut].m_pLoop;
    u16 length = getMainMotionLength(cut);
    u32 cutLength = EventCamera.getCutLength(cut);

    if (pMain) {
        f32 last = length - 1.0f;
        if (frame <= last) {
            m_MotionFrame = frame;
            m_MotionNo = cut;
            m_pMotion = pMain;
            m_LoopTimes = 0;
            m_MotionType = MOTION_MAIN;
            return;
        } else if (!pLoop && length >= cutLength) {
            m_MotionFrame = last;
            m_MotionNo = cut;
            m_pMotion = pMain;
            m_LoopTimes = 0;
            m_MotionType = MOTION_MAIN;
            return;
        }
    }
    if (pLoop) {
        int startCut = m_pCut[cut].m_LoopStartCut;
        int startFrame = m_pCut[cut].m_LoopStartFrame;
        int loopLength = getLoopMotionLength(cut);
        f32 pass = EventEnv.getPassFrameFrom(startCut, startFrame);
        m_MotionType = MOTION_LOOP;
        m_MotionNo = m_pCut[cut].m_LoopNo;
        m_pMotion = pLoop;
        int times = (int)pass / loopLength;
        m_LoopTimes = times;
        m_MotionFrame = pass - (f32)(loopLength * times);
    } else {
        m_MotionFrame = 0.0f;
        m_MotionNo = 0;
        m_pMotion = 0;
        m_LoopTimes = 0;
        m_MotionType = MOTION_NONE;
    }
}

void cEventActorWork::movePlaySetColorParam(int cut, f32 frame) {
    MOTION_DATA *pMain = m_pCut[cut].m_pMainColor;
    MOTION_DATA *pLoop = m_pCut[cut].m_pLoopColor;
    u16 length = getMainColorLength(cut);
    u32 cutLength = EventCamera.getCutLength(cut);

    if (pMain) {
        f32 last = length - 1.0f;
        if (frame <= last) {
            m_pColorMotion = pMain;
            m_ColorFrame = frame;
            return;
        } else if (!pLoop && length >= cutLength) {
            m_pColorMotion = pMain;
            m_ColorFrame = last;
            return;
        }
    }
    if (pLoop) {
        int startCut = m_pCut[cut].m_ColorLoopStartCut;
        int startFrame = m_pCut[cut].m_ColorLoopStartFrame;
        int loopLength = getLoopColorLength(cut);
        f32 pass = EventEnv.getPassFrameFrom(startCut, startFrame);
        int times = (int)pass / loopLength;
        m_pColorMotion = pLoop;
        m_ColorFrame = pass - (f32)(loopLength * times);
    } else {
        m_pColorMotion = 0;
        m_ColorFrame = 0.0f;
    }
}

void cEventActorWork::movePlayMotion() {
    cObjSimple *pObj = m_pObj;
    bool isFirst = false;

    if (pObj->m_pMesh) {
        if (EventEnv.m_CutFrame == 0.0f) {
            if (pObj->m_ModelFlag & cObj::MODEL_SUSPEND) {
                pObj->m_ObjFlag |= cObj::CLOTH_RESET;
            } else {
                isFirst = true;
                pObj->m_ObjFlag |= cObj::CLOTH_RESET;
            }
        }
        pObj->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    } else {
        pObj->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    *pObj->m_pLocalPos = cVec(0.0f, 0.0f, 0.0f);
    pObj->m_Rot = cVec(0.0f, 0.0f, 0.0f);
    pObj->m_Scale = cVec(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < pObj->getPartsNum(); i++) {
        cParts *pParts = pObj->getParts(i);
        if (!(i == MAN_BUST && (m_Flag & FLAG_BUST))) {
            pParts->m_Rot.x = 0.0f;
            pParts->m_Rot.y = 0.0f;
            pParts->m_Rot.z = 0.0f;
        }
        pParts->m_Scale.x = 1.0f;
        pParts->m_Scale.y = 1.0f;
        pParts->m_Scale.z = 1.0f;
        pParts->m_RotAdd.x = 0.0f;
        pParts->m_RotAdd.y = 0.0f;
        pParts->m_RotAdd.z = 0.0f;
    }
    if (pObj->m_pMotionData != m_pMotion) {
        setMotionInfo(pObj, (u32)m_pMotion, 0, 0, 1.0f, m_MotionFrame, 0);
    } else {
        pObj->m_MotionFrame = m_MotionFrame;
    }
    moveMotion(pObj);
    *pObj->m_pPos = pObj->m_MotionPos;
    pObj->m_Rot = (const f32 *)&pObj->m_MotionRot;
    pObj->m_Scale = pObj->m_MotionScale;
    pObj->m_MotionPosOld = pObj->m_MotionPos;
    pObj->m_Color.w = 1.0f;
    pObj->m_MotionPosDiff.x = 0.0f;
    pObj->m_MotionPosDiff.y = 0.0f;
    pObj->m_MotionPosDiff.z = 0.0f;
    if (pObj->m_pMesh) {
        ctrlChildObj(true, isFirst);
    }
}

void cEventActorWork::movePlayColor() {
    if (m_Flag & FLAG_SOFT_COLOR) {
        return;
    }
    if (m_pColorMotion) {
        MOTION_DATA *pMotion = m_pColorMotion;
        f32 frame = m_ColorFrame;
        f32 r = MotionIsHaveParam(pMotion, -1, 0) ? MotionGetParam(pMotion, -1, 0, frame) : 0.0f;
        f32 g = MotionIsHaveParam(pMotion, -1, 1) ? MotionGetParam(pMotion, -1, 1, frame) : 0.0f;
        f32 b = MotionIsHaveParam(pMotion, -1, 2) ? MotionGetParam(pMotion, -1, 2, frame) : 0.0f;
        f32 a = MotionIsHaveParam(pMotion, -1, 3) ? MotionGetParam(pMotion, -1, 3, frame) : 1.0f;
        m_pObj->m_Color.x = 1.0f - r;
        m_pObj->m_Color.y = 1.0f - g;
        m_pObj->m_Color.z = 1.0f - b;
        m_pObj->m_Color.w = RoundFloat(a, 1.0f / 128.0f);
        if (m_pObj->m_Color.x < 0.0f) {
            m_pObj->m_Color.x = 0.0f;
        }
        if (m_pObj->m_Color.y < 0.0f) {
            m_pObj->m_Color.y = 0.0f;
        }
        if (m_pObj->m_Color.z < 0.0f) {
            m_pObj->m_Color.z = 0.0f;
        }
        if (m_pObj->m_Color.w < 0.0f) {
            m_pObj->m_Color.w = 0.0f;
        }
    } else {
        MESH *pMesh = m_pObj->getMeshPtr(0);
        int num = m_pObj->getMeshNum();
        for (int i = 0; i < num; i++) {
            pMesh->m_Color.r = 1.0f;
            pMesh->m_Color.g = 1.0f;
            pMesh->m_Color.b = 1.0f;
            pMesh->m_Color.a = 1.0f;
            pMesh = pMesh->m_pNext;
        }
    }
    if (m_pObj->m_Color.w == 1.0f) {
        m_pObj->m_ModelFlag &= ~cObj::MODEL_FADE;
    } else {
        m_pObj->m_ModelFlag |= cObj::MODEL_FADE;
    }
}

void cEventActorWork::movePlayPendulum() {
    if (m_pMotionOld) {
        int num = m_pObj->getPartsNum();
        for (int i = 0; i < num; i++) {
            m_pObj->getParts(i)->m_PartsFlag |= 0x20;
        }
    } else {
        int num = m_pObj->getPartsNum();
        for (int i = 0; i < num; i++) {
            m_pObj->getParts(i)->m_PartsFlag |= 0x40;
        }
    }
}

void cEventActorWork::movePlaySuspend() {
    m_pObj->m_ModelFlag |= cObj::MODEL_SUSPEND;
    m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    ctrlChildObj(false, false);
}

void cEventActorWork::quitPlay() {
}

int cEventActorWork::isMotionFrame(u8 cut, u8 type, f32 frame) const {
    if (m_MotionNo != cut) {
        return 0;
    }
    if (m_MotionType != type) {
        return 0;
    }
    if (m_MotionFrame != frame) {
        return 0;
    }
    return 1;
}

/* the frames of the main motions from the first cut to this moment */
f32 cEventActorWork::getMotMainPassing(u8 cut, u8 type, f32 frame) const {
    f32 sum = 0.0f;

    for (int i = 0; i < cut; i++) {
        sum += m_pCut[i].getMainLength();
    }
    f32 length = m_pCut[cut].getMainLength();
    if (type == MOTION_MAIN) {
        if (length != 0.0f) {
            if (frame > length - 1.0f) {
                frame = length - 1.0f;
            }
            sum += frame;
        }
    } else {
        if (length != 0.0f) {
            sum += length - 1.0f;
        }
    }
    return sum;
}

s16 cEventActorWork::getMainMotionLength(int cut) const {
    return m_pCut[cut].getMainLength();
}

s16 cEventActorWork::getLoopMotionLength(int cut) const {
    return m_pCut[cut].getLoopLength();
}

s16 cEventActorWork::getMainColorLength(int cut) const {
    return m_pCut[cut].getMainColorLength();
}

s16 cEventActorWork::getLoopColorLength(int cut) const {
    return m_pCut[cut].getLoopColorLength();
}

static inline void showObj(cObj *pObj) {
    pObj->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
    pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
}

static inline void hideObj(cObj *pObj) {
    pObj->m_ModelFlag |= cObj::MODEL_SUSPEND;
    pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
}

void cEventActorWork::ctrlChildObj(bool disp, bool first) {
    MOTION_DATA *pMainOld = 0;
    if (EventEnv.m_CutFrame == 0.0f) {
        int cut = EventEnv.m_CutNo - 1;
        pMainOld = m_pCut[cut].m_pMain;
    }

    switch (m_ChildId) {
    case OBJ_ID_PL01: {
        cObj *pChild = m_pChild;
        if (pChild && disp) {
            if (EventEnv.m_CutFrame == 0.0f) {
                if (first) {
                    pChild->m_ObjFlag |= cObj::CLOTH_FOLLOW;
                } else if (!pMainOld) {
                    pChild->m_ObjFlag |= cObj::CLOTH_RESET;
                }
            }
            showObj(pChild);
            ((pl01 *)pChild)->SetParent(m_pObj, MAN_WAIST);
        }
        cObj *pPaper = m_pPaper;
        if (pPaper) {
            if (disp) {
                showObj(pPaper);
            } else {
                hideObj(pPaper);
            }
        }
        break;
    }
    case OBJ_ID_PL02: {
        cObj *pChild = m_pChild;
        if (pChild && disp) {
            if (EventEnv.m_CutFrame == 0.0f) {
                if (first) {
                    pChild->m_ObjFlag |= cObj::CLOTH_FOLLOW;
                } else if (!pMainOld) {
                    pChild->m_ObjFlag |= cObj::CLOTH_RESET;
                }
            }
            showObj(pChild);
            ((pl01 *)pChild)->SetParent(m_pObj, MAN_WAIST);
        }
        break;
    }
    case OBJ_ID_EL0D: {
        cObj *pChild = m_pChild;
        if (pChild) {
            if (disp) {
                showObj(pChild);
            } else {
                hideObj(pChild);
            }
        }
        break;
    }
    case OBJ_ID_EM53: {
        cObj *pChild = m_pChild;
        if (pChild) {
            if (disp) {
                if (first) {
                    pChild->m_ObjFlag |= cObj::CLOTH_FOLLOW;
                } else if (pChild->m_ModelFlag & cObj::MODEL_SUSPEND) {
                    pChild->m_ObjFlag |= cObj::CLOTH_RESET;
                }
                showObj(pChild);
            } else {
                hideObj(pChild);
            }
        }
        break;
    }
    case OBJ_ID_EM57: {
        cObj *pChild = m_pChild;
        if (pChild) {
            if (disp) {
                if (first) {
                    pChild->m_ObjFlag |= cObj::CLOTH_FOLLOW;
                } else if (pChild->m_ModelFlag & cObj::MODEL_SUSPEND) {
                    pChild->m_ObjFlag |= cObj::CLOTH_RESET;
                }
                showObj(pChild);
            } else {
                hideObj(pChild);
            }
        }
        break;
    }
    case OBJ_ID_EM12: {
        cObj *pChild = m_pChild;
        if (pChild) {
            if (disp) {
                if (first) {
                    pChild->m_ObjFlag |= cObj::CLOTH_FOLLOW;
                } else if (pChild->m_ModelFlag & cObj::MODEL_SUSPEND) {
                    pChild->m_ObjFlag |= cObj::CLOTH_RESET;
                }
                showObj(pChild);
            } else {
                hideObj(pChild);
            }
        }
        break;
    }
    case OBJ_ID_OM6E:
    case OBJ_ID_OM74: {
        cObj *pChild = m_pChild;
        if (pChild) {
            if (disp) {
                showObj(pChild);
            } else {
                hideObj(pChild);
            }
        }
        break;
    }
    }

    if (EventEnv.m_CutFrame == 0.0f && m_Id == OBJ_ID_EL03) {
        cObjBase *pParent = 0;
        int index = EventActor.getObjIndex(OBJ_ID_EL00, 0);
        if (index != cEventActor::INDEX_NONE && EventActor.isHaveMainMotion(index, EventEnv.m_CutNo)) {
            pParent = EventActor.getObjPtr(OBJ_ID_EL00, 0);
        }
        index = EventActor.getObjIndex(OBJ_ID_EL05, 0);
        if (index != cEventActor::INDEX_NONE && EventActor.isHaveMainMotion(index, EventEnv.m_CutNo)) {
            pParent = EventActor.getObjPtr(OBJ_ID_EL05, 0);
        }
        if (pParent) {
            cParts *pParts[2];
            pParts[0] = pParent->getParts(MAN_WAIST);
            pParts[1] = m_pObj->getParts(0);
            if (pParts[0] && pParts[1]) {
                pParts[1]->m_pParentParts = pParts[0];
            }
            m_pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
        }
    }
    if (m_pHide && disp) {
        hideObj(m_pHide);
    }
}

cEventActor EventActor;
