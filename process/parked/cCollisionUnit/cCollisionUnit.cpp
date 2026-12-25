/* The whole file; all but the INCLUDE_ASM lines compare equal. It does not build yet: the INCLUDE_ASM line of cManager::release stands in front of
   the template functions, in the game behind them (function 17). As soon as release matches in cManager.h, take that line out. */
#include "cCollisionUnit.h"
#include "include_asm.h"

INCLUDE_ASM(__14cCollisionUnit);

int cCollisionManager::isGiver(eCollisionLayer layer) {
    switch (layer) {
    case COLLISION_LAYER_NONE:
    case COLLISION_LAYER_GIVE_0:
    case COLLISION_LAYER_GIVE_1:
    case COLLISION_LAYER_GIVE_2:
    case COLLISION_LAYER_GIVE_3:
        return 1;
    case COLLISION_LAYER_TAKE_0:
    case COLLISION_LAYER_TAKE_1:
    case COLLISION_LAYER_TAKE_2:
    case COLLISION_LAYER_TAKE_3:
        return 0;
    }
    return 0;
}

void cCollisionUnit::setLayer(eCollisionLayer layer) {
    m_Layer = layer;
    m_IsGiver = g_CollisionManager.isGiver(layer);
}

void cCollisionUnit::update() {
    m_Hit.m_Num = 0;
    if (isActive()) {
        m_pShape->update();
    }
}

cCollisionManager::cCollisionManager() : cManager<cCollisionUnit>(sizeof(cCollisionUnit), RELEASE_LATER) {
}

cCollisionManager::~cCollisionManager() {
}

void cCollisionManager::setup() {
    init();
    alloc(UNIT_NUM);
    setLayerHit(1, COLLISION_LAYER_GIVE_0, COLLISION_LAYER_TAKE_1);
    setLayerHit(1, COLLISION_LAYER_GIVE_0, COLLISION_LAYER_TAKE_2);
    setLayerHit(1, COLLISION_LAYER_GIVE_0, COLLISION_LAYER_TAKE_3);
    setLayerHit(1, COLLISION_LAYER_TAKE_0, COLLISION_LAYER_GIVE_1);
    setLayerHit(1, COLLISION_LAYER_TAKE_0, COLLISION_LAYER_GIVE_2);
    setLayerHit(1, COLLISION_LAYER_TAKE_0, COLLISION_LAYER_GIVE_3);
    setLayerHit(1, COLLISION_LAYER_GIVE_1, COLLISION_LAYER_TAKE_0);
    setLayerHit(1, COLLISION_LAYER_GIVE_1, COLLISION_LAYER_TAKE_2);
    setLayerHit(1, COLLISION_LAYER_GIVE_1, COLLISION_LAYER_TAKE_3);
    setLayerHit(1, COLLISION_LAYER_TAKE_1, COLLISION_LAYER_GIVE_0);
    setLayerHit(1, COLLISION_LAYER_TAKE_1, COLLISION_LAYER_GIVE_2);
    setLayerHit(1, COLLISION_LAYER_TAKE_1, COLLISION_LAYER_GIVE_3);
    setLayerHit(1, COLLISION_LAYER_GIVE_2, COLLISION_LAYER_TAKE_0);
    setLayerHit(1, COLLISION_LAYER_GIVE_2, COLLISION_LAYER_TAKE_1);
    setLayerHit(1, COLLISION_LAYER_GIVE_2, COLLISION_LAYER_TAKE_3);
    setLayerHit(1, COLLISION_LAYER_TAKE_2, COLLISION_LAYER_GIVE_0);
    setLayerHit(1, COLLISION_LAYER_TAKE_2, COLLISION_LAYER_GIVE_1);
    setLayerHit(1, COLLISION_LAYER_TAKE_2, COLLISION_LAYER_GIVE_3);
    setLayerHit(1, COLLISION_LAYER_GIVE_3, COLLISION_LAYER_TAKE_0);
    setLayerHit(1, COLLISION_LAYER_GIVE_3, COLLISION_LAYER_TAKE_1);
    setLayerHit(1, COLLISION_LAYER_GIVE_3, COLLISION_LAYER_TAKE_2);
    setLayerHit(1, COLLISION_LAYER_GIVE_3, COLLISION_LAYER_TAKE_3);
    setLayerHit(1, COLLISION_LAYER_TAKE_3, COLLISION_LAYER_GIVE_0);
    setLayerHit(1, COLLISION_LAYER_TAKE_3, COLLISION_LAYER_GIVE_1);
    setLayerHit(1, COLLISION_LAYER_TAKE_3, COLLISION_LAYER_GIVE_2);
    setLayerHit(1, COLLISION_LAYER_TAKE_3, COLLISION_LAYER_GIVE_3);
}

