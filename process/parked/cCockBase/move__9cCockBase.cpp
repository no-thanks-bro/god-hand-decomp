/* 0x13c630. The control flow and the members are right. Waits for cVec: its constructor without arguments has to be inline (sqc2 $vf0; part A1);
   as a call it keeps two more registers and changes everything behind the slide counter. 0x2e1468 has no name yet: ESHermite for x, y, z of two vectors, writes the
   result into its first argument and returns a copy of it (thrown away here); the last two arguments are not read. */
#include "cCockBase.h"
#include "vec.h"

cVec ESHermiteVec(cVec &dst, const cVec &from, const cVec &to, f32 t, f32 a, f32 b); /* GUESS: the name */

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
    cVec from(0.0f, 0.0f, 0.0f);
    cVec to(m_SlideEndX - m_SlideStartX, m_SlideEndY - m_SlideStartY, 0.0f);
    cVec offset;
    ESHermiteVec(offset, from, to, (f32)m_SlideCount / (f32)m_SlideFrames, 0.0f, 0.0f);
    m_OffsetX = offset.x;
    m_OffsetY = offset.y;
}
