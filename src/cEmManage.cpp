#include "cEmManage.h"
#include "cCoreSave.h"
#include "cEmdManager.h"
#include "cGame.h"
#include "cHeatSys.h"
#include "cCollisionScroll.h"
#include "cEm00.h"
#include "cEma2.h"
#include "cEmSetParam.h"
#include "memory.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "Sys.h"
#include "dbObj.h"
#include "espSys.h"
#include "fpu.h"
#include "mtx.h"
#include "pl00.h"
#include "motion.h"
#include "rnd.h"
#include "string.h"
#include "turn.h"
#include "worldLight.h"

EM_NODE::EM_NODE() {
    m_pPrev = 0;
    m_pNext = 0;
    m_pEm = 0;
    m_Group = -1;
    m_Used = 0;
}

void EM_NODE::init() {
    m_pEm = 0;
    m_Group = -1;
    m_Used = 0;
    m_pPrev = 0;
    m_pNext = 0;
}

void EM_NODE::set(cEmBase *pEm, int group) {
    if (pEm == 0 || group < -1) {
        return;
    }
    if (m_pEm != 0 || m_Group != -1 || m_Used == 1) {
        return;
    }
    m_pEm = pEm;
    m_Group = group;
    m_Used = 1;
}

cEmManage::cEmManage() {
    m_EmNum = 0;
    m_GroupNum = 0;
}

void cEmManage::init() {
    u32 i;
    for (i = 0; i < NODE_NUM; i++) {
        m_Node[i].init();
    }
    m_List.m_pTop = 0;
    m_List.m_pLast = 0;
    m_EmNum = 0;
    m_GroupNum = 0;
    m_SerialNo = 0;
    m_SpeedRate = 1.0f;
    m_LotCount = irand() % 5;
    m_Count = 0;
    m_Ema2AttackWait = 0;
    m_FarAttackWait = 0;
    m_pPairEm = 0;
    m_pPairEm2 = 0;
    m_pEm08 = 0;
    m_pEm0b = 0;
    m_pEm1c = 0;
    m_pEm78 = 0;
    m_pEm75 = 0;
    m_pEm1f = 0;
    m_pEm64 = 0;
    for (i = 0; i < 2; i++) {
        m_pOmbb[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        m_pEm270[i] = 0;
    }
    m_DarkWorld = 0;
    scrArray.m_IsDark = 0;
    scrArray.m_DarkTimeMax = 0;
    scrArray.m_DarkTime = 0;
    m_IsNoAttack = 0;
}

void cEmManage::roomInit() {
    init();
}

void cEmManage::Main() {
    moveBegin();
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    if (m_EmWait) {
        m_EmWait--;
    }
    if (m_SlotWait) {
        m_SlotWait--;
    }
    if (m_DangerTime) {
        m_DangerTime--;
    }
    if (m_BigHitEffWait) {
        m_BigHitEffWait--;
    }
    if (m_IntervalWait) {
        m_IntervalWait--;
    }
    if (field_0x53a) {
        field_0x53a--;
    }
    if (m_PlBombHit) {
        m_PlBombHit--;
    }
    if (m_PlCatched) {
        m_PlCatched--;
    }
    if (m_PlSorry) {
        m_PlSorry--;
    }
    if (m_WaitTime > 0.0f) {
        m_WaitTime -= m_SpeedRate;
    }
    if (m_Ema2AttackWait) {
        m_Ema2AttackWait--;
    }
    if (m_FarAttackWait) {
        m_FarAttackWait--;
    }
    if (m_SeWait) {
        m_SeWait--;
    }
    if (m_pPairEm && (m_pPairEm->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pPairEm = 0;
    }
    if (m_pPairEm2 && (m_pPairEm2->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pPairEm2 = 0;
    }
    if (m_pEm08 && (m_pEm08->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pEm08 = 0;
    }
    if (m_pEm0b && (m_pEm0b->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pEm0b = 0;
    }
    if (m_pEm1c && (m_pEm1c->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pEm1c = 0;
    }
    if (m_pEm78 && (m_pEm78->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pEm78 = 0;
    }
    if (m_pEm75 && (m_pEm75->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pEm75 = 0;
    }
    if (m_pEm1f && (m_pEm1f->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pEm1f = 0;
    }
    if (m_pEm64 && (m_pEm64->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_pEm64 = 0;
    }
    u32 i;
    for (i = 0; i < 5; i++) {
        if (m_pEm270[i] && (m_pEm270[i]->m_ModelFlag & cObj::MODEL_RELEASED)) {
            m_pEm270[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (m_pOmbb[i] && (m_pOmbb[i]->m_ModelFlag & cObj::MODEL_RELEASED)) {
            m_pOmbb[i] = 0;
        }
    }
    if (m_PairReady == 3) {
        m_PairStart = 1;
    } else {
        m_PairStart = 0;
    }
    if (m_PairReady2 == 3) {
        m_PairStart2 = 1;
    } else {
        m_PairStart2 = 0;
    }
    if (m_PairFlag) {
        m_PairFlagOn = 1;
    } else {
        m_PairFlagOn = 0;
    }
    if (m_pPairEm == 0 || m_pPairEm2 == 0) {
        m_PairStart = 0;
        m_PairStart2 = 0;
        m_PairFlagOn = 0;
    }
    ((pl00 *)Getplayer())->startSkill();
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm) {
            pEm->m_MotionSpeed = m_SpeedRate * Sys.m_SpeedRate;
            SetMotionStep(pEm, pEm->m_MotionSpeed);
        }
    }
    m_SpeedRate = 1.0f;
    moveDarkWorld();
    moveEnd();
}

cEmBase *cEmManage::EntryEm(SET_EM_DATA *pData, int group, cEmBase *pParent) {
    if (pData == 0 || group < -1) {
        return 0;
    }
    int no = getFreeNode();
    if (no == -1) {
        return 0;
    }
    if (!g_EmdManager.isLoaded(pData->m_Id)) {
        g_EmdManager.loadWait(pData->m_Id, RoomHeap, true);
    }
    g_EmdManager.loadSeWait(pData->m_Id, (eObjId)pData->m_Kind, pData->m_KindFlag);
    cEmBase *pEm = (cEmBase *)CreateObj(pData->m_Id, OBJ_ID_NONE);
    if (pEm == 0) {
        return 0;
    }
    EM_NODE *pNode = &m_Node[no];
    pNode->set(pEm, group);
    m_List.add(pNode);
    m_EmNum++;
    if (getGroupEmNum(group) == 1) {
        m_GroupNum++;
    }
    pEm->m_DeadFlagNo = pData->m_No;
    if (pEm->setup(pData, pParent) == 0) {
        ReleaseEm(pEm);
        return 0;
    }
    return pEm;
}

int cEmManage::ReleaseEm(cEmBase *pEm) {
    g_EmSet.keepEm(pEm);
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        if (pNode->m_pEm == pEm) {
            g_EmSet.saveHp(pEm);
            ReleaseObj(pEm);
            m_List.remove(pNode);
            int group = pNode->m_Group;
            pNode->init();
            if (getGroupEmNum(group) == 0) {
                m_GroupNum--;
            }
            m_EmNum--;
            return 1;
        }
    }
    return 0;
}

cEm00 *cEmManage::GetEm(u8 no) {
    if (no == 0xFF) {
        return 0;
    }
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm->m_DeadFlagNo == no) {
            return (cEm00 *)pEm;
        }
    }
    return 0;
}

void cEmManage::ReleaseEmAll() {
    EM_NODE *pNode = m_List.m_pTop;
    while (pNode) {
        cEmBase *pEm = pNode->m_pEm;
        pNode = pNode->m_pNext;
        ReleaseEm(pEm);
    }
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        cObj *pObj = (cObj *)*p;
        if (pObj->m_Id == OBJ_ID_OM64) {
            ReleaseObj(pObj);
        }
    }
}

int cEmManage::getFreeNode() {
    EM_NODE *pNode = m_Node;
    for (u32 i = 0; i < NODE_NUM; i++, pNode++) {
        if (pNode->m_Used == 0) {
            return i;
        }
    }
    return -1;
}

int cEmManage::getGroupEmNum(int group) {
    int num = 0;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        if (pNode->m_Group == group) {
            num++;
        }
    }
    return num;
}

bool cEmManage::ChkActiveEm(cEmBase *pEm) {
    if (pEm == 0) {
        return false;
    }
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        if (pNode->m_pEm == pEm && pNode->m_Used == 1) {
            return true;
        }
    }
    return false;
}

cObj *cEmManage::GetTargetNear(cVec pos, f32 ang, f32 range, f32 angRange, cObj *pSelf, u32 type) {
    cObj *pNear = 0;
    f32 diff;
    cVec from;
    cVec to;
    from = pos;
    from.y += 1.0f;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (pEm == pSelf) {
            continue;
        }
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            continue;
        }
        if (isIdFrom(pEm->m_Id, OBJ_ID_EM + 0x80)) {
            continue;
        }
        if (type != 2 && pEm->isDamage() == 0) {
            f32 height = pos.y - pEm->getLockOnPos()->y;
            height = absF(height);
            if (height > 1.5f) {
                continue;
            }
        }
        f32 size = 0.0f;
        switch (pEm->m_EmKind) {
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
            size = 4.0f;
            break;
        case OBJ_ID_EM6A:
            size = 8.0f;
            break;
        }
        if (capVu0MagnitudeSqXZ(pos, *pEm->getLockOnPos()) > (range + size) * (range + size)) {
            continue;
        }
        diff = Turn_dest(pos, ang, *pEm->getLockOnPos(), PI);
        f32 absDiff = absF(diff);
        if (absDiff > angRange) {
            continue;
        }
        switch (pEm->m_EmKind) {
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
            break;
        default:
            if (type == 0 || type == 2) {
                to = *pEm->getLockOnPos();
                to.y += 1.0f;
                if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_SIGHT, 0, 0, 0, 0, 0, 0, true)) {
                    continue;
                }
            }
            break;
        }
        pNear = pEm;
        angRange = absDiff;
    }
    cObjBase **p = objbaseArray.begin();
    cObjBase **pEnd = objbaseArray.end();
    while (p != pEnd) {
        cObjBase **pp = p++;
        cOmBase *pOm = (cOmBase *)*pp;
        if (pOm->m_ModelFlag & cObj::MODEL_SUSPEND) {
            continue;
        }
        if (pOm->m_ModelFlag & cObj::MODEL_RELEASED) {
            continue;
        }
        if (!isIdInRange(pOm->m_Id, OBJ_ID_OM, 0x500)) {
            continue;
        }
        if (!pOm->canTarget()) {
            continue;
        }
        if (pOm == pSelf) {
            continue;
        }
        if (bitTest(pOm->m_OmStat, 2)) {
            continue;
        }
        cVec tgt(*pOm->getLockOnPos());
        f32 dist = capVu0MagnitudeSqXZ(pos, tgt);
        if (bitTest(pOm->m_OmFlag, 10) == 1) {
            if (dist > (range * 2.0f) * (range * 2.0f)) {
                continue;
            }
            f32 height = pos.y - tgt.y;
            height = absF(height);
            if (height > 1.5f) {
                continue;
            }
            diff = Turn_dest(pos, ang, tgt, PI);
            diff = absF(diff);
            if (diff > angRange * 1.25f) {
                continue;
            }
        } else {
            if (dist > range * range) {
                continue;
            }
            f32 height = pos.y - tgt.y;
            height = absF(height);
            if (height > 1.0f) {
                continue;
            }
            diff = Turn_dest(pos, ang, tgt, PI);
            diff = absF(diff);
            if (diff > angRange) {
                continue;
            }
        }
        if (type == 0 || type == 2) {
            if (!bitTest(pOm->m_OmFlag, 7)) {
                to.x = tgt.x;
                to.y = tgt.y + 1.0f;
                to.z = tgt.z;
                if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_SIGHT, 0, 0, 0, 0, 0, 0, true)) {
                    continue;
                }
            }
        }
        pNear = pOm;
        angRange = diff;
    }
    return pNear;
}

