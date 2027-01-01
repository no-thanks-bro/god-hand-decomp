#include <new>
#include "cDamageUnit.h"
#include "Sys.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cGameObj.h"
#include "cPlBase.h"
#include "mtx.h"

/* frames for which everything stands still */
static int s_HitStopGive = 0; /* the player has hit something */
static int s_HitStopTake = 0; /* the player was hit */

cDamageColl::cDamageColl() {
    m_No = -1;
    m_pUnit = 0;
    m_IsUsed = 0;
    m_pPrev = 0;
    m_pNext = 0;
}

void cDamageColl::init() {
    m_pUnit = 0;
    m_FlashTime = 0;
    m_pPrev = 0;
    m_pNext = 0;
}

void cDamageColl::getHit(cCollisionUnit **pHit, u16 max) {
    u16 num = 0;
    if (!m_pUnit || !m_pUnit->isActive() || m_pUnit->m_Hit.getNum() <= 0) {
        return;
    }
    m_pUnit->m_Hit.sort();
    for (int i = 0; i < m_pUnit->m_Hit.getNum(); i++) {
        cCollisionUnit *pUnit = m_pUnit->m_Hit.get(i);
        if (pUnit && pUnit->isActive() == true) {
            pHit[num++] = pUnit;
            if (num >= max) {
                break;
            }
        }
    }
}

int cDamageColl::setBox(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &size, cDamageUnit *pOwner) {
    m_pUnit = g_CollisionManager.createRectbox(layer, mtx, pos, rot, size);
    if (!m_pUnit) {
        return -1;
    }
    m_pUnit->m_UserData.set(cCollisionUserData::KEY_DAMAGE, pOwner);
    m_Pos = field_0x10 = m_pUnit->m_pShape->getWorldPos();
    m_IsUsed = 1;
    return m_No;
}

int cDamageColl::setSphere(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, f32 radius, cDamageUnit *pOwner) {
    m_pUnit = g_CollisionManager.createSphere(layer, mtx, pos, radius);
    if (!m_pUnit) {
        return -1;
    }
    m_pUnit->m_UserData.set(cCollisionUserData::KEY_DAMAGE, pOwner);
    m_Pos = field_0x10 = m_pUnit->m_pShape->getWorldPos();
    m_IsUsed = 1;
    return m_No;
}

int cDamageColl::setCylinder(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius, cDamageUnit *pOwner) {
    m_pUnit = g_CollisionManager.createCylinder(layer, mtx, pos, rot, height, radius);
    if (!m_pUnit) {
        return -1;
    }
    m_pUnit->m_UserData.set(cCollisionUserData::KEY_DAMAGE, pOwner);
    m_Pos = field_0x10 = m_pUnit->m_pShape->getWorldPos();
    m_IsUsed = 1;
    return m_No;
}

int cDamageColl::release() {
    g_CollisionManager.release(m_pUnit);
    m_pUnit = 0;
    m_IsUsed = 0;
    return 1;
}

void cDamageColl::stepFlash() {
    if (m_FlashTime != 0) {
        m_FlashTime--;
        if (m_FlashTime == 0) {
            m_pUnit->setActive(false);
        }
    }
}

void cDamageUnit::init() {
    m_Flag = 0;
    m_IsUsed = 0;
    m_HitVec = cVec(0.0f, 0.0f, 0.0f);
    m_HitPos = cVec(0.0f, 0.0f, 0.0f);
    m_pObj = 0;
    m_pSkipObj = 0;
    m_pColl = 0;
    m_SeBlk = -1;
    m_SeNo = 0;
    m_DamageNo = 0;
    setKind(DMG_KIND_NONE);
    m_Damage = 0;
}

void cDamageGive::init() {
    cDamageUnit::init();
    m_Type = TYPE_GIVE;
    m_pHitObj = 0;
}

void cDamageTake::init() {
    cDamageUnit::init();
    m_Type = TYPE_TAKE;
    m_pHitObj = 0;
    m_TakeFlag = 0;
}

