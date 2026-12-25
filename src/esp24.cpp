#include "esp24.h"
#include "cCamera.h"
#include "dbEffErr.h"

#define SET_VIB_Y() \
    CamWork()->m_VibWidthY = m_pEst->m_ParamF[0]; \
    CamWork()->m_VibSpeedY = m_pEst->m_ParamF[1]; \
    CamWork()->m_VibDampY = m_pEst->m_ParamF[2]; \
    CamWork()->m_VibAngleY = m_pEst->m_ParamF[3];

#define SET_VIB_X() \
    CamWork()->m_VibWidthX = m_pEst->m_ParamF[4]; \
    CamWork()->m_VibSpeedX = m_pEst->m_ParamF[5]; \
    CamWork()->m_VibDampX = m_pEst->m_ParamF[6]; \
    CamWork()->m_VibAngleX = m_pEst->m_ParamF[7];

esp24::~esp24() {
}

bool esp24::isCameraNear() {
    cVec diff = getWorldTranslation();
    cVec camera = CamWork()->m_Pos;
    if (m_Range == 0.0f) {
        return true;
    }
    diff.x -= camera.x;
    diff.y -= camera.y;
    diff.z -= camera.z;
    diff *= 1000.0f;
    if (m_Range < diff.magnitude()) {
        return false;
    }
    return true;
}

int esp24::setup(tagEFF_PARAM *pParam) {
    SET_VIB_Y();
    SET_VIB_X();
    m_Range = m_pEst->m_ParamF[8] * 1000.0f;
    m_TimeY = m_pEst->m_ParamB[0];
    m_TimeX = m_pEst->m_ParamB[1];
    if (m_TimeY < -1) {
        printEffErr(this, "ESP_ID[%d] : c0[%d] invalid.", m_TimeY);
        return 0;
    }
    if (m_TimeX < -1) {
        printEffErr(this, "ESP_ID[%d] : c1[%d] invalid.", m_TimeX);
        return 0;
    }
    if (isCameraNear()) {
        if (m_TimeY != -1) {
            CamWork()->m_VibTimeY = m_TimeY;
        } else {
            CamWork()->m_VibTimeY = 0;
        }
        if (m_TimeX != -1) {
            CamWork()->m_VibTimeX = m_TimeX;
        } else {
            CamWork()->m_VibTimeX = 0;
        }
    }
    return 1;
}

void esp24::update() {
    espBase::update();
    bool isNew = false;
    if (m_TimeY == -1 && isCameraNear()) {
        if (CamWork()->m_VibTimeY != 1) {
            isNew = true;
        }
        CamWork()->m_VibTimeY = 2;
    }
    if (m_TimeX == -1 && isCameraNear()) {
        if (CamWork()->m_VibTimeX != 1) {
            isNew = true;
        }
        CamWork()->m_VibTimeX = 2;
    }
    if (isNew) {
        if (m_TimeY == -1) {
            SET_VIB_Y();
        }
        if (m_TimeX == -1) {
            SET_VIB_X();
        }
    }
    if (m_TimeY != -1 && m_TimeX != -1) {
        kill();
    }
}

void esp24::Trans() {
}