cObj *cEmManage::searchNearTarget(cVec pos, f32 ang, f32 range, f32 angRange, cObj *pSelf, int type, int isAlive) {
    cObj *pNear = 0;
    f32 diff;
    f32 dist;
    f32 farthest = 1.0e16f;
    cVec from;
    cVec to;
    cVec dir;
    from = pos;
    from.y += 1.0f;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (pEm == pSelf) {
            continue;
        }
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            continue;
        }
        if (isIdFrom(pEm->m_Id, OBJ_ID_EM + 0x80)) {
            continue;
        }
        if (pEm->m_LockOff) {
            continue;
        }
        if (pEm->m_Hp <= 0) {
            if (isAlive & 1) {
                continue;
            }
            if (pEm->isDeadHit() == 0) {
                continue;
            }
        }
        f32 height;
        if (type == 2) {
            height = pos.y - pEm->getLockOnPos()->y;
            height = absF(height);
            if (height > 3.5f) {
                continue;
            }
            if (height > 1.0f) {
                dir = *pEm->getLockOnPos() - pos;
                diff = -capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));
                diff = absF(diff);
                if (diff > PI / 12.0f) {
                    continue;
                }
            }
        } else if (pEm->isDamage() == 0) {
            height = pos.y - pEm->getLockOnPos()->y;
            height = absF(height);
            if (height > 1.5f) {
                continue;
            }
        }
        f32 size = 0.0f;
        switch (pEm->m_EmKind) {
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
            size = 4.0f;
            break;
        case OBJ_ID_EM6A:
            size = 8.0f;
            break;
        }
        dist = capVu0MagnitudeSqXZ(pos, *pEm->getLockOnPos());
        if (dist > (range + size) * (range + size)) {
            continue;
        }
        if (type == 3 || type == 4) {
            if (dist > farthest) {
                continue;
            }
        } else {
            diff = Turn_dest(pos, ang, *pEm->getLockOnPos(), PI);
            diff = absF(diff);
            if (diff > angRange) {
                continue;
            }
        }
        if (type == 4 && pEm->getLockOnPos()->x > 0.0f) {
            continue;
        }
        switch (pEm->m_EmKind) {
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
            break;
        default:
            if (type == 0 || type == 2) {
                to = *pEm->getLockOnPos();
                to.y += 1.0f;
                if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_SIGHT, 0, 0, 0, 0, 0, 0, true)) {
                    continue;
                }
            }
            break;
        }
        pNear = pEm;
        angRange = diff;
    }
    cObjBase **p = objbaseArray.begin();
    cObjBase **pEnd = objbaseArray.end();
    while (p != pEnd) {
        cObjBase **pp = p++;
        cOmBase *pOm = (cOmBase *)*pp;
        if (pOm->m_ModelFlag & cObj::MODEL_SUSPEND) {
            continue;
        }
        if (pOm->m_ModelFlag & cObj::MODEL_RELEASED) {
            continue;
        }
        if (!isIdInRange(pOm->m_Id, OBJ_ID_OM, 0x500)) {
            continue;
        }
        if (!pOm->canTarget()) {
            continue;
        }
        if (pOm == pSelf) {
            continue;
        }
        if (bitTest(pOm->m_OmStat, 2)) {
            continue;
        }
        if (!bitTest(pOm->m_OmFlag, 12)) {
            continue;
        }
        cVec tgt(*pOm->getLockOnPos());
        dist = capVu0MagnitudeSqXZ(pos, tgt);
        if (type == 3) {
            if (dist > farthest) {
                continue;
            }
        } else if (bitTest(pOm->m_OmFlag, 10) == 1) {
            if (dist > (range * 2.0f) * (range * 2.0f)) {
                continue;
            }
            dist = pos.y - tgt.y;
            dist = absF(dist);
            if (dist > 1.5f) {
                continue;
            }
            diff = Turn_dest(pos, ang, tgt, PI);
            diff = absF(diff);
            if (diff > angRange * 1.25f) {
                continue;
            }
        } else {
            if (dist > range * range) {
                continue;
            }
            dist = pos.y - tgt.y;
            dist = absF(dist);
            if (dist > 1.0f) {
                continue;
            }
            diff = Turn_dest(pos, ang, tgt, PI);
            diff = absF(diff);
            if (diff > angRange) {
                continue;
            }
        }
        if (type == 0 || type == 2) {
            if (!bitTest(pOm->m_OmFlag, 7)) {
                to.x = tgt.x;
                to.y = tgt.y + 1.0f;
                to.z = tgt.z;
                if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_SIGHT, 0, 0, 0, 0, 0, 0, true)) {
                    continue;
                }
            }
        }
        pNear = pOm;
        angRange = diff;
    }
    return pNear;
}