cDamageGive::cDamageGive() {
    m_Type = TYPE_GIVE;
    init();
}

cDamageGive::~cDamageGive() {
}

void cDamageGive::updatePos() {
    m_pHitObj = 0;
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->m_Pos = p->m_pUnit->m_pShape->getWorldPos();
        p->field_0x10 = p->m_Pos;
    }
}

void cDamageGive::checkHit() {
    enum {
        HIT_MAX = 20
    };
    if (m_pObj && m_pObj->isSuspend() == true) {
        return;
    }
    cCollisionUnit *hit[HIT_MAX];
    memset(hit, 0, sizeof(hit));
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->getHit(hit, HIT_MAX);
        for (int i = 0; i < HIT_MAX; i++) {
            cCollisionUnit *pHit = hit[i];
            if (!pHit) {
                break;
            }
            cDamageTake *pTake = (cDamageTake *)pHit->m_UserData.get(cCollisionUserData::KEY_DAMAGE);
            cGameObj *pObj = pTake->m_pObj;
            if (pObj) {
                if (pObj->m_MutekiTime > 0.0f) {
                    continue;
                }
                if (pObj == m_pObj) {
                    continue;
                }
                if (pObj == m_pSkipObj) {
                    continue;
                }
                if (pObj->isSuspend() == true) {
                    continue;
                }
                if (!bitTest(pTake->m_Flag, FLAG_THROUGH_WALL) && !bitTest(m_Flag, FLAG_THROUGH_WALL) && m_pObj) {
                    cVec from = *m_pObj->getHitCheckPos();
                    cVec to = *pObj->getHitCheckPos();
                    from.y += 1.0f;
                    to.y += 1.0f;
                    if (ChkLine(from, to, 0, 0,
                                AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_OBJECT | AK_HIT_INFO::FLAG_CLIMB, 0, 0, 0, 0, 0, 0, true)) {
                        continue;
                    }
                }
            }
            bitOn(pTake->m_TakeFlag, cDamageTake::TAKE_HIT);
            bitOn(pTake->m_TakeFlag, 1);
            pTake->setDamageNo(m_DamageNo);
            pTake->setHandOn(m_SeBlk, m_SeNo);
            cVec vec = m_HitVec;
            if (vec.x == 0.0f && vec.y == 0.0f && vec.z == 0.0f) {
                if (pObj) {
                    vec = *pObj->m_pPos - p->m_Pos;
                }
                vec.y = 0.0f;
                pTake->setHitVec(vec);
            } else {
                pTake->setHitVec(vec);
            }
            pTake->m_HitPos = p->m_pUnit->m_pShape->getCenter();
            pTake->m_Damage = m_Damage;
            pTake->m_pHitObj = m_pObj;
            m_pHitObj = pTake->m_pObj;
            if (Getplayer() == m_pObj) {
                g_DmgManage.setHitStop(s_HitStopGive);
            }
            if (Getplayer() == pObj) {
                g_DmgManage.setHitStop(s_HitStopTake);
            }
        }
    }
}

int cDamageGive::setup(DMG_KIND kind, cGameObj *pObj) {
    if (m_Type == TYPE_NONE) {
        return 1;
    }
    m_pHitObj = 0;
    m_pObj = pObj;
    setKind(kind);
    m_IsUsed = 1;
    return 1;
}

void cDamageGive::SetDmgGiveHitVec(const cVec &vec) {
    m_HitVec = vec;
}

void cDamageGive::SetDmgGiveHitVecDir(const cVec &rot) {
    cMatrix mtx;
    cVec vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 1.0f;
    MtxInitRotVec(mtx, rot, 0);
    sceVu0ApplyMatrix(vec, mtx, vec);
    m_HitVec = vec;
}

cDamageTake::cDamageTake() {
    m_Type = TYPE_TAKE;
    m_TakeFlag = 0;
    init();
}

cDamageTake::~cDamageTake() {
}

