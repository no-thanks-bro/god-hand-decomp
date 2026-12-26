#include <new>
#include <stl_algobase.h>

#include "cEventActor.h"
#include "cDataManager.h"
#include "cEventCamera.h"
#include "cEventEnv.h"
#include "cHeap.h"
#include "cObjPtrArrayWrapper.h"
#include "cTaskManager.h"
#include "dbObj.h"
#include "memory.h"
#include "motion.h"
#include "motion_math.h"
#include "pl00.h"
#include "pl01.h"
#include "string.h"
#include "include_asm.h"

/* the names of the kinds of hanging in cObjSimple::m_ParentType. GUESS: the names */
enum eParentType {
    PARENT_TYPE_1 = 1,
    PARENT_TYPE_2 = 2,
    PARENT_TYPE_3 = 3,
    PARENT_TYPE_4 = 4,
    PARENT_TYPE_5 = 5 /* the whole model, no single part */
};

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
    if (linkParts(pParent, 2, pObj, 0) && linkParts(pParent, 3, pObj, 1) && linkParts(pParent, 4, pObj, 2)) {
        pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
        pObj->m_ParentType = PARENT_TYPE_2;
        return 1;
    }
    return 0;
}

static int linkType1(cObjBase *pParent, cObjSimple *pObj) {
    if (!pObj || !pParent) {
        return 0;
    }
    if (linkParts(pParent, 15, pObj, 0) && linkParts(pParent, 16, pObj, 1) && linkParts(pParent, 9, pObj, 17) &&
        linkParts(pParent, 10, pObj, 18)) {
        pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
        pObj->m_ParentType = PARENT_TYPE_1;
        return 1;
    }
    return 0;
}

static int linkType3(cObjBase *pParent, cObjSimple *pObj) {
    if (!pObj || !pParent) {
        return 0;
    }
    if (linkParts(pParent, 9, pObj, 0) && linkParts(pParent, 10, pObj, 1)) {
        pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
        pObj->m_ParentType = PARENT_TYPE_3;
        return 1;
    }
    return 0;
}

static int linkType5(cObjBase *pParent, cObjSimple *pObj) {
    if (!pObj || !pParent) {
        return 0;
    }
    pObj->SetParentInfo(pParent, -1, ZeroVec, ZeroVec);
    pObj->m_ParentType = PARENT_TYPE_5;
    return 1;
}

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

INCLUDE_ASM(func_000004D0);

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

INCLUDE_ASM(mapActorCut__11cEventActorP14cEventActorCutiUi);

INCLUDE_ASM(allocateWork__11cEventActor);

INCLUDE_ASM(suspendUnneededObj__11cEventActor);

INCLUDE_ASM(unsuspendAllObj__11cEventActor);

void cEventActor::startCreateObj() {
    m_Flag &= ~FLAG_ERROR;
    GlobalTask.execute(threadCreateObj, this, -1);
}

void cEventActor::threadCreateObj(void *pArg) {
    ((cEventActor *)pArg)->moveCreateObj();
    GlobalTask.m_pTask->exit();
}

INCLUDE_ASM(moveCreateObj__11cEventActor);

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

