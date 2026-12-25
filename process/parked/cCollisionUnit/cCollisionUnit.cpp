/* The whole file: all 87 functions and all data compare equal. Put it back as src/cCollisionUnit.cpp with, in config/compiler.json under "units",
   "src/cCollisionUnit.cpp": {"add": "-fno-static-dtors"} (or the option for all of main). The build then differs from the game in one address (two instructions, 0x2BACA4):
   ~cCollisionUnit refers to the table of cUnit, in the game to its first copy (0x42c320, file of cOtTag), in ours to the copy of this file (0x44bf30).
   Needed: tools/deadstrip.py turns a virtual table whose name in config/symbols/ lies outside of the file into a reference, and leaves its bytes in .rodata;
   the PROVIDE of the name does not win against the weak table of the object. */
#include <new>
#include "cCollisionUnit.h"

cCollisionUnit::cCollisionUnit() : m_ReportFlag(0) {
    m_UserData.clear();
    m_Flag |= FLAG_USED | FLAG_ACTIVE;
}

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

/* GUESS: the names; which two kinds of shape are tested, the smaller eType first */
enum eShapePair {
    SHAPE_PAIR_NONE,
    SHAPE_PAIR_SPHERE_SPHERE,
    SHAPE_PAIR_SPHERE_CAPSULE,
    SHAPE_PAIR_SPHERE_CYLINDER,
    SHAPE_PAIR_SPHERE_BOX,
    SHAPE_PAIR_SPHERE_RECTBOX,
    SHAPE_PAIR_SPHERE_LINE,
    SHAPE_PAIR_SPHERE_POINT,
    SHAPE_PAIR_CAPSULE_CAPSULE,
    SHAPE_PAIR_CAPSULE_CYLINDER,
    SHAPE_PAIR_CAPSULE_BOX,
    SHAPE_PAIR_CAPSULE_RECTBOX,
    SHAPE_PAIR_CAPSULE_LINE,
    SHAPE_PAIR_CAPSULE_POINT,
    SHAPE_PAIR_CYLINDER_CYLINDER,
    SHAPE_PAIR_CYLINDER_BOX,
    SHAPE_PAIR_CYLINDER_RECTBOX,
    SHAPE_PAIR_CYLINDER_LINE,
    SHAPE_PAIR_CYLINDER_POINT,
    SHAPE_PAIR_BOX_BOX,
    SHAPE_PAIR_BOX_RECTBOX,
    SHAPE_PAIR_BOX_LINE,
    SHAPE_PAIR_BOX_POINT,
    SHAPE_PAIR_RECTBOX_RECTBOX,
    SHAPE_PAIR_RECTBOX_LINE,
    SHAPE_PAIR_RECTBOX_POINT
};

