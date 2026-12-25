/* 98.78%, 900 instructions of 900: all operations are there, four branches differ (b in place of bnez and bnel, one block less).
   Not tried: hasRoom() of cCollisionHitList as int, add() with one return per case, the conditions of the two loops nested instead of continue. */
#include "cCollisionUnit.h"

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
                if (!(pTake->m_ReportFlag & cCollisionUnit::REPORT_OFF)) {
                    pGive->m_Hit.add(pTake, distSq);
                }
                if (!(pGive->m_ReportFlag & cCollisionUnit::REPORT_OFF)) {
                    pTake->m_Hit.add(pGive, distSq);
                }
            }
        }
    }
}
