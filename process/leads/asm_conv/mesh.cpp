#include "mesh.h"
#include "fpu.h"
#include "motion_math.h"

void MESH::scrollTexture(f32 step) {
    if (m_Flag2 & NO_SCROLL) {
        return;
    }
    f32 u = F16toF32(m_pInfo->m_ScrollU) * step;
    f32 v = F16toF32(m_pInfo->m_ScrollV) * step;
    m_ScrollU += u;
    m_ScrollV += v;
    m_ScrollU -= fpuTruncate(m_ScrollU);
    m_ScrollV -= fpuTruncate(m_ScrollV);
}