void cCollisionManager::checkAll() {
    for (cCollisionUnit *pGive = m_pTop; pGive; pGive = (cCollisionUnit *)pGive->m_pNext) {
        if (pGive->isActive() != true || pGive->m_IsGiver != true) {
            continue;
        }
        for (cCollisionUnit *pTake = m_pTop; pTake; pTake = (cCollisionUnit *)pTake->m_pNext) {
            if (pTake->isActive() != true || pTake->m_IsGiver != false) {
                continue;
            }
            if (!(m_HitMask[pGive->m_Layer] & (1 << pTake->m_Layer))) {
                continue;
            }
            if (cCollisionUtils::checkSphereSphere(pGive->m_pShape->getCenter(), pGive->m_pShape->getBoundRadius(), pTake->m_pShape->getCenter(),
                                                   pTake->m_pShape->getBoundRadius()) != true) {
                continue;
            }

            int pair = SHAPE_PAIR_NONE;
            bool swap = false;
            switch (pGive->m_pShape->m_Type) {
            case cCollisionShape::TYPE_SPHERE:
                switch (pTake->m_pShape->m_Type) {
                case cCollisionShape::TYPE_SPHERE:
                    pair = SHAPE_PAIR_SPHERE_SPHERE;
                    break;
                case cCollisionShape::TYPE_CAPSULE:
                    pair = SHAPE_PAIR_SPHERE_CAPSULE;
                    break;
                case cCollisionShape::TYPE_CYLINDER:
                    pair = SHAPE_PAIR_SPHERE_CYLINDER;
                    break;
                case cCollisionShape::TYPE_BOX:
                    pair = SHAPE_PAIR_SPHERE_BOX;
                    break;
                case cCollisionShape::TYPE_RECTBOX:
                    pair = SHAPE_PAIR_SPHERE_RECTBOX;
                    break;
                case cCollisionShape::TYPE_LINE:
                    pair = SHAPE_PAIR_SPHERE_LINE;
                    break;
                case cCollisionShape::TYPE_POINT:
                    pair = SHAPE_PAIR_SPHERE_POINT;
                    break;
                }
                break;
            case cCollisionShape::TYPE_CAPSULE:
                switch (pTake->m_pShape->m_Type) {
                case cCollisionShape::TYPE_SPHERE:
                    pair = SHAPE_PAIR_SPHERE_CAPSULE;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CAPSULE:
                    pair = SHAPE_PAIR_CAPSULE_CAPSULE;
                    break;
                case cCollisionShape::TYPE_CYLINDER:
                    pair = SHAPE_PAIR_CAPSULE_CYLINDER;
                    break;
                case cCollisionShape::TYPE_BOX:
                    pair = SHAPE_PAIR_CAPSULE_BOX;
                    break;
                case cCollisionShape::TYPE_RECTBOX:
                    pair = SHAPE_PAIR_CAPSULE_RECTBOX;
                    break;
                case cCollisionShape::TYPE_LINE:
                    pair = SHAPE_PAIR_CAPSULE_LINE;
                    break;
                case cCollisionShape::TYPE_POINT:
                    pair = SHAPE_PAIR_CAPSULE_POINT;
                    break;
                }
                break;
            case cCollisionShape::TYPE_CYLINDER:
                switch (pTake->m_pShape->m_Type) {
                case cCollisionShape::TYPE_SPHERE:
                    pair = SHAPE_PAIR_SPHERE_CYLINDER;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CAPSULE:
                    pair = SHAPE_PAIR_CAPSULE_CYLINDER;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CYLINDER:
                    pair = SHAPE_PAIR_CYLINDER_CYLINDER;
                    break;
                case cCollisionShape::TYPE_BOX:
                    pair = SHAPE_PAIR_CYLINDER_BOX;
                    break;
                case cCollisionShape::TYPE_RECTBOX:
                    pair = SHAPE_PAIR_CYLINDER_RECTBOX;
                    break;
                case cCollisionShape::TYPE_LINE:
                    pair = SHAPE_PAIR_CYLINDER_LINE;
                    break;
                case cCollisionShape::TYPE_POINT:
                    pair = SHAPE_PAIR_CYLINDER_POINT;
                    break;
                }
                break;
            case cCollisionShape::TYPE_BOX:
                switch (pTake->m_pShape->m_Type) {
                case cCollisionShape::TYPE_SPHERE:
                    pair = SHAPE_PAIR_SPHERE_BOX;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CAPSULE:
                    pair = SHAPE_PAIR_CAPSULE_BOX;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CYLINDER:
                    pair = SHAPE_PAIR_CYLINDER_BOX;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_BOX:
                    pair = SHAPE_PAIR_BOX_BOX;
                    break;
                case cCollisionShape::TYPE_RECTBOX:
                    pair = SHAPE_PAIR_BOX_RECTBOX;
                    break;
                case cCollisionShape::TYPE_LINE:
                    pair = SHAPE_PAIR_BOX_LINE;
                    break;
                case cCollisionShape::TYPE_POINT:
                    pair = SHAPE_PAIR_BOX_POINT;
                    break;
                }
                break;
            case cCollisionShape::TYPE_RECTBOX:
                switch (pTake->m_pShape->m_Type) {
                case cCollisionShape::TYPE_SPHERE:
                    pair = SHAPE_PAIR_SPHERE_RECTBOX;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CAPSULE:
                    pair = SHAPE_PAIR_CAPSULE_RECTBOX;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CYLINDER:
                    pair = SHAPE_PAIR_CYLINDER_RECTBOX;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_BOX:
                    pair = SHAPE_PAIR_BOX_RECTBOX;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_RECTBOX:
                    pair = SHAPE_PAIR_RECTBOX_RECTBOX;
                    break;
                case cCollisionShape::TYPE_LINE:
                    pair = SHAPE_PAIR_RECTBOX_LINE;
                    break;
                case cCollisionShape::TYPE_POINT:
                    pair = SHAPE_PAIR_RECTBOX_POINT;
                    break;
                }
                break;
            case cCollisionShape::TYPE_LINE:
                switch (pTake->m_pShape->m_Type) {
                case cCollisionShape::TYPE_SPHERE:
                    pair = SHAPE_PAIR_SPHERE_LINE;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CAPSULE:
                    pair = SHAPE_PAIR_CAPSULE_LINE;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CYLINDER:
                    pair = SHAPE_PAIR_CYLINDER_LINE;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_BOX:
                    pair = SHAPE_PAIR_BOX_LINE;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_RECTBOX:
                    pair = SHAPE_PAIR_RECTBOX_LINE;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_LINE:
                case cCollisionShape::TYPE_POINT:
                    pair = SHAPE_PAIR_NONE;
                    break;
                }
                break;
            case cCollisionShape::TYPE_POINT:
                switch (pTake->m_pShape->m_Type) {
                case cCollisionShape::TYPE_SPHERE:
                    pair = SHAPE_PAIR_SPHERE_POINT;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CAPSULE:
                    pair = SHAPE_PAIR_CAPSULE_POINT;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_CYLINDER:
                    pair = SHAPE_PAIR_CYLINDER_POINT;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_BOX:
                    pair = SHAPE_PAIR_BOX_POINT;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_RECTBOX:
                    pair = SHAPE_PAIR_RECTBOX_POINT;
                    swap = true;
                    break;
                case cCollisionShape::TYPE_LINE:
                case cCollisionShape::TYPE_POINT:
                    pair = SHAPE_PAIR_NONE;
                    break;
                }
                break;
            }

            cCollisionShape *pA;
            cCollisionShape *pB;
            if (swap == true) {
                pA = pTake->m_pShape;
                pB = pGive->m_pShape;
            } else {
                pA = pGive->m_pShape;
                pB = pTake->m_pShape;
            }

            bool hit = false;
            switch (pair) {
            case SHAPE_PAIR_SPHERE_SPHERE:
                hit = true;
                break;
            case SHAPE_PAIR_SPHERE_CAPSULE:
                hit = cCollisionUtils::checkSphereCapsule(pA->getWorldPos(), pA->getRadius(),
                    pB->getWorldMtx(), pB->getRadius(), pB->getHeight());
                break;
            case SHAPE_PAIR_SPHERE_CYLINDER:
                hit = cCollisionUtils::checkSphereCylinder(pA->getWorldPos(), pA->getRadius(),
                    pB->getWorldMtx(), pB->getRadius(), pB->getHeight());
                break;
            case SHAPE_PAIR_SPHERE_BOX:
                hit = cCollisionUtils::checkSphereBox(pA->getWorldPos(), pA->getRadius(),
                    pB->getWorldMtx(), ((cCollisionShapeBox *)pB)->m_Corner);
                break;
            case SHAPE_PAIR_SPHERE_RECTBOX:
                hit = cCollisionUtils::checkSphereRectbox(pA->getWorldPos(), pA->getRadius(),
                    pB->getWorldMtx(), pB->getSize());
                break;
            case SHAPE_PAIR_SPHERE_LINE:
                hit = cCollisionUtils::checkSphereLine(pA->getWorldPos(), pA->getRadius(),
                    pB->getWorldMtx(), ((cCollisionShapeLine *)pB)->m_Line);
                break;
            case SHAPE_PAIR_SPHERE_POINT:
                hit = true;
                break;
            case SHAPE_PAIR_CAPSULE_CAPSULE:
                hit = cCollisionUtils::checkCapsuleCapsule(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), pB->getRadius(), pB->getHeight());
                break;
            case SHAPE_PAIR_CAPSULE_CYLINDER:
                hit = cCollisionUtils::checkCapsuleCylinder(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), pB->getRadius(), pB->getHeight());
                break;
            case SHAPE_PAIR_CAPSULE_BOX:
                hit = cCollisionUtils::checkCapsuleBox(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), ((cCollisionShapeBox *)pB)->m_Corner);
                break;
            case SHAPE_PAIR_CAPSULE_RECTBOX:
                hit = cCollisionUtils::checkCapsuleRectbox(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), pB->getSize());
                break;
            case SHAPE_PAIR_CAPSULE_LINE:
                hit = cCollisionUtils::checkCapsuleLine(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), ((cCollisionShapeLine *)pB)->m_Line);
                break;
            case SHAPE_PAIR_CAPSULE_POINT:
                hit = cCollisionUtils::checkCapsulePoint(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldPos());
                break;
            case SHAPE_PAIR_CYLINDER_CYLINDER:
                hit = cCollisionUtils::checkCylinderCylinder(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), pB->getRadius(), pB->getHeight());
                break;
            case SHAPE_PAIR_CYLINDER_BOX:
                hit = cCollisionUtils::checkCylinderBox(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), ((cCollisionShapeBox *)pB)->m_Corner);
                break;
            case SHAPE_PAIR_CYLINDER_RECTBOX:
                hit = cCollisionUtils::checkCylinderRectbox(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), pB->getSize());
                break;
            case SHAPE_PAIR_CYLINDER_LINE:
                hit = cCollisionUtils::checkCylinderLine(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldMtx(), ((cCollisionShapeLine *)pB)->m_Line);
                break;
            case SHAPE_PAIR_CYLINDER_POINT:
                hit = cCollisionUtils::checkCylinderPoint(pA->getWorldMtx(), pA->getRadius(), pA->getHeight(),
                    pB->getWorldPos());
                break;
            case SHAPE_PAIR_BOX_BOX:
                hit = cCollisionUtils::checkBoxBox(pA->getWorldMtx(), ((cCollisionShapeBox *)pA)->m_Corner,
                    pB->getWorldMtx(), ((cCollisionShapeBox *)pB)->m_Corner);
                break;
            case SHAPE_PAIR_BOX_RECTBOX:
                hit = cCollisionUtils::checkBoxRectbox(pA->getWorldMtx(), ((cCollisionShapeBox *)pA)->m_Corner,
                    pB->getWorldMtx(), pB->getSize());
                break;
            case SHAPE_PAIR_BOX_LINE:
                hit = cCollisionUtils::checkBoxLine(pA->getWorldMtx(), ((cCollisionShapeBox *)pA)->m_Corner,
                    pB->getWorldMtx(), ((cCollisionShapeLine *)pB)->m_Line);
                break;
            case SHAPE_PAIR_BOX_POINT:
                hit = cCollisionUtils::checkBoxPoint(pA->getWorldMtx(), ((cCollisionShapeBox *)pA)->m_Corner,
                    pB->getWorldPos());
                break;
            case SHAPE_PAIR_RECTBOX_RECTBOX:
                hit = cCollisionUtils::checkRectboxRectbox(pA->getWorldMtx(), pA->getSize(),
                    pB->getWorldMtx(), pB->getSize());
                break;
            case SHAPE_PAIR_RECTBOX_LINE:
                hit = cCollisionUtils::checkRectboxLine(pA->getWorldMtx(), pA->getSize(),
                    pB->getWorldMtx(), ((cCollisionShapeLine *)pB)->m_Line);
                break;
            case SHAPE_PAIR_RECTBOX_POINT:
                hit = cCollisionUtils::checkRectboxPoint(pA->getWorldMtx(), pA->getSize(),
                    pB->getWorldPos());
                break;
            case SHAPE_PAIR_NONE:
                hit = false;
                break;
            }

            if (hit == true) {
                cVec d;
                d = pGive->m_pShape->getWorldPos() - pTake->m_pShape->getWorldPos();
                f32 distSq = d.magnitudeSq();
                if (!pTake->isReportOff()) {
                    pGive->m_Hit.add(pTake, distSq);
                }
                if (!pGive->isReportOff()) {
                    pTake->m_Hit.add(pGive, distSq);
                }
            }
        }
    }
}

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

