#include "cPartsCamera.h"
#include "cParts.h"
#include "mtx.h"
#include "Sys.h"

cPartsCamera::cPartsCamera() {
    m_pEye = 0;
    m_pTarget = 0;
}

void cPartsCamera::reset() {
    if (m_pEye && m_pTarget) {
        m_Pos = m_pEye->getWorldTranslation();
        m_Target = m_pTarget->getWorldTranslation();
    }
}

void cPartsCamera::calc() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_CAMERA) {
        return;
    }
    if (m_pEye && m_pTarget) {
        cVec eye = m_pEye->getLocalTranslation();
        cVec target = m_pTarget->getLocalTranslation();
        const cMatrix &mtx = m_pParent->m_Mtx;
        m_Pos = mtx * eye;
        m_Target = mtx * target;
        m_Fov = m_pEye->m_Rot.y * (180.0f / PI);
        capVu0SinCos(m_Up, Adjust_theta(-m_pTarget->m_Rot.y));
        m_Up *= mtx;
        m_Rot = calcRotation(m_Pos, m_Target);
    }
}

void cPartsCamera::SetParts(cParts *pParent, cParts *pEye, cParts *pTarget) {
    m_pParent = pParent;
    m_pEye = pEye;
    m_pTarget = pTarget;
}
