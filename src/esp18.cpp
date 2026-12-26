#include "esp18.h"
#include "capVu0.h"
#include "dbEffErr.h"
#include "include_asm.h"
#include "turn.h"

int esp18::setup(tagEFF_PARAM *pParam) {
    m_ShiftMaxS = m_pEst->m_ParamF[0] * 0.01f;
    m_ShiftMaxT = m_pEst->m_ParamF[1] * 0.01f;
    m_ZoomMax = m_pEst->m_ParamF[2] * 0.01f;
    m_SpeedS = m_pEst->m_ParamF[3] * 0.1f;
    m_SpeedT = m_pEst->m_ParamF[4] * 0.1f;
    m_ZoomSpeed = m_pEst->m_ParamF[5] * 0.1f;
    m_AlphaType = m_pEst->m_ParamB[0];
    m_Alpha = m_pEst->m_ParamB[1];
    m_DrawType = m_pEst->m_ParamB[2];
    if (m_AlphaType >= ALPHA_TYPE_NUM) {
        printEffErr(this, "ESP_ID[%d] : c0[%d] invalid.", m_AlphaType);
    }
    m_ShiftS = m_ShiftMaxS;
    m_ShiftT = m_ShiftMaxT;
    m_Zoom = m_ZoomMax;
    return 1;
}

void esp18::update() {
    espBase::update();
    if (m_SpeedS != 0.0f) {
        m_ShiftS = m_ShiftMaxS * capVu0Sin(m_AngS);
        m_AngS += m_SpeedS;
        m_AngS = Adjust_theta(m_AngS);
    }
    if (m_SpeedT != 0.0f) {
        m_ShiftT = m_ShiftMaxT * capVu0Cos(m_AngT);
        m_AngT += m_SpeedT;
        m_AngT = Adjust_theta(m_AngT);
    }
    if (m_ZoomSpeed != 0.0f) {
        m_Zoom = m_ZoomMax * capVu0Cos(m_ZoomAng);
        m_ZoomAng += m_ZoomSpeed;
        m_ZoomAng = Adjust_theta(m_ZoomAng);
    }
}

INCLUDE_ASM(Trans__5esp18);