void cDamageTake::reset() {
    bitOff(m_TakeFlag, TAKE_HIT);
    bitOff(m_TakeFlag, 1);
    bitOff(m_TakeFlag, 2);
    bitOff(m_TakeFlag, 3);
    bitOff(m_TakeFlag, 4);
    bitOff(m_TakeFlag, 5);
    bitOff(m_TakeFlag, 7);
    bitOff(m_TakeFlag, 8);
    bitOff(m_TakeFlag, 9);
    m_pHitObj = 0;
    m_SeBlk = -1;
    m_SeNo = 0;
    m_HitVec.set(0.0f, 0.0f, 0.0f);
    if (!bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_PL) && m_pObj && m_pObj->m_MutekiTime != 0.0f) {
        m_pObj->m_MutekiTime -= m_pObj->m_MotionSpeed * Sys.m_SpeedRate;
        if (m_pObj->m_MutekiTime < 0.0f) {
            m_pObj->m_MutekiTime = 0.0f;
        }
    }
}

void cDamageTake::move() {
}

int cDamageTake::setup(cGameObj *pObj, DMG_KIND kind) {
    if (m_Type == TYPE_NONE) {
        return 1;
    }
    m_pObj = pObj;
    m_IsUsed = 1;
    setKind(kind);
    m_pHitObj = 0;
    return 1;
}

int cDamageUnit::releaseColl() {
    cDamageColl *p = m_pColl;
    if (p) {
        do {
            if (!m_pColl->release()) {
                return 0;
            }
            p = m_pColl;
            m_pColl = p->m_pNext;
            if (p->m_pPrev) {
                p->m_pPrev->m_pNext = p->m_pNext;
            }
            if (p->m_pNext) {
                p->m_pNext->m_pPrev = p->m_pPrev;
            }
            p->init();
        } while (m_pColl);
    }
    return 1;
}

void cDamageUnit::SetDamageCollActive(int no, bool on) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        if (p->m_No == no) {
            p->m_pUnit->setActive(on);
            return;
        }
    }
}

void cDamageUnit::SetDamageCollActive(bool on) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->m_pUnit->setActive(on);
    }
}

void cDamageUnit::SetDamageCollFlashActive(int no, bool on, s16 time) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        if (p->m_No == no) {
            p->m_pUnit->setActive(on);
            p->m_FlashTime = time;
            return;
        }
    }
}

void cDamageUnit::SetDamageCollFlashActive(bool on, s16 time) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->m_pUnit->setActive(on);
        p->m_FlashTime = time;
    }
}

void cDamageUnit::stepFlash() {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->stepFlash();
    }
}

void cDamageUnit::SetDamageCollRadius(int no, f32 radius) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        if (p->m_No == no) {
            p->m_pUnit->m_pShape->setRadius(radius);
            return;
        }
    }
}

void cDamageUnit::SetDamageCollSize(const cVec &size) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->m_pUnit->m_pShape->setSize(size);
    }
}

void cDamageUnit::SetDamageCollOffset(const cVec &pos) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->m_pUnit->m_pShape->setOffsetPos(pos);
    }
}

cCollisionUnit *cDamageUnit::getCollUnit(int no) {
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        if (p->m_No == no) {
            return p->m_pUnit;
        }
    }
    return 0;
}

eCollisionLayer cDamageUnit::getLayer() {
    switch (m_Kind) {
    case DMG_KIND_PLAYER:
        if (m_Type == TYPE_GIVE) {
            return COLLISION_LAYER_GIVE_PLAYER;
        }
        return COLLISION_LAYER_TAKE_PLAYER;
    case DMG_KIND_ENEMY:
        if (m_Type == TYPE_GIVE) {
            return COLLISION_LAYER_GIVE_ENEMY;
        }
        return COLLISION_LAYER_TAKE_ENEMY;
    case DMG_KIND_OBJECT:
        if (m_Type == TYPE_GIVE) {
            return COLLISION_LAYER_GIVE_OBJECT;
        }
        return COLLISION_LAYER_TAKE_OBJECT;
    case DMG_KIND_ALL:
        if (m_Type == TYPE_GIVE) {
            return COLLISION_LAYER_GIVE_ALL;
        }
        return COLLISION_LAYER_TAKE_ALL;
    case DMG_KIND_NONE:
        break;
    }
    return COLLISION_LAYER_NONE;
}

