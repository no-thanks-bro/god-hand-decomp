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
    if (m_TimeY < TIME_ENDLESS) {
        /* a slip of the game, here and below: m_EspId is missing */
        printEffErr(this, "ESP_ID[%d] : c0[%d] invalid.", m_TimeY);
        return 0;
    }
    if (m_TimeX < TIME_ENDLESS) {
        printEffErr(this, "ESP_ID[%d] : c1[%d] invalid.", m_TimeX);
        return 0;
    }
    if (isCameraNear()) {
        if (m_TimeY != TIME_ENDLESS) {
            CamWork()->m_VibTimeY = m_TimeY;
        } else {
            CamWork()->m_VibTimeY = 0;
        }
        if (m_TimeX != TIME_ENDLESS) {
            CamWork()->m_VibTimeX = m_TimeX;
        } else {
            CamWork()->m_VibTimeX = 0;
        }
    }
    return 1;
}

/* Without an end the camera is told in each frame to shake for two more; one of them is left when it has shaken since the last frame. */
void esp24::update() {
    espBase::update();
    bool isNew = false;
    if (m_TimeY == TIME_ENDLESS && isCameraNear()) {
        if (CamWork()->m_VibTimeY != 1) {
            isNew = true;
        }
        CamWork()->m_VibTimeY = 2;
    }
    if (m_TimeX == TIME_ENDLESS && isCameraNear()) {
        if (CamWork()->m_VibTimeX != 1) {
            isNew = true;
        }
        CamWork()->m_VibTimeX = 2;
    }
    if (isNew) {
        if (m_TimeY == TIME_ENDLESS) {
            SET_VIB_Y();
        }
        if (m_TimeX == TIME_ENDLESS) {
            SET_VIB_X();
        }
    }
    if (m_TimeY != TIME_ENDLESS && m_TimeX != TIME_ENDLESS) {
        kill();
    }
}

void esp24::Trans() {
}