int cEmManage::getNearRank(cEmBase *pSelf) {
    int num = 0;
    f32 selfDist = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *pSelf->m_pPos);
    f32 selfHeight = absF(Getplayer()->m_pPos->y - pSelf->m_pPos->y);
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (pEm == pSelf) {
            continue;
        }
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            continue;
        }
        if (isIdFrom(pEm->m_Id, OBJ_ID_EM + 0x80)) {
            continue;
        }
        if (pEm->m_LockOff) {
            continue;
        }
        f32 dist = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *pEm->m_pPos);
        f32 height = absF(Getplayer()->m_pPos->y - pEm->m_pPos->y);
        if (dist < selfDist) {
            if (selfHeight < 2.0f && height > 2.0f) {
                continue;
            }
            num++;
        } else {
            if (selfHeight > 2.0f && height < 2.0f) {
                num++;
            }
        }
    }
    return num;
}

int cEmManage::getKindEmNum(int unused, int kind) {
    int num = 0;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm && pEm->m_EmKind == kind) {
            num++;
        }
    }
    return num;
}

bool cEmManage::ckNearEm(const cVec &pos, f32 range) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm && !isIdInRange(pEm->m_Id, OBJ_ID_EM + 0xA0, OBJ_ID_OM) && (pEm->m_Rno0 == cEm00::R0_DAMAGE || pEm->m_Rno1 == 2)) {
            if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) < range * range) {
                return true;
            }
        }
    }
    return false;
}

bool cEmManage::ckNearActiveEm(const cVec &pos, cEmBase *pSelf, f32 range) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (pEm == pSelf) {
            continue;
        }
        int id = pEm->m_Id;
        if (id < OBJ_ID_EM) {
            continue;
        }
        if (isIdFrom(id, OBJ_ID_EM + 0x50)) {
            continue;
        }
        if (!((cEm00 *)pEm)->CkActive()) {
            continue;
        }
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) < range * range) {
            return true;
        }
    }
    return false;
}

cEmBase *cEmManage::SetEmAnger(cVec pos, f32 ang, f32 range, f32 angRange) {
    cEmBase *pNear = 0;
    f32 diff;
    f32 nearest = range * range;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            continue;
        }
        if (isIdFrom(pEm->m_Id, OBJ_ID_EM + 0x80)) {
            continue;
        }
        if (pEm->m_Hp <= 0) {
            continue;
        }
        f32 height = pos.y - pEm->m_pPos->y;
        height = absF(height);
        if (height > 2.0f) {
            continue;
        }
        f32 dist = capVu0MagnitudeSqXZ(pos, *pEm->m_pPos);
        if (dist > range * range) {
            continue;
        }
        diff = Turn_dest(pos, ang, *pEm->m_pPos, PI);
        diff = absF(diff);
        if (diff > angRange) {
            continue;
        }
        if (pEm->setAnger() == 0) {
            continue;
        }
        if (dist <= nearest) {
            nearest = dist;
            pNear = pEm;
        }
    }
    return pNear;
}

