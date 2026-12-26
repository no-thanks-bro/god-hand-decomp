#include "cCockBase.h"
#include "vec.h"

cVec ESHermiteVec(cVec &dst, const cVec &from, const cVec &to, f32 t, f32 a, f32 b); /* GUESS: the name */

void cCockBase::systemInit() {
    m_SlideStartX = 0.0f;
    m_SlideStartY = 0.0f;
    m_SlideEndX = 0.0f;
    m_SlideEndY = 0.0f;
    m_OffsetX = 0.0f;
    m_OffsetY = 0.0f;
    field_0x68 = 0.0f;
    field_0x6c = 0.0f;
    m_SlideFrames = 0;
    m_SlideCount = 0;
    m_IsStop = 0;
    m_IsSlide = 0;
    m_IsSlideOut = 0;
    field_0x77 = 0;
    field_0x78 = 0;
    m_State = 0;
    field_0x7a = 0;
    field_0x7b = 0;
    field_0x7c = 0;
}

void cCockBase::roomInit() {
    m_IsStop = 0;
    m_State = 0;
    field_0x7a = 0;
    field_0x7b = 0;
    field_0x7c = 0;
}

void cCockBase::move() {
    if (m_IsStop || !m_IsSlide) {
        return;
    }
    if (m_IsSlideOut) {
        m_SlideCount++;
        if (m_SlideCount > m_SlideFrames) {
            m_SlideCount = m_SlideFrames;
            m_IsSlide = 0;
        }
    } else {
        m_SlideCount--;
        if (m_SlideCount < 0) {
            m_SlideCount = 0;
            m_IsSlide = 0;
        }
    }
    f32 t = (f32)m_SlideCount / (f32)m_SlideFrames;
    cVec from(0.0f, 0.0f, 0.0f);
    cVec to(m_SlideEndX - m_SlideStartX, m_SlideEndY - m_SlideStartY, 0.0f);
    cVec offset;
    ESHermiteVec(offset, from, to, t, 0.0f, 0.0f);
    m_OffsetX = offset.x;
    m_OffsetY = offset.y;
}

void cCockBase::trans() {
}
