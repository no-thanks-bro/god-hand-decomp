#include <new>
#include "cCollisionSolidManage.h"
#include "bit.h"
#include "cGameObj.h"
#include "fpu.h"
#include "libvu0.h"

u32 cCollisionSolidManageUnit::s_SolidNum;

cCollisionSolidManageUnit::cCollisionSolidManageUnit(cGameObj *pObj, ePRIORITY priority, f32 rate) {
    m_pObj = pObj;
    m_pSolid = 0;
    m_Priority = priority;
    m_Rate = rate;
    m_pNext = 0;
}

cCollisionSolidManageUnit::~cCollisionSolidManageUnit() {
    releaseAll();
}

void cCollisionSolidManageUnit::releaseAll() {
    while (getTop()) {
        cCollisionSolid *pNext = getTop()->m_pNext;
        delete getTop();
        getTop() = pNext;
        s_SolidNum--;
    }
}

void cCollisionSolidManageUnit::addSphere(const cMatrix &mtx, const cVec &pos, f32 radius) {
    if (!m_pObj) {
        return;
    }
    cCollisionSolid *pSolid;
    if (m_pSolid) {
        cCollisionSolid *p = m_pSolid;
        while (p->m_pNext) {
            p = p->m_pNext;
        }
        pSolid = p->m_pNext = new cCollisionSolidSphere(mtx, pos, radius);
    } else {
        pSolid = m_pSolid = new cCollisionSolidSphere(mtx, pos, radius);
    }
    if (pSolid) {
        s_SolidNum++;
    }
}

void cCollisionSolidManageUnit::setActive(bool active) {
    for (cCollisionSolid *p = m_pSolid; p; p = p->m_pNext) {
        if (active == true) {
            bitOn(p->m_Flag, cCollisionSolid::FLAG_ACTIVE);
        } else {
            bitOff(p->m_Flag, cCollisionSolid::FLAG_ACTIVE);
        }
    }
}

void cCollisionSolidManageUnit::setPriority(ePRIORITY priority) {
    m_Priority = priority;
}

cCollisionSolidManage::cCollisionSolidManage() {
    m_pTop = 0;
    clearHit();
}

void cCollisionSolidManage::init() {
    m_pTop = 0;
    m_Num = 0;
    cCollisionSolidManageUnit::s_SolidNum = 0;
    clearHit();
}

cCollisionSolidManageUnit *cCollisionSolidManage::findUnit(cGameObj *pObj) {
    if (!pObj) {
        return 0;
    }
    cCollisionSolidManageUnit *p = m_pTop;
    while (p) {
        if (p->m_pObj == pObj) {
            break;
        }
        p = p->m_pNext;
    }
    return p;
}

void cCollisionSolidManage::CreateUnit(cGameObj *pObj, cCollisionSolidManageUnit::ePRIORITY priority, f32 rate) {
    if (!pObj || findUnit(pObj)) {
        return;
    }
    if (m_pTop) {
        cCollisionSolidManageUnit *p = m_pTop;
        while (p->m_pNext) {
            p = p->m_pNext;
        }
        p->m_pNext = new cCollisionSolidManageUnit(pObj, priority, rate);
        if (p->m_pNext) {
            m_Num++;
        }
    } else {
        m_pTop = new cCollisionSolidManageUnit(pObj, priority, rate);
        if (m_pTop) {
            m_Num++;
        }
    }
}

void cCollisionSolidManage::ReleaseUnit(cGameObj *pObj) {
    cCollisionSolidManageUnit *pPrev = 0;
    if (!pObj) {
        return;
    }
    cCollisionSolidManageUnit *p = m_pTop;
    while (p) {
        if (p->m_pObj == pObj) {
            break;
        }
        pPrev = p;
        p = p->m_pNext;
    }
    if (p) {
        if (p != m_pTop) {
            pPrev->m_pNext = p->m_pNext;
        } else {
            m_pTop = p->m_pNext;
        }
        p->releaseAll();
        delete p;
        m_Num--;
    }
}

void cCollisionSolidManage::CreateSphere(cGameObj *pObj, const cMatrix &mtx, const cVec &pos, f32 radius) {
    cCollisionSolidManageUnit *pUnit = findUnit(pObj);
    if (pUnit) {
        pUnit->addSphere(mtx, pos, radius);
    }
}

