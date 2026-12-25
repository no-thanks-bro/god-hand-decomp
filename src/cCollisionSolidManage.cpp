#include "cCollisionSolidManage.h"
#include "include_asm.h"

static u32 s_SolidNum; /* of all units */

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

INCLUDE_ASM(releaseAll__25cCollisionSolidManageUnit);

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
            p->m_Flag |= cCollisionSolid::FLAG_ACTIVE;
        } else {
            p->m_Flag &= ~cCollisionSolid::FLAG_ACTIVE;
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
    s_SolidNum = 0;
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

INCLUDE_ASM(ChkHit__21cCollisionSolidManageP8cGameObj);

INCLUDE_ASM(func_00134CB0);

INCLUDE_ASM(func_00134E18);

INCLUDE_ASM(func_00135040);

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

INCLUDE_ASM(func_00135250);

INCLUDE_ASM(func_001352F0);

INCLUDE_ASM(func_001352F8);

INCLUDE_ASM(func_00135328);