void cEmManage::moveDarkWorld() {
    int on = 0;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        int kind = pEm->m_EmKind;
        if ((kind >= OBJ_ID_EM20 && kind <= OBJ_ID_EM23) || kind == OBJ_ID_EM09 || kind == OBJ_ID_EM60 || kind == OBJ_ID_EM63 || kind == OBJ_ID_EM66) {
            on = 1;
            break;
        }
    }
    switch (Sys.m_RoomNo) {
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
        on = 0;
        break;
    }
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_DARK_ON) {
        if (m_DarkWorld == 0) {
            SetEffect(eEffDataType_Core, eEffId_9, 0, 0, 1, EFF_OWNER_SAME);
            scrArray.setDarkWorld(1, 0);
            World_light_work.setCurrentColor(1);
            m_DarkWorld = 1;
        }
    } else if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_DARK_OFF) {
        if (m_DarkWorld) {
            SetEffect(eEffDataType_Core, eEffId_0A, 0, 0, -1, EFF_OWNER_SAME);
            scrArray.setDarkWorld(0, 0);
            World_light_work.setCurrentColor(0);
            m_DarkWorld = 0;
        }
    } else if (bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EVENT)) {
        m_DarkWorld = 0;
    } else if (m_DarkWorld) {
        if (on == 0) {
            m_DarkWorld = 0;
            KillEffect(0, 1, eEspEraseMode_2);
            SetEffect(eEffDataType_Core, eEffId_0A, 0, 0, -1, EFF_OWNER_SAME);
            scrArray.setDarkWorld(0, 60);
            World_light_work.startChange(0, 60);
        }
    } else if (on) {
        m_DarkWorld = 1;
        SetEffect(eEffDataType_Core, eEffId_9, 0, 0, 1, EFF_OWNER_SAME);
        scrArray.setDarkWorld(1, 0);
        World_light_work.Light_curent_set(1);
    }
}

bool cEmManage::DarkWorldCk() {
    return m_DarkWorld != 0;
}

bool cEmManage::CkDangerPos() {
    return m_DangerTime > 0;
}

void cEmManage::SetDangerPos(const cVec &pos, int time) {
    m_DangerPos = pos;
    m_DangerTime = time;
}

void cEmManage::SetEmWait(int time) {
    if (m_EmWait < time) {
        m_EmWait = time;
    }
}

void cEmManage::SetSlotWait(int time) {
    if (m_SlotWait < time) {
        m_SlotWait = time;
    }
}

eObjId cEmManage::getItemObjId(eObjId id) {
    if (id < OBJ_ID_ITEM_GOD_REEL) {
        return id;
    }
    if (id < 0x940) {
        return OBJ_ID_ITEM_3DA;
    }
    if (id < OBJ_ID_ITEM_SKILL) {
        switch (id) {
        case OBJ_ID_ITEM_EM:
            return OBJ_ID_ITEM_EM;
        case OBJ_ID_ITEM_9C2:
            return OBJ_ID_ITEM_3DC;
        }
        return id;
    }
    if (id < 0xB00) {
        return OBJ_ID_ITEM_3DB;
    }
    return OBJ_ID_NONE;
}

