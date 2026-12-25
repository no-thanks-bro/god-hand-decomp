/* 63%: waits for the decision on `cvt.w.s; cvt.s.w` (process/leads/asm_trunc.md). */
void MESH::scrollTexture(f32 step) {
    if (m_Flag2 & NO_SCROLL) {
        return;
    }
    f32 u = F16toF32(m_pInfo->m_ScrollU) * step;
    f32 v = F16toF32(m_pInfo->m_ScrollV) * step;
    m_ScrollU += u;
    m_ScrollV += v;
    m_ScrollU -= (f32)(int)m_ScrollU;
    m_ScrollV -= (f32)(int)m_ScrollV;
}
