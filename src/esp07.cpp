#include "esp07.h"
#include "cCamera.h"
#include "display.h"
#include "include_asm.h"

extern bool s_IsReady; /* the place on the screen is known */

esp07::esp07() {}

int esp07::setup(tagEFF_PARAM *pParam) {
    m_Flag &= ~FLAG_DEPTH;
    m_ZoomMax = m_pEst->m_ParamF[2] * 0.01f;
    m_ZoomSpeed = m_pEst->m_ParamF[5] * 0.1f;
    m_Zoom = m_ZoomMax;
    m_Distance = m_pEst->m_ParamF[0] * 1000.0f;
    field_0x2d0 = m_pEst->m_ParamF[1];
    field_0x2cc = m_pEst->m_ParamI[0];
    m_Num = (u8)m_pEst->m_ParamI[1] + 1;
    s_IsReady = false;
    return 1;
}

void esp07::update() {
    espBase::update();
    cVec pos = getWorldTranslation();
    cVec screen = CamWork()->getScreenPos(pos);
    s_IsReady = true;
    if (screen.x <= 0.0f) {
        screen.x = 1.0f;
    }
    if (screen.x >= DISPLAY_W) {
        screen.x = DISPLAY_W - 1;
    }
    if (screen.y <= 0.0f) {
        screen.y = 1.0f;
    }
    if (screen.y >= DISPLAY_H) {
        screen.y = DISPLAY_H - 1;
    }
    m_CenterX = screen.x;
    m_CenterY = screen.y;
}

INCLUDE_ASM(Trans__5esp07);

f32 esp07::getNearRate() {
    cVec pos = getWorldTranslation();
    cVec camera = CamWork()->m_Pos;
    if (m_Distance != 0.0f) {
        pos.x -= camera.x;
        pos.y -= camera.y;
        pos.z -= camera.z;
        pos *= 1000.0f;
        f32 rate = capVu0Length(pos) / m_Distance;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        return 1.0f - rate;
    }
    return 1.0f;
}