/* the numbers of the skills (PL_SKILL) that can be found in each stage */
static int s_StageSkill1[] = {0x07, 0x10, 0x17, 0x22, 0x2F, 0x59};
static int s_StageSkill2[] = {0x43, 0x47, 0x11, 0x56};
static int s_StageSkill3[] = {0x24, 0x2D, 0x38, 0x29, 0x28};
static int s_StageSkill4[] = {0x15, 0x18, 0x5A, 0x3B, 0x37};
static int s_StageSkill5[] = {0x4C, 0x4F, 0x08, 0x6A, 0x03};
static int s_StageSkill6[] = {0x3F, 0x12, 0x27, 0x30, 0x3E};
static int s_StageSkill7[] = {0x6C, 0x5B, 0x40, 0x4B, 0x64};
static int s_StageSkill8[] = {0x67, 0x68, 0x13, 0x49, 0x39};
/* one that the player does not have yet; when there is none, money */
eObjId cEmManage::getSkillItemObjId() {
    int list[20];
    int skill;
    int id = OBJ_ID_ITEM_GOLD_2000;
    u32 num = 0;
    u32 i;
    switch (Sys.m_Stage) {
    case 1:
        for (i = 0; i < sizeof(s_StageSkill1) / sizeof(s_StageSkill1[0]); i++) {
            skill = s_StageSkill1[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    case 2:
        for (i = 0; i < sizeof(s_StageSkill2) / sizeof(s_StageSkill2[0]); i++) {
            skill = s_StageSkill2[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    case 3:
        for (i = 0; i < sizeof(s_StageSkill3) / sizeof(s_StageSkill3[0]); i++) {
            skill = s_StageSkill3[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    case 4:
        for (i = 0; i < sizeof(s_StageSkill4) / sizeof(s_StageSkill4[0]); i++) {
            skill = s_StageSkill4[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    case 5:
        for (i = 0; i < sizeof(s_StageSkill5) / sizeof(s_StageSkill5[0]); i++) {
            skill = s_StageSkill5[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    case 6:
        for (i = 0; i < sizeof(s_StageSkill6) / sizeof(s_StageSkill6[0]); i++) {
            skill = s_StageSkill6[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    case 7:
        for (i = 0; i < sizeof(s_StageSkill7) / sizeof(s_StageSkill7[0]); i++) {
            skill = s_StageSkill7[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    case 8:
        for (i = 0; i < sizeof(s_StageSkill8) / sizeof(s_StageSkill8[0]); i++) {
            skill = s_StageSkill8[i];
            if (CoreSave.getSkill((PL_SKILL)skill) < 0) {
                list[num] = skill;
                num++;
            }
        }
        break;
    }
    if (num) {
        skill = list[irand() % num];
        id = skill + OBJ_ID_ITEM_SKILL;
    }
    return (eObjId)id;
}

cGameObj *cEmManage::CreateItem(const cVec &pos, eObjId itemId, u32 dropType) {
    eObjId dropId = itemId;
    eObjId newId;
    cGameObj *pObj = 0;
    itemId = getItemObjId(dropId);
    f32 r;
    if (itemId == OBJ_ID_ITEM_EM) {
        EntryItemEm(pos);
        return 0;
    }
    if (itemId == OBJ_ID_ITEM_LIFE_3D0 && CoreSave.getGameLevel() >= GAME_LEVEL_3) {
        if (irand() & 1) {
            itemId = OBJ_ID_ITEM_3D1;
        }
    }
    if (itemId == OBJ_ID_NONE) {
        int rate = m_NoItemNum * 10;
        switch (CoreSave.getGameLevel()) {
        default:
        case GAME_LEVEL_1:
            rate = (int)(rate * 1.0f);
            break;
        case GAME_LEVEL_2:
            rate = (int)(rate * 0.9f);
            break;
        case GAME_LEVEL_3:
            rate = (int)(rate * 0.8f);
            break;
        case GAME_LEVEL_4:
            rate = (int)(rate * 0.8f);
            break;
        case GAME_LEVEL_MAX:
            rate = (int)(rate * 0.65f);
            break;
        }
        u32 max = 50;
        if (!CoreSave.isHard() && (Game.getContinueNum() >= 4 || CoreSave.getGameDifficulty() == DIFFICULTY_EASY)) {
            max = 40;
        }
        if (dropType != 2 && irand() % max > rate) {
            m_NoItemNum++;
            if (irand() & 3) {
                return 0;
            }
            newId = OBJ_ID_ITEM_GOLD_3D6;
            pObj = (cGameObj *)CreateObj(dropType ? OBJ_ID_ITEM_GOLD_200 : newId, OBJ_ID_NONE);
            m_NoItemNum = 0;
        } else {
            m_NoItemNum = 0;
        }
    } else if (itemId != OBJ_ID_ITEM_NONE) {
        pObj = (cGameObj *)CreateObj(itemId, OBJ_ID_NONE);
        switch (itemId) {
        case OBJ_ID_ITEM_3DA:
        case OBJ_ID_ITEM_3DB:
        case OBJ_ID_ITEM_3DC:
            pObj->m_DropItem = dropId;
            break;
        }
    }
    if (pObj == 0) {
        newId = OBJ_ID_ITEM_3C1;
        r = fRand0_1();
        if (r >= 0.5f) {
            newId = OBJ_ID_ITEM_3E0;
        }
        if (r >= 0.85f) {
            newId = OBJ_ID_ITEM_3E2;
        }
        if (r >= 0.9f) {
            newId = OBJ_ID_ITEM_3DF;
        }
        if (newId == OBJ_ID_ITEM_3C1) {
            r = fRand0_1();
            if (r >= 0.55f) {
                newId = OBJ_ID_ITEM_LIFE_3C8;
            }
            if (r >= 0.85f) {
                newId = OBJ_ID_ITEM_3D1;
            }
            if (r >= 0.95f) {
                newId = OBJ_ID_ITEM_LIFE_3D0;
            }
            if (newId == OBJ_ID_ITEM_LIFE_3D0 && CoreSave.getGameLevel() >= GAME_LEVEL_3) {
                if (irand() & 1) {
                    newId = OBJ_ID_ITEM_3D1;
                }
            }
        }
        if (newId == OBJ_ID_ITEM_3E0) {
            r = fRand0_1();
            if (r >= 0.75f) {
                newId = OBJ_ID_ITEM_3E1;
            }
            if (r >= 0.95f) {
                newId = OBJ_ID_ITEM_3DE;
            }
        }
        if (newId == OBJ_ID_ITEM_3DF) {
            if (searchNearTarget(pos, 0.0f, 25.0f, PI, 0, 1, 0) == 0) {
                newId = (irand() & 1) ? OBJ_ID_ITEM_3E0 : OBJ_ID_ITEM_LIFE_3C8;
            }
        }
        if (Game.getContinueNum() >= 4 && !CoreSave.isHard()) {
            if (fRand0_1() >= 0.8f) {
                newId = OBJ_ID_ITEM_3C1;
                r = fRand0_1();
                if (r >= 0.55f) {
                    newId = OBJ_ID_ITEM_LIFE_3C8;
                }
                if (r >= 0.85f) {
                    newId = OBJ_ID_ITEM_3D1;
                }
                if (r >= 0.95f) {
                    newId = OBJ_ID_ITEM_LIFE_3D0;
                }
            }
        } else if (dropType) {
            r = fRand0_1();
            if (itemId == OBJ_ID_ITEM_NONE) {
                if (r >= 0.75f) {
                    newId = OBJ_ID_ITEM_GOLD_500;
                }
            } else {
                if (r >= 0.75f) {
                    newId = OBJ_ID_ITEM_GOLD_200;
                }
            }
        } else {
            r = fRand0_1();
            if (r >= 0.8f) {
                newId = OBJ_ID_ITEM_GOLD_1000_3D7;
            }
            if (r >= 0.95f) {
                newId = OBJ_ID_ITEM_GOLD_2000;
            }
        }
        if (m_LastItem == newId) {
            newId = (irand() & 1) ? OBJ_ID_ITEM_3C1 : OBJ_ID_ITEM_LIFE_3C8;
        }
        pObj = (cGameObj *)CreateObj(newId, OBJ_ID_NONE);
        m_LastItem = newId;
        if (pObj == 0) {
            return 0;
        }
    }
    pObj->Initialize();
    cVec itemPos = pos;
    itemPos.y += 0.5f;
    pObj->setPos(itemPos);
    if (pObj->m_Id == OBJ_ID_OMBC) {
        pObj->m_Rot = Getplayer()->m_Rot;
        pObj->m_Rot.y += PI;
        pObj->m_Rot.y = Adjust_theta(pObj->m_Rot.y);
    } else {
        pObj->m_Rot = Getplayer()->m_Rot;
    }
    pObj->calcParts();
    Snd.SeCall(SE_BLK_CORE, SE_NO_ITEM, *pObj, 0, 0, 0, 0);
    return pObj;
}

int cEmManage::getItemEmId(SET_EM_DATA *pData) {
    for (u32 i = 0; i < getLoadedNum(&g_EmdManager); i++) {
        int id = getLoadedId(&g_EmdManager, i);
        switch (id) {
        case OBJ_ID_EM02:
        case OBJ_ID_EM08:
        case OBJ_ID_EM78:
            if (pData) {
                pData->m_Id = (eObjId)id;
                pData->m_Kind = OBJ_ID_EM0F;
            }
            return 0x20F;
        case OBJ_ID_EM07:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM70:
            if (pData) {
                pData->m_Id = (eObjId)id;
                pData->m_Kind = OBJ_ID_EM10;
            }
            return 0x210;
        case OBJ_ID_EM1D:
        case OBJ_ID_EM76:
            if (pData) {
                pData->m_Id = (eObjId)id;
                pData->m_Kind = OBJ_ID_EM26;
            }
            return 0x226;
        }
    }
    return 0xFFFF;
}

cEmBase *cEmManage::EntryItemEm(const cVec &pos) {
    SET_EM_DATA data;
    if (getItemEmId(&data) == 0xFFFF) {
        return 0;
    }
    cVec dir;
    dir = *Getplayer()->m_pPos - pos;
    f32 ang = capVu0Atan2(dir.x, dir.z);
    data.m_Pos = pos;
    data.m_AngY = ang;
    data.m_Flag = cEm00::SET_FLAG_NO_DEVIL | cEm00::SET_FLAG_NO_KEEP_POS;
    data.m_AppPattern = cEm00::APP_STAND_UP;
    data.m_KindFlag = 0;
    return g_EmManage.EntryEm(&data, 0, 0);
}

void cEmManage::SetEma2Damage(const cVec &pos) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (strcmp("cEma2", pEm->m_pClassName) != 0) {
            continue;
        }
        if (pEm->m_Hp <= 0) {
            continue;
        }
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) > 2.0f * 2.0f) {
            continue;
        }
        ((cEma2 *)pEm)->setDamage();
    }
}

cEmBase *cEmManage::SearchEma2(const cVec &pos, f32 range) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (strcmp("cEma2", pEm->m_pClassName) != 0) {
            continue;
        }
        if (pEm->m_Hp <= 0) {
            continue;
        }
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) > range * range) {
            continue;
        }
        return pEm;
    }
    return 0;
}

void cEmManage::SetBigHitEff() {
    if (Sys.m_Flag58c[1] & cSys::FLAG590_NO_BIG_HIT) {
        return;
    }
    if (CkBigHitEffWait()) {
        return;
    }
    SetEffect(eEffDataType_Core, eEffId_0F, 0, 0, -1, EFF_OWNER_SAME);
    SetBigHitEffWait(2);
}

void cEmManage::SetBigHitEffWait(int time) {
    if (m_BigHitEffWait < time) {
        m_BigHitEffWait = time;
    }
}

bool cEmManage::CkBigHitEffWait() {
    return m_BigHitEffWait != 0;
}

bool cEmManage::startInterval() {
    if (m_IntervalWait) {
        return false;
    }
    m_IntervalWait = 15;
    return true;
}

void cEmManage::SetSpeedRate(f32 rate) {
    m_SpeedRate = rate;
    EspSys.m_SpeedRate = rate;
    scrArray.m_SpeedRate = rate;
}

f32 cEmManage::GetSpeedRate() {
    return m_SpeedRate * Sys.m_SpeedRate;
}

void cEmManage::moveEnd() {
}

void cEmManage::setOutOfViewMark(const cVec &pos) {
    f32 dist = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, pos);
    if (dist < 1.8f * 1.8f || dist > 5.0f * 5.0f) {
        return;
    }
    f32 ang = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, pos, PI);
    f32 absAng = absF(ang);
    if (absAng < PI / 4) {
        return;
    }
    if (absAng > PI * 3 / 4) {
        m_BackTime = 2;
    } else if (ang > 0.0f) {
        m_SideTime = 2;
    } else {
        m_SideTime2 = 2;
    }
}

int cEmManage::getSerialNo() {
    int no = m_SerialNo;
    m_SerialNo = no + 1;
    return no;
}

void cEmManage::setTimer53a() {
    field_0x53a = 2;
}

void cEmManage::SetPlBombHit() {
    m_PlBombHit = 60;
}

bool cEmManage::CkPlBombHit() {
    return m_PlBombHit != 0;
}

void cEmManage::SetPlCatched() {
    m_PlCatched = 2;
}

bool cEmManage::CkPlCatched() {
    return m_PlCatched != 0;
}

void cEmManage::SetPlSorry() {
    m_PlSorry = 2;
}

bool cEmManage::CkPlSorry() {
    return m_PlSorry != 0;
}

EM_NODE *cEmManage::getEmTop() {
    return m_List.m_pTop;
}

int cEmManage::startPair() {
    if (m_pPairEm == 0) {
        return 0;
    }
    if (m_pPairEm2 == 0) {
        return 0;
    }
    if (m_pPairEm->m_Hp <= 0) {
        return 0;
    }
    if (m_pPairEm2->m_Hp <= 0) {
        return 0;
    }
    if (m_pPairEm->m_Rno0 != cEm00::R0_ACT) {
        return 0;
    }
    if (m_pPairEm2->m_Rno0 != cEm00::R0_ACT) {
        return 0;
    }
    if (m_pPairEm->m_SeqFlag & (cEm00::SEQ_AIR | cEm00::SEQ_DOWN | cEm00::SEQ_WEAK | cEm00::SEQ_MARK)) {
        return 0;
    }
    if (m_pPairEm2->m_SeqFlag & (cEm00::SEQ_AIR | cEm00::SEQ_DOWN | cEm00::SEQ_WEAK | cEm00::SEQ_MARK)) {
        return 0;
    }
    if (g_EmManage.CkPlCatched()) {
        return 0;
    }
    if (g_HeatSys.m_HeatMode) {
        return 0;
    }
    cVec pos;
    cVec pos2;
    cVec from;
    cVec to;
    from = *Getplayer()->m_pPos;
    from.y += 0.5f;
    to.x = -2.0f;
    to.y = 0.5f;
    to.z = 15.0f;
    to *= Getplayer()->m_Mtx;
    if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
        return 0;
    }
    pos = to - from;
    pos = pos.normalize();
    pos *= 12.0f;
    pos += from;
    pos.y = Getplayer()->m_pPos->y;
    cMatrix mtx;
    cVec dir;
    dir = pos - *Getplayer()->m_pPos;
    dir.y = 0.0f;
    f32 ang = Adjust_theta(capVu0Atan2(dir.x, dir.z) - PI / 2);
    MtxInitRotY(mtx, ang);
    from = pos;
    from.y += 0.5f;
    to.x = 0.0f;
    to.y = 0.5f;
    to.z = m_pPairEm->m_Scale.z * 1.8f + 2.0f;
    to *= mtx;
    to += pos;
    if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
        return 0;
    }
    pos2 = to - from; /* set again in the next line */
    pos2 = pos.normalize();
    pos2 *= 1.8f;
    pos2 += pos;
    pos2.y = Getplayer()->m_pPos->y;
    if (irand() & 1) {
        m_pPairEm->m_StateVec = pos;
        setRno(m_pPairEm, cEm00::R0_ACT, cEm00::R1_PAIR_SWING, 0, 0);
        m_pPairEm2->m_StateVec = pos2;
        setRno(m_pPairEm2, cEm00::R0_ACT, cEm00::R1_PAIR_SWUNG, 0, 0);
    } else {
        m_pPairEm2->m_StateVec = pos;
        setRno(m_pPairEm2, cEm00::R0_ACT, cEm00::R1_PAIR_SWING, 0, 0);
        m_pPairEm->m_StateVec = pos2;
        setRno(m_pPairEm, cEm00::R0_ACT, cEm00::R1_PAIR_SWUNG, 0, 0);
    }
    m_PairReady = 0;
    m_PairReady2 = 0;
    m_PairFlag = 0;
    m_PairStart = 0;
    m_PairStart2 = 0;
    m_PairFlagOn = 0;
    return 1;
}

void cEmManage::setPairReady(u8 flag) {
    m_PairReady |= flag;
}

void cEmManage::clearPairReady() {
    m_PairReady = 0;
    m_PairStart = 0;
}

void cEmManage::setPairReady2(u8 flag) {
    m_PairReady2 |= flag;
}

void cEmManage::setPairFlag() {
    m_PairFlag |= 1;
}

void cEmManage::entryEm270(cEm00 *pEm) {
    if (pEm == 0) {
        return;
    }
    switch (pEm->m_EmKind) {
    case OBJ_ID_EM70:
        m_pEm270[1] = pEm;
        break;
    case OBJ_ID_EM71:
        m_pEm270[2] = pEm;
        break;
    case OBJ_ID_EM72:
        m_pEm270[3] = pEm;
        break;
    case OBJ_ID_EM73:
        m_pEm270[4] = pEm;
        break;
    case OBJ_ID_EM74:
        m_pEm270[0] = pEm;
        break;
    }
}

int cEmManage::startPair270(cEm00 *pEm) {
    if (g_EmManage.CkPlCatched()) {
        return 0;
    }
    if (pEm->isPairStartReady() == 0) {
        return 0;
    }
    if (g_HeatSys.m_HeatMode) {
        return 0;
    }
    if (pEm->isPairAttack()) {
        return 0;
    }
    for (u32 i = 0; i < 5; i++) {
        cEm00 *pEm2 = m_pEm270[i];
        if (pEm2 == 0) {
            continue;
        }
        if (pEm2->m_Hp <= 0) {
            continue;
        }
        if (pEm2 == pEm) {
            continue;
        }
        if (pEm2->isPairPartnerReady() == 0) {
            continue;
        }
        if (pEm2->m_DeadFlagNo <= pEm->m_DeadFlagNo) {
            continue;
        }
        if (pEm2->m_MutekiTime > 0.0f) {
            continue;
        }
        if (pEm2->m_Rno0 != cEm00::R0_ACT) {
            continue;
        }
        if (pEm2->m_SeqFlag & (cEm00::SEQ_AIR | cEm00::SEQ_DOWN | cEm00::SEQ_WEAK | cEm00::SEQ_MARK)) {
            continue;
        }
        cVec pos;
        cVec pos2;
        cVec from;
        cVec to;
        from = *Getplayer()->m_pPos;
        from.y += 1.0f;
        to.x = -2.0f;
        to.y = 1.0f;
        to.z = 15.0f;
        to *= Getplayer()->m_Mtx;
        if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
            return 0;
        }
        pos.x = -2.0f;
        pos.y = 1.0f;
        pos.z = 12.0f;
        switch (pEm->m_EmKind) {
        case OBJ_ID_EM70:
            break;
        case OBJ_ID_EM71:
            pos.x += 1.0f;
            break;
        case OBJ_ID_EM72:
            pos.x += 2.0f;
            break;
        case OBJ_ID_EM73:
            pos.x += -1.0f;
            break;
        case OBJ_ID_EM74:
            pos.x += -2.0f;
            break;
        }
        pos *= Getplayer()->m_Mtx;
        cMatrix mtx;
        cVec dir;
        dir = pos - *Getplayer()->m_pPos;
        dir.y = 0.0f;
        f32 ang = Adjust_theta(capVu0Atan2(dir.x, dir.z) - PI / 2);
        MtxInitRotY(mtx, ang);
        from = pos;
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 4.0f;
        to *= mtx;
        to += pos;
        if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
            return 0;
        }
        pos2.x = 0.0f;
        pos2.y = 0.0f;
        pos2.z = 3.0f;
        pos2 *= mtx;
        pos2 += pos;
        pEm->m_StateVec = pos;
        setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR270_LEAD, 0, 0);
        pEm->m_pPairEm = pEm2;
        pEm->m_PairPartnerWait = 300.0f;
        pEm->m_MutekiTime = 30.0f;
        pEm2->m_StateVec = pos2;
        setRno(pEm2, cEm00::R0_ACT, cEm00::R1_PAIR270_FOLLOW, 0, 0);
        pEm2->m_pPairEm = pEm;
        pEm2->m_PairPartnerWait = 300.0f;
        pEm2->m_MutekiTime = 30.0f;
        return 1;
    }
    return 0;
}