/* GUESS: nothing calls it, only the class of its shape is left in the game */
cCollisionUnit *cCollisionManager::createCapsule(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius) {
    cCollisionUnit *pUnit = create(cCollisionShape::TYPE_CAPSULE);
    if (pUnit) {
        if (pUnit->isUsed()) {
            pUnit->setLayer(layer);
            cCollisionShapeCapsule *pShape = new (pUnit->m_ShapeBuf) cCollisionShapeCapsule(mtx, pos, rot);
            pShape->setHeight(height);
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

/* GUESS: nothing calls it, only the class of its shape is left in the game */
cCollisionUnit *cCollisionManager::createBox(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec *pCorner) {
    cCollisionUnit *pUnit = create(cCollisionShape::TYPE_BOX);
    if (pUnit) {
        if (pUnit->isUsed()) {
            pUnit->setLayer(layer);
            cCollisionShapeBox *pShape = new (pUnit->m_ShapeBuf) cCollisionShapeBox(mtx, pos, rot);
            for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
                pShape->m_Corner[i] = pCorner[i];
            }
            pShape->updateBoundRadius();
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

/* GUESS: nothing calls it, only the class of its shape is left in the game */
cCollisionUnit *cCollisionManager::createLine(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &line) {
    cCollisionUnit *pUnit = create(cCollisionShape::TYPE_LINE);
    if (pUnit) {
        if (pUnit->isUsed()) {
            pUnit->setLayer(layer);
            cCollisionShapeLine *pShape = new (pUnit->m_ShapeBuf) cCollisionShapeLine(mtx, pos, rot);
            pShape->m_Line = line;
            pShape->updateBoundRadius();
            pUnit->m_pShape = pShape;
            return pUnit;
        }
        release(pUnit);
    }
    return 0;
}

/* GUESS: nothing calls it, only the class of its shape is left in the game */
cCollisionUnit *cCollisionManager::createPoint(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos) {
    cCollisionUnit *pUnit = create(cCollisionShape::TYPE_POINT);
    if (pUnit) {
        if (pUnit->isUsed()) {
            pUnit->setLayer(layer);
            cCollisionShapePoint *pShape = new (pUnit->m_ShapeBuf) cCollisionShapePoint(mtx, pos, ZeroVec);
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

cCollisionManager g_CollisionManager;
