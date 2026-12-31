#include "esp35.h"
#include "cCamera.h"
#include "fpu.h"
#include "math.h"
#include "rnd.h"

int esp35::setup(tagEFF_PARAM *pParam) {
    m_Range = fpuAbs(m_pEst->m_ParamF[0]);
    m_FadeLength = fpuAbs(m_pEst->m_ParamF[1]);
    m_IsAroundTarget = (u8)m_pEst->m_ParamB[0];
    m_Seed = m_RandSeed;
    cVec center;
    if (m_IsAroundTarget) {
        center = CamWork()->m_Target;
    } else {
        center = CamWork()->m_Pos;
    }
    f32 x = frand(-m_Range, m_Range, &m_Seed);
    f32 y = frand(-m_Range, m_Range, &m_Seed);
    f32 z = frand(-m_Range, m_Range, &m_Seed);
    center.x += x;
    center.y += y;
    center.z += z;
    cVec pos = center;
    setWorldTranslation(pos);
    return 1;
}

void esp35::update() {
    cVec camera;
    camera = CamWork()->m_Pos;
    cVec pos = getWorldTranslation();
    if (pos.x < camera.x - m_Range) {
        pos.x = camera.x + m_Range;
    } else if (pos.x > camera.x + m_Range) {
        pos.x = camera.x - m_Range;
    }
    if (pos.y < camera.y - m_Range) {
        pos.y = camera.y + m_Range;
    } else if (pos.y > camera.y + m_Range) {
        pos.y = camera.y - m_Range;
    }
    if (pos.z < camera.z - m_Range) {
        pos.z = camera.z + m_Range;
    } else if (pos.z > camera.z + m_Range) {
        pos.z = camera.z - m_Range;
    }
    cVec next = pos;
    setWorldTranslation(next);
    espBase::update();
}

void esp35::Trans() {
    f32 range = m_Range;
    f32 fadeStart = range - m_FadeLength;
    f32 alpha = m_Color.a;
    cVec camera;
    camera = CamWork()->m_Pos;
    cVec pos = getWorldTranslation();
    f32 rate = 1.0f;
    f32 dist = fabsf(camera.x - pos.x);
    if (dist > fadeStart) {
        if (dist < range) {
            rate *= 1.0f - (dist - fadeStart) / m_FadeLength;
        } else {
            rate = 0.0f;
        }
    }
    dist = fabsf(camera.z - pos.z);
    if (dist > fadeStart) {
        if (dist < range) {
            rate *= 1.0f - (dist - fadeStart) / m_FadeLength;
        } else {
            rate = 0.0f;
        }
    }
    m_Color.a *= rate;
    espBase::Trans();
    m_Color.a = alpha;
}