int cEmManage::startGroup270(int type) {
    if (g_EmManage.CkPlCatched()) {
        return 0;
    }
    if (g_HeatSys.m_HeatMode) {
        return 0;
    }
    u32 num = 0;
    u32 i;
    cEm00 *pEm;
    for (i = 0; i < 5; i++) {
        pEm = m_pEm270[i];
        if (pEm == 0) {
            continue;
        }
        if (pEm->m_Hp <= 0) {
            continue;
        }
        if (pEm->isPairAttack()) {
            return 0;
        }
        if (pEm->m_Rno0 != cEm00::R0_ACT) {
            return 0;
        }
        if (pEm->m_SeqFlag & (cEm00::SEQ_AIR | cEm00::SEQ_DOWN | cEm00::SEQ_WEAK | cEm00::SEQ_MARK)) {
            return 0;
        }
        if (pEm->m_MutekiTime > 0.0f) {
            return 0;
        }
        if (pEm->isPairAttack()) {
            return 0;
        }
        if (pEm->isPairStartReady() == 0) {
            return 0;
        }
        num++;
    }
    if (num < 2) {
        return 0;
    }
    cVec pos;
    cVec posLeft;
    cVec posRight;
    cVec posLeft2;
    cVec posRight2;
    cVec from;
    cVec to;
    cMatrix mtx;
    cVec dir;
    f32 ang;
    from = *Getplayer()->m_pPos;
    from.y += 1.0f;
    to.x = -2.0f;
    to.y = 1.0f;
    to.z = 15.0f;
    to *= Getplayer()->m_Mtx;
    if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
        return 0;
    }
    pos.x = fRand1_1() * 5.0f + -2.0f;
    pos.y = 1.0f;
    pos.z = 12.0f;
    pos *= Getplayer()->m_Mtx;
    dir = pos - *Getplayer()->m_pPos;
    dir.y = 0.0f;
    ang = Adjust_theta(capVu0Atan2(dir.x, dir.z) - PI / 2);
    MtxInitRotY(mtx, ang);
    from = pos;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 4.0f;
    to *= mtx;
    to += pos;
    if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
        return 0;
    }
    posLeft.x = 0.0f;
    posLeft.y = 0.0f;
    posLeft.z = 3.0f;
    posLeft *= mtx;
    posLeft += pos;
    dir = pos - *Getplayer()->m_pPos;
    dir.y = 0.0f;
    ang = Adjust_theta(capVu0Atan2(dir.x, dir.z) + PI / 2);
    MtxInitRotY(mtx, ang);
    from = pos;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 4.0f;
    to *= mtx;
    to += pos;
    if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
        return 0;
    }
    posRight.x = 0.0f;
    posRight.y = 0.0f;
    posRight.z = 3.0f;
    posRight *= mtx;
    posRight += pos;
    posLeft2 = pos + posLeft;
    posLeft2 *= 0.5f;
    posRight2 = pos + posRight;
    posRight2 *= 0.5f;
    switch (type) {
    case 0:
    default:
        for (i = 0; i < 5; i++) {
            pEm = m_pEm270[i];
            if (pEm == 0) {
                continue;
            }
            if (pEm->m_Hp <= 0) {
                continue;
            }
            switch (pEm->m_EmKind) {
            case OBJ_ID_EM70:
            default:
                pEm->m_StateVec = posLeft;
                break;
            case OBJ_ID_EM71:
                pEm->m_StateVec = posRight;
                break;
            case OBJ_ID_EM72:
                pEm->m_StateVec = posLeft2;
                break;
            case OBJ_ID_EM73:
                pEm->m_StateVec = posRight2;
                break;
            case OBJ_ID_EM74:
                pEm->m_StateVec = pos;
                break;
            }
            setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR270_JUMP, 0, 0);
            pEm->m_PairPartnerWait = 300.0f;
            pEm->m_MutekiTime = 3.0f;
        }
        break;
    case 1: {
        u32 no = 0;
        cEm00 *pFirst = 0;
        for (i = 0; i < 5; i++) {
            pEm = m_pEm270[i];
            if (pEm == 0) {
                continue;
            }
            if (pEm->m_Hp <= 0) {
                continue;
            }
            pEm->m_MutekiTime = 3.0f;
            switch (no) {
            case 0:
            default:
                pEm->m_StateVec = pos;
                pFirst = pEm;
                setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR_RUSH, 0, 0);
                pEm->m_pPairEm = 0;
                break;
            case 1:
                pEm->m_StateVec = posLeft;
                setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR_RUSH, 0, 1);
                pEm->m_pPairEm = pFirst;
                break;
            case 2:
                pEm->m_StateVec = posRight;
                setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR_RUSH, 0, 2);
                pEm->m_pPairEm = pFirst;
                break;
            case 3:
                pEm->m_StateVec = posLeft2;
                setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR_RUSH, 0, 3);
                pEm->m_pPairEm = pFirst;
                break;
            case 4:
                pEm->m_StateVec = posRight2;
                setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR_RUSH, 0, 4);
                pEm->m_pPairEm = pFirst;
                break;
            }
            pEm->m_StateTimer = 0;
            if (no + 1 == num) {
                pEm->m_StateTimer = 1;
            }
            pEm->m_PairPartnerWait = 300.0f;
            no++;
        }
        break;
    }
    }
    return 1;
}