int cCollisionSolidManage::ChkHit(cGameObj *pObj) {
    if (bitTest(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_NO_SCR_COLL)) {
        return 0;
    }
    if (bitTest(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_SUSPEND)) {
        return 0;
    }
    int isHit = 0;
    clearHit();
    cCollisionSolidManageUnit *pUnit = findUnit(pObj);
    if (!pUnit) {
        return 0;
    }
    cVec min(10000.0f, 10000.0f, 10000.0f);
    cVec max(-10000.0f, -10000.0f, -10000.0f);
    for (cCollisionSolid *p = pUnit->m_pSolid; p; p = p->m_pNext) {
        p->update();
        if (min.x > p->m_Min.x) {
            min.x = p->m_Min.x;
        }
        if (min.y > p->m_Min.y) {
            min.y = p->m_Min.y;
        }
        if (min.z > p->m_Min.z) {
            min.z = p->m_Min.z;
        }
        if (max.x < p->m_Max.x) {
            max.x = p->m_Max.x;
        }
        if (max.y < p->m_Max.y) {
            max.y = p->m_Max.y;
        }
        if (max.z < p->m_Max.z) {
            max.z = p->m_Max.z;
        }
    }
    pUnit->m_Min = min;
    pUnit->m_Max = max;
    for (cCollisionSolid *pSolid = pUnit->m_pSolid; pSolid; pSolid = pSolid->m_pNext) {
        if (!bitTest(pSolid->m_Flag, cCollisionSolid::FLAG_ACTIVE)) {
            continue;
        }
        for (cCollisionSolidManageUnit *pOther = m_pTop; pOther; pOther = pOther->m_pNext) {
            if (pUnit == pOther || bitTest(pOther->m_pObj->m_GameObjFlag, cGameObj::GAMEOBJ_SUSPEND)) {
                continue;
            }
            if (!isOverlap(pUnit->m_Min, pUnit->m_Max, pOther->m_Min, pOther->m_Max)) {
                continue;
            }
            for (cCollisionSolid *p = pOther->m_pSolid; p; p = p->m_pNext) {
                if (!bitTest(p->m_Flag, cCollisionSolid::FLAG_ACTIVE)) {
                    continue;
                }
                int isTouched = 0;
                if (pSolid->m_Type == cCollisionSolid::TYPE_SPHERE) {
                    if (p->m_Type == cCollisionSolid::TYPE_SPHERE) {
                        if (pushSphereSphere(pUnit, (cCollisionSolidSphere *)pSolid, pOther, (cCollisionSolidSphere *)p)) {
                            isTouched = 1;
                        }
                    } else if (p->m_Type == cCollisionSolid::TYPE_BOX) {
                        if (pushSphereBox(pUnit, (cCollisionSolidSphere *)pSolid, pOther, (cCollisionSolidBox *)p, 0)) {
                            isTouched = 1;
                        }
                    }
                } else if (pSolid->m_Type == cCollisionSolid::TYPE_BOX) {
                    if (p->m_Type == cCollisionSolid::TYPE_SPHERE) {
                        if (pushSphereBox(pOther, (cCollisionSolidSphere *)p, pUnit, (cCollisionSolidBox *)pSolid, 1)) {
                            isTouched = 1;
                        }
                    } else if (p->m_Type == cCollisionSolid::TYPE_BOX) {
                        if (pushBoxBox(pUnit, (cCollisionSolidBox *)pSolid, pOther, (cCollisionSolidBox *)p)) {
                            isTouched = 1;
                        }
                    }
                }
                if (isTouched) {
                    if (pOther->m_pObj && m_HitNum < HIT_MAX) {
                        m_pHit[m_HitNum] = pOther->m_pObj;
                        m_HitNum++;
                    }
                    isHit = 1;
                    bitOn(pSolid->m_Flag, cCollisionSolid::FLAG_HIT);
                    bitOn(p->m_Flag, cCollisionSolid::FLAG_HIT);
                }
            }
        }
    }
    return isHit;
}

int cCollisionSolidManage::pushSphereSphere(cCollisionSolidManageUnit *pUnit, cCollisionSolidSphere *pSolid, cCollisionSolidManageUnit *pOther,
                                            cCollisionSolidSphere *pOtherSolid) {
    cVec pos(pSolid->m_Pos);
    cVec otherPos(pOtherSolid->m_Pos);
    const f32 *p = pos;
    const f32 *q = otherPos;
    f32 x = q[0] - p[0];
    f32 z = q[2] - p[2];
    f32 radius = pSolid->m_Radius + pOtherSolid->m_Radius;
    f32 distSq = x * x + z * z;
    if (distSq > radius * radius) {
        return 0;
    }
    f32 depth = radius - fpuSqrt(distSq);
    if (pUnit->m_Priority == cCollisionSolidManageUnit::PRIORITY_FIXED) {
        return 1;
    }
    f32 rate;
    if (pUnit->m_Priority == pOther->m_Priority) {
        rate = pOther->m_Rate;
    } else {
        rate = pUnit->m_Priority > pOther->m_Priority ? 1.0f : 0.0f;
    }
    f32 push[4];
    sceVu0SubVector(push, pos, otherPos);
    sceVu0Normalize(push, push);
    sceVu0ScaleVector(push, push, depth);
    pUnit->m_pObj->m_pPos->x += push[0] - push[0] * (1.0f - rate);
    pUnit->m_pObj->m_pPos->z += push[2] - push[2] * (1.0f - rate);
    return 1;
}

/* seen from above */
static inline f32 getDistXZ(const f32 *posA, const f32 *posB) {
    f32 x = posA[0] - posB[0];
    f32 z = posA[2] - posB[2];
    return fpuSqrt(x * x + z * z);
}