void cDamageUnit::setKind(DMG_KIND kind) {
    m_Kind = kind;
    eCollisionLayer layer = getLayer();
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->m_pUnit->m_Layer = layer;
    }
}

inline void cDamageUnit::addColl(cDamageColl *pColl) {
    if (m_pColl) {
        cDamageColl *p = m_pColl;
        while (p->m_pNext) {
            p = p->m_pNext;
        }
        p->m_pNext = pColl;
        pColl->m_pPrev = p;
    } else {
        m_pColl = pColl;
    }
}

int cDamageUnit::AddDamageCollBox(const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &size) {
    if (m_Type == TYPE_NONE) {
        return -1;
    }
    cDamageColl *pColl = getFreeColl();
    if (!pColl) {
        return -1;
    }
    if (getLayer() == COLLISION_LAYER_NONE) {
        return -1;
    }
    int no = pColl->setBox(getLayer(), mtx, pos, rot, size, this);
    if (no == -1) {
        return -1;
    }
    addColl(pColl);
    return no;
}

int cDamageUnit::AddDamageCollSphere(const cMatrix &mtx, const cVec &pos, f32 radius) {
    if (m_Type == TYPE_NONE) {
        return -1;
    }
    cDamageColl *pColl = getFreeColl();
    if (!pColl) {
        return -1;
    }
    if (getLayer() == COLLISION_LAYER_NONE) {
        return -1;
    }
    int no = pColl->setSphere(getLayer(), mtx, pos, radius, this);
    if (no == -1) {
        return -1;
    }
    addColl(pColl);
    return no;
}

int cDamageUnit::AddDamageCollCylinder(const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius) {
    if (m_Type == TYPE_NONE) {
        return -1;
    }
    cDamageColl *pColl = getFreeColl();
    if (!pColl) {
        return -1;
    }
    if (getLayer() == COLLISION_LAYER_NONE) {
        return -1;
    }
    int no = pColl->setCylinder(getLayer(), mtx, pos, rot, height, radius, this);
    if (no == -1) {
        return -1;
    }
    addColl(pColl);
    return no;
}

int cDamageUnit::isHit(const cGameObj *pObj) {
    enum {
        HIT_MAX = 20
    };
    cCollisionUnit *hit[HIT_MAX];
    memset(hit, 0, sizeof(hit));
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->getHit(hit, HIT_MAX);
        for (int i = 0; i < HIT_MAX; i++) {
            cCollisionUnit *pHit = hit[i];
            if (!pHit) {
                break;
            }
            cDamageUnit *pUnit = (cDamageUnit *)pHit->m_UserData.get(cCollisionUserData::KEY_DAMAGE);
            if (pUnit->m_pObj == pObj) {
                return 1;
            }
        }
    }
    return 0;
}

cDamageManage::cDamageManage() {
}

void cDamageManage::reset() {
    for (u32 i = 0; i < GIVE_NUM; i++) {
        m_Give[i].init();
    }
    for (u32 i = 0; i < TAKE_NUM; i++) {
        m_Take[i].init();
    }
    m_NoGive.setType(cDamageUnit::TYPE_NONE);
    m_NoTake.setType(cDamageUnit::TYPE_NONE);
    for (u32 i = 0; i < GIVE_COLL_NUM; i++) {
        g_DamageGiveColl[i].init();
        g_DamageGiveColl[i].m_No = i;
    }
    for (u32 i = 0; i < TAKE_COLL_NUM; i++) {
        g_DamageTakeColl[i].init();
        g_DamageTakeColl[i].m_No = i;
    }
}