int cEmManage::startRow270() {
    if (g_EmManage.CkPlCatched()) {
        return 0;
    }
    if (g_HeatSys.m_HeatMode) {
        return 0;
    }
    u32 num = 0;
    u32 i;
    cEm00 *pEm;
    for (i = 0; i < 5; i++) {
        pEm = m_pEm270[i];
        if (pEm == 0) {
            continue;
        }
        if (pEm->m_Hp <= 0) {
            continue;
        }
        if (pEm->isPairAttack()) {
            return 0;
        }
        if (pEm->m_Rno0 != cEm00::R0_ACT) {
            return 0;
        }
        if (pEm->m_SeqFlag & (cEm00::SEQ_AIR | cEm00::SEQ_DOWN | cEm00::SEQ_WEAK | cEm00::SEQ_MARK)) {
            return 0;
        }
        if (pEm->m_MutekiTime > 0.0f) {
            return 0;
        }
        if (pEm->isPairAttack()) {
            return 0;
        }
        if (pEm->isPairStartReady() == 0) {
            return 0;
        }
        num++;
    }
    if (num < 2) {
        return 0;
    }
    cVec pos;
    cVec pos2;
    cVec pos3;
    cVec pos4;
    cVec pos5;
    cVec from;
    cVec to;
    from = *Getplayer()->m_pPos;
    from.y += 1.0f;
    to.x = -2.0f;
    to.y = 1.0f;
    to.z = 23.0f;
    to *= Getplayer()->m_Mtx;
    if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
        return 0;
    }
    pos.x = -2.0f;
    pos.y = 1.0f;
    pos.z = 12.0f;
    pos *= Getplayer()->m_Mtx;
    pos2.x = -2.0f;
    pos2.y = 1.0f;
    pos2.z = 14.0f;
    pos2 *= Getplayer()->m_Mtx;
    pos3.x = -2.0f;
    pos3.y = 1.0f;
    pos3.z = 16.0f;
    pos3 *= Getplayer()->m_Mtx;
    pos4.x = -2.0f;
    pos4.y = 1.0f;
    pos4.z = 18.0f;
    pos4 *= Getplayer()->m_Mtx;
    pos5.x = -2.0f;
    pos5.y = 1.0f;
    pos5.z = 20.0f;
    pos5 *= Getplayer()->m_Mtx;
    for (i = 0; i < 5; i++) {
        pEm = m_pEm270[i];
        if (pEm == 0) {
            continue;
        }
        if (pEm->m_Hp <= 0) {
            continue;
        }
        switch (pEm->m_EmKind) {
        case OBJ_ID_EM70:
        default:
            pEm->m_StateVec = pos2;
            break;
        case OBJ_ID_EM71:
            pEm->m_StateVec = pos3;
            break;
        case OBJ_ID_EM72:
            pEm->m_StateVec = pos4;
            break;
        case OBJ_ID_EM73:
            pEm->m_StateVec = pos5;
            break;
        case OBJ_ID_EM74:
            pEm->m_StateVec = pos;
            break;
        }
        setRno(pEm, cEm00::R0_ACT, cEm00::R1_PAIR270_JUMP_WAIT, 0, 0);
        pEm->m_PairPartnerWait = 300.0f;
        pEm->m_MutekiTime = 3.0f;
    }
    return 1;
}

