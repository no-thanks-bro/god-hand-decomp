#include "esp35.h"
#include "cCamera.h"
#include "include_asm.h"
#include "math.h"

INCLUDE_ASM(setup__5esp35P12tagEFF_PARAM);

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

INCLUDE_ASM(__tf5esp35);

INCLUDE_ASM(_$_5esp35);
