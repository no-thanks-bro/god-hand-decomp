#include "cCamManager.h"
#include "string.h"

cCamManager CamManager;

cCamManager::cCamManager() {
    m_pOldCamera = 0;
    init();
}

void cCamManager::init() {
    m_CamClass = CAM_CLASS_PL;
    m_PlCamera.cMotCamera::reset();
    CamWork() = &m_PlCamera;
}

void cCamManager::copyCamera(cCamera *dst, const cCamera *src, u8 copy) {
    if (copy & COPY_POS) {
        dst->m_Pos = src->m_Pos;
    }
    if (copy & COPY_TARGET) {
        dst->m_Target = src->m_Target;
    }
    if (copy & COPY_ALL) {
        memcpy(dst, src, sizeof(cCamera));
    }
}

void cCamManager::setPlCamera(u8 copy) {
    if (m_CamClass == CAM_CLASS_PL || m_CamClass == CAM_CLASS_LOCK) {
        return;
    }
    if (copy) {
        copyCamera(&m_PlCamera, CamWork(), copy);
    }
    m_OldCamClass = m_CamClass;
    m_pOldCamera = CamWork();
    CamWork() = &m_PlCamera;
    m_CamClass = CAM_CLASS_PL;
}

void cCamManager::setMotCamera(u8 copy) {
    if (m_CamClass == CAM_CLASS_MOT || m_CamClass == CAM_CLASS_LOCK) {
        return;
    }
    if (copy) {
        copyCamera(&m_MotCamera, CamWork(), copy);
    }
    m_OldCamClass = m_CamClass;
    m_pOldCamera = CamWork();
    CamWork() = &m_MotCamera;
    m_CamClass = CAM_CLASS_MOT;
}

void cCamManager::setPartsCamera(u8 copy) {
    if (m_CamClass == CAM_CLASS_PARTS || m_CamClass == CAM_CLASS_LOCK) {
        return;
    }
    if (copy) {
        copyCamera(&m_PartsCamera, CamWork(), copy);
    }
    m_OldCamClass = m_CamClass;
    m_pOldCamera = CamWork();
    CamWork() = &m_PartsCamera;
    m_CamClass = CAM_CLASS_PARTS;
}

void cCamManager::setSubScrCamera(u8 copy) {
    if (m_CamClass == CAM_CLASS_SUB_SCR || m_CamClass == CAM_CLASS_LOCK) {
        return;
    }
    if (copy) {
        copyCamera(&m_SubScrCamera, CamWork(), copy);
    }
    m_OldCamClass = m_CamClass;
    m_pOldCamera = CamWork();
    CamWork() = &m_SubScrCamera;
    m_SubScrCamera.cCamera::reset();
    m_CamClass = CAM_CLASS_SUB_SCR;
}

void cCamManager::setOldCamera(u8 copy) {
    if (m_CamClass == CAM_CLASS_LOCK) {
        return;
    }
    u32 camClass = m_CamClass;
    cCamera *pCamera = pCamWork;
    if (!m_pOldCamera) {
        m_CamClass = CAM_CLASS_PL;
        CamWork() = &m_PlCamera;
    } else {
        m_CamClass = m_OldCamClass;
        pCamWork = m_pOldCamera;
    }
    m_OldCamClass = camClass;
    m_pOldCamera = pCamera;
}

u32 cCamManager::isCk_CamClass(u32 mask) {
    return mask & m_CamClass;
}

void cCamManager::moveMotCamera() {
    if (m_CamClass & CAM_CLASS_MOT) {
        pCamWork->move();
    }
}

void cCamManager::move() {
    m_Area.move(&m_PlCamera);
    if (!(m_CamClass & CAM_CLASS_MOT)) {
        pCamWork->move();
    }
}