int cEventActor::getObjIndex(u16 id, u8 no) const {
    for (int i = 0; i < m_WorkNum; i++) {
        const cEventActorWork *pWork = &m_pWork[i];
        if (pWork->m_Id == id && pWork->m_ObjNo == no) {
            return (s8)i;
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

INCLUDE_ASM(getMotMainPassing__C11cEventActorSc);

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
    case cEventActorWork::MOTION_MAIN:
        return getMainMotionLength(actor, cut);
    case cEventActorWork::MOTION_LOOP:
        return getLoopMotionLengthNoRepeat(actor, cut);
    }
    return 0;
}

int cEventActor::debugGetLoopMotionNo(s8 actor, int cut) const {
    return m_pWork[actor].m_pCut[cut].m_LoopNo;
}

INCLUDE_ASM(ExtraInitialize__11cEventActor6eObjIdi);

INCLUDE_ASM(ExtraRelease__11cEventActori);

void cEventActorWork::initPlay() {
}

void cEventActorWork::movePlay(int cut, f32 frame) {
    if (!m_pObj) {
        return;
    }
    movePlaySetMotionParam(cut, frame);
    movePlaySetColorParam(cut, frame);
    if (m_pMotion) {
        setRno(m_pObj, 4, 0, 0, 0);
        movePlayMotion();
        movePlayColor();
        EventEnv.callExtraPlayMoveObj(m_pObj, m_ObjNo);
    } else {
        movePlaySuspend();
    }
    m_pMotionOld = m_pMotion;
}

INCLUDE_ASM(movePlaySetMotionParam__15cEventActorWorkif);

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
                pObj->field_0x2f0 |= cObj::CLOTH_RESET;
            } else {
                isFirst = true;
                pObj->field_0x2f0 |= cObj::CLOTH_RESET;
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
        if (!(i == 29 && (m_Flag & FLAG_BUST))) {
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
    if (pObj->field_0x428 != m_pMotion) {
        setMotionInfo(pObj, (u32)m_pMotion, 0, 0, 1.0f, m_MotionFrame, 0);
    } else {
        pObj->field_0x430 = m_MotionFrame;
    }
    moveMotion(pObj);
    *pObj->m_pPos = pObj->field_0x310;
    pObj->m_Rot = (const f32 *)pObj->field_0x340;
    pObj->m_Scale = pObj->field_0x370;
    pObj->field_0x320 = pObj->field_0x310;
    pObj->m_Color.w = 1.0f;
    pObj->field_0x330.x = 0.0f;
    pObj->field_0x330.y = 0.0f;
    pObj->field_0x330.z = 0.0f;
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
                    pChild->field_0x2f0 |= cObj::CLOTH_FOLLOW;
                } else if (!pMainOld) {
                    pChild->field_0x2f0 |= cObj::CLOTH_RESET;
                }
            }
            showObj(pChild);
            ((pl01 *)pChild)->SetParent(m_pObj, 17);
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
    case 0x102: {
        cObj *pChild = m_pChild;
        if (pChild && disp) {
            if (EventEnv.m_CutFrame == 0.0f) {
                if (first) {
                    pChild->field_0x2f0 |= cObj::CLOTH_FOLLOW;
                } else if (!pMainOld) {
                    pChild->field_0x2f0 |= cObj::CLOTH_RESET;
                }
            }
            showObj(pChild);
            ((pl01 *)pChild)->SetParent(m_pObj, 17);
        }
        break;
    }
    case 0x60D: {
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
                    pChild->field_0x2f0 |= cObj::CLOTH_FOLLOW;
                } else if (pChild->m_ModelFlag & cObj::MODEL_SUSPEND) {
                    pChild->field_0x2f0 |= cObj::CLOTH_RESET;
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
                    pChild->field_0x2f0 |= cObj::CLOTH_FOLLOW;
                } else if (pChild->m_ModelFlag & cObj::MODEL_SUSPEND) {
                    pChild->field_0x2f0 |= cObj::CLOTH_RESET;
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
                    pChild->field_0x2f0 |= cObj::CLOTH_FOLLOW;
                } else if (pChild->m_ModelFlag & cObj::MODEL_SUSPEND) {
                    pChild->field_0x2f0 |= cObj::CLOTH_RESET;
                }
                showObj(pChild);
            } else {
                hideObj(pChild);
            }
        }
        break;
    }
    case 0x36E:
    case 0x374: {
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

    if (EventEnv.m_CutFrame == 0.0f && m_Id == 0x603) {
        cObjBase *pParent = 0;
        int index = EventActor.getObjIndex(0x600, 0);
        if (index != cEventActor::INDEX_NONE && EventActor.isHaveMainMotion(index, EventEnv.m_CutNo)) {
            pParent = EventActor.getObjPtr(0x600, 0);
        }
        index = EventActor.getObjIndex(0x605, 0);
        if (index != cEventActor::INDEX_NONE && EventActor.isHaveMainMotion(index, EventEnv.m_CutNo)) {
            pParent = EventActor.getObjPtr(0x605, 0);
        }
        if (pParent) {
            cParts *pParts[2];
            pParts[0] = pParent->getParts(17);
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