int cCollisionSolidManage::pushSphereBox(cCollisionSolidManageUnit *pUnit, cCollisionSolidSphere *pSphere, cCollisionSolidManageUnit *pOther,
                                         cCollisionSolidBox *pBox, int isBoxPushed) {
    cVec pos(pSphere->m_Pos);
    const cObb &box = pBox->m_Obb;
    cVec nearest;
    ObbGetNearestPos(pos, box, nearest);
    f32 dist = getDistXZ(pos, nearest);
    if (dist > pSphere->m_Radius) {
        return 0;
    }
    if (!isBoxPushed) {
        if (pUnit->m_Priority == cCollisionSolidManageUnit::PRIORITY_FIXED) {
            return 1;
        }
        f32 depth = pSphere->m_Radius - dist;
        f32 rate;
        if (pUnit->m_Priority == pOther->m_Priority) {
            rate = pOther->m_Rate;
        } else {
            rate = pUnit->m_Priority > pOther->m_Priority ? 1.0f : 0.0f;
        }
        f32 push[4];
        sceVu0SubVector(push, pos, nearest);
        sceVu0Normalize(push, push);
        sceVu0ScaleVector(push, push, depth);
        pUnit->m_pObj->m_pPos->x += push[0] - push[0] * (1.0f - rate);
        pUnit->m_pObj->m_pPos->z += push[2] - push[2] * (1.0f - rate);
    } else {
        if (pOther->m_Priority == cCollisionSolidManageUnit::PRIORITY_FIXED) {
            return 1;
        }
        f32 depth = pSphere->m_Radius - dist;
        f32 rate;
        if (pUnit->m_Priority == pOther->m_Priority) {
            rate = pUnit->m_Rate;
        } else {
            rate = pOther->m_Priority > pUnit->m_Priority ? 1.0f : 0.0f;
        }
        f32 push[4];
        sceVu0SubVector(push, nearest, pos);
        sceVu0Normalize(push, push);
        sceVu0ScaleVector(push, push, depth);
        pOther->m_pObj->m_pPos->x += push[0] - push[0] * (1.0f - rate);
        pOther->m_pObj->m_pPos->z += push[2] - push[2] * (1.0f - rate);
    }
    return 1;
}

int cCollisionSolidManage::pushBoxBox(cCollisionSolidManageUnit *pUnit, cCollisionSolidBox *pSolid, cCollisionSolidManageUnit *pOther,
                                      cCollisionSolidBox *pOtherSolid) {
    f32 push[4];
    f32 dist;
    const cVec &pos = pSolid->m_Obb.m_Center;
    const cVec &otherPos = pOtherSolid->m_Obb.m_Center;
    if (!ObbCheckObb(pSolid->m_Obb, pOtherSolid->m_Obb, &dist)) {
        return 0;
    }
    f32 x = otherPos.x - pos.x;
    f32 y = otherPos.y - pos.y;
    f32 z = otherPos.z - pos.z;
    f32 depth = dist - fpuSqrt(x * x + y * y + z * z);
    if (depth <= 0.0f) {
        return 0;
    }
    if (pUnit->m_Priority == cCollisionSolidManageUnit::PRIORITY_FIXED) {
        return 1;
    }
    sceVu0SubVector(push, pos, otherPos);
    sceVu0Normalize(push, push);
    sceVu0ScaleVector(push, push, depth);
    f32 rate;
    if (pUnit->m_Priority == pOther->m_Priority) {
        rate = pOther->m_Rate;
    } else {
        rate = 0.0f;
        if (pUnit->m_Priority > pOther->m_Priority) {
            rate = 1.0f;
        }
    }
    pUnit->m_pObj->m_pPos->x += push[0] - push[0] * (1.0f - rate);
    pUnit->m_pObj->m_pPos->z += push[2] - push[2] * (1.0f - rate);
    return 1;
}

void cCollisionSolidManage::SetActive(cGameObj *pObj, bool active) {
    cCollisionSolidManageUnit *pUnit = findUnit(pObj);
    if (pUnit) {
        pUnit->setActive(active);
    }
}

void cCollisionSolidManage::SetPriority(cGameObj *pObj, cCollisionSolidManageUnit::ePRIORITY priority) {
    cCollisionSolidManageUnit *pUnit = findUnit(pObj);
    if (pUnit) {
        pUnit->setPriority(priority);
    }
}

int cCollisionSolidManage::isOverlap(const cVec &minA, const cVec &maxA, const cVec &minB, const cVec &maxB) {
    if (maxA.x < minB.x || minA.x > maxB.x) {
        return 0;
    }
    if (maxA.z < minB.z || minA.z > maxB.z) {
        return 0;
    }
    if (maxA.y < minB.y || minA.y > maxB.y) {
        return 0;
    }
    return 1;
}

void cCollisionSolidManage::Move() {
}

cCollisionSolidManage g_CollSolidManage;
