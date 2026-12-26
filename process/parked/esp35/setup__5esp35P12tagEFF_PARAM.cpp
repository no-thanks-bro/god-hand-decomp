/* 93%: only the start differs: the load of m_RandSeed moves in front of the load of m_ParamB[0]. All 74 instructions match when the helper of
   process/leads/asm_abs.md stands in place of both fabsf. Nothing else does it: all orders of the four assignments, locals, inline functions with references,
   fpuAbs of fpu.h (96%: one `nop` too many and the loads), tools/permute.py. */
#include "esp35.h"
#include "cCamera.h"
#include "math.h"
#include "rnd.h"

int esp35::setup(tagEFF_PARAM *pParam) {
    m_Range = fabsf(m_pEst->m_ParamF[0]);
    m_FadeLength = fabsf(m_pEst->m_ParamF[1]);
    m_IsAroundTarget = (u8)m_pEst->m_ParamB[0];
    m_Seed = m_RandSeed;
    cVec center;
    if (m_IsAroundTarget) {
        center = CamWork()->m_Target;
    } else {
        center = CamWork()->m_Pos;
    }
    f32 x = frand(&m_Seed, -m_Range, m_Range);
    f32 y = frand(&m_Seed, -m_Range, m_Range);
    f32 z = frand(&m_Seed, -m_Range, m_Range);
    center.x += x;
    center.y += y;
    center.z += z;
    cVec pos = center;
    setWorldTranslation(pos);
    return 1;
}