void cCollisionManager::setLayerHit(int on, int layerA, int layerB) {
    if (on == 1) {
        m_HitMask[layerA] |= 1 << layerB;
        m_HitMask[layerB] |= 1 << layerA;
    } else {
        m_HitMask[layerA] &= ~(1 << layerB);
        m_HitMask[layerB] |= ~(1 << layerA);
    }
}

cCollisionUnit *cCollisionManager::checkNearCollision(eCollisionLayer layer, const cVec &pos, f32 dist) {
    f32 distSq = dist * dist;
    int giver = isGiver(layer);
    cVec d;
    for (cCollisionUnit *pUnit = m_pTop; pUnit; pUnit = (cCollisionUnit *)pUnit->m_pNext) {
        if (pUnit->isActive() == true && pUnit->m_IsGiver != giver && (m_HitMask[layer] & (1 << pUnit->m_Layer))) {
            d = pUnit->m_pShape->getWorldPos() - pos;
            if (d.magnitudeSq() < distSq) {
                return pUnit;
            }
        }
    }
    return 0;
}

INCLUDE_ASM(checkAll__17cCollisionManager);

void cCollisionManager::move() {
    cManager<cCollisionUnit>::update();
    for (cCollisionUnit *pUnit = m_pTop; pUnit; pUnit = (cCollisionUnit *)pUnit->m_pNext) {
        pUnit->update();
    }
    checkAll();
}

void cCollisionManager::vfunc_05(cCollisionUnit *pUnit, ...) {
}

cCollisionUnit *cCollisionManager::createSphere(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, f32 radius) {
    cCollisionUnit *pUnit = create(cCollisionShape::TYPE_SPHERE);
    if (pUnit) {
        if (pUnit->isUsed()) {
        pUnit->setLayer(layer);
        cCollisionShape *pShape = new (pUnit->m_ShapeBuf) cCollisionShapeSphere(mtx, pos, ZeroVec);
        pShape->setRadius(radius);
        pUnit->m_pShape = pShape;
            return pUnit;
        }
        release(pUnit);
    }
    return 0;
}

cCollisionUnit *cCollisionManager::createCylinder(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius) {
    cCollisionUnit *pUnit = create(cCollisionShape::TYPE_CYLINDER);
    if (pUnit) {
        if (pUnit->isUsed()) {
        pUnit->setLayer(layer);
        cCollisionShape *pShape = new (pUnit->m_ShapeBuf) cCollisionShapeCylinder(mtx, pos, rot);
        pShape->setRadius(radius);
        pShape->setHeight(height);
        pUnit->m_pShape = pShape;
            return pUnit;
        }
        release(pUnit);
    }
    return 0;
}

cCollisionUnit *cCollisionManager::createRectbox(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &size) {
    cCollisionUnit *pUnit = create(cCollisionShape::TYPE_RECTBOX);
    if (pUnit) {
        if (pUnit->isUsed()) {
        pUnit->setLayer(layer);
        cCollisionShape *pShape = new (pUnit->m_ShapeBuf) cCollisionShapeRectbox(mtx, pos, rot);
        pShape->setSize(size);
        pShape->updateBoundRadius();
        pUnit->m_pShape = pShape;
            return pUnit;
        }
        release(pUnit);
    }
    return 0;
}

int cCollisionManager::construct(cCollisionUnit *pUnit, u32 id) {
    new (pUnit) cCollisionUnit;
    return 1;
}

INCLUDE_ASM(release__t8cManager1Z14cCollisionUnitP14cCollisionUnit);

cCollisionManager g_CollisionManager;