void cEmManage::EntryOmbb(cOmBase *pOmbb) {
    for (u32 i = 0; i < 2; i++) {
        if (m_pOmbb[i] == 0) {
            m_pOmbb[i] = pOmbb;
            return;
        }
    }
}

cOmBase *cEmManage::GetOmbb(u32 no) {
    if (no >= 2) {
        return 0;
    }
    return m_pOmbb[no];
}

void cEmManage::setSuspend(bool suspend) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            pEm->setSuspend(suspend);
        }
    }
}

void cEmManage::SetWaitTime(f32 time) {
    m_WaitTime = time;
}

bool cEmManage::CkWaitTime() {
    return m_WaitTime > 0.0f;
}

bool cEmManage::useCount() {
    if (m_Count) {
        decCount();
        return true;
    }
    return false;
}

void cEmManage::decCount() {
    if (m_Count) {
        m_Count--;
    }
}

bool cEmManage::drawLot(u32 num) {
    u8 n = irand() % num;
    if ((irand() & 3) == 0) {
        m_LotCount = 0;
    }
    if (m_LotCount >= n) {
        m_LotCount = 0;
        return true;
    }
    m_LotCount++;
    return false;
}

bool cEmManage::CkEma2AttackWait() {
    return m_Ema2AttackWait != 0;
}

bool cEmManage::CkFarAttackWait() {
    return m_FarAttackWait != 0;
}

void cEmManage::callSe() {
    if (m_SeWait == 0) {
        m_SeWait = 150;
        Snd.SeCall(SE_BLK_ROOM, 164, -1, -1, 0, 0);
    }
}

void cEmManage::moveBegin() {
}

cEmManage g_EmManage;