void cDamageManage::init() {
    reset();
}

void cDamageManage::releaseAll() {
    releaseAllGive();
    releaseAllTake();
}

void cDamageManage::move() {
    if (m_HitStop) {
        m_HitStop--;
        return;
    }
    for (u32 i = 0; i < GIVE_NUM; i++) {
        cDamageGive *pGive = &m_Give[i];
        if (pGive->m_IsUsed) {
            pGive->updatePos();
        }
    }
    for (u32 i = 0; i < TAKE_NUM; i++) {
        cDamageTake *pTake = &m_Take[i];
        if (pTake->m_IsUsed) {
            pTake->reset();
        }
    }
    for (u32 i = 0; i < GIVE_NUM; i++) {
        cDamageGive *pGive = &m_Give[i];
        if (pGive->m_IsUsed) {
            pGive->checkHit();
            pGive->stepFlash();
        }
    }
    for (u32 i = 0; i < TAKE_NUM; i++) {
        cDamageTake *pTake = &m_Take[i];
        if (pTake->m_IsUsed) {
            pTake->move();
            pTake->stepFlash();
        }
    }
}

cDamageGive *cDamageManage::CreateDamageGive(DMG_KIND kind, cGameObj *pObj) {
    cDamageGive *pGive = getFreeGive();
    if (pGive) {
        return pGive->setup(kind, pObj) ? pGive : 0;
    }
    return 0;
}

int cDamageManage::ReleaseDamageGive(cDamageGive *pGive) {
    if (!pGive) {
        return 0;
    }
    pGive->releaseColl();
    pGive->init();
    return 1;
}

void cDamageManage::releaseAllGive() {
    for (u32 i = 0; i < GIVE_NUM; i++) {
        ReleaseDamageGive(&m_Give[i]);
    }
}

cDamageGive *cDamageManage::getFreeGive() {
    for (u32 i = 0; i < GIVE_NUM; i++) {
        cDamageGive *pGive = &m_Give[i];
        if (!pGive->m_IsUsed) {
            return pGive;
        }
    }
    return &m_NoGive;
}

cDamageTake *cDamageManage::CreateDamageTake(cGameObj *pObj, DMG_KIND kind) {
    cDamageTake *pTake = getFreeTake();
    if (pTake) {
        return pTake->setup(pObj, kind) ? pTake : 0;
    }
    return 0;
}

int cDamageManage::ReleaseDamageTake(cDamageTake *pTake) {
    if (!pTake) {
        return 0;
    }
    pTake->releaseColl();
    pTake->init();
    return 1;
}

void cDamageManage::releaseAllTake() {
    for (u32 i = 0; i < TAKE_NUM; i++) {
        ReleaseDamageTake(&m_Take[i]);
    }
}

cDamageTake *cDamageManage::getFreeTake() {
    for (u32 i = 0; i < TAKE_NUM; i++) {
        cDamageTake *pTake = &m_Take[i];
        if (!pTake->m_IsUsed) {
            return pTake;
        }
    }
    return &m_NoTake;
}

void cDamageManage::setHitStop(int frame) {
    m_HitStop = frame;
}

int cDamageManage::CkHitStop() {
    return m_HitStop != 0;
}

void cDamageManage::releaseOf(const cGameObj *pObj) {
    for (u32 i = 0; i < GIVE_NUM; i++) {
        cDamageGive *pGive = &m_Give[i];
        if (pGive->m_IsUsed && pGive->m_pObj == pObj) {
            ReleaseDamageGive(pGive);
        }
    }
    for (u32 i = 0; i < TAKE_NUM; i++) {
        cDamageTake *pTake = &m_Take[i];
        if (pTake->m_IsUsed && pTake->m_pObj == pObj) {
            ReleaseDamageTake(pTake);
        }
    }
}

cDamageColl g_DamageGiveColl[GIVE_COLL_NUM];
cDamageColl g_DamageTakeColl[TAKE_COLL_NUM];
cDamageManage g_DmgManage;
