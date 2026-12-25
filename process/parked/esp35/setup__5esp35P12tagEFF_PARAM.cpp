/* 93%: only the start differs. The load of m_RandSeed is moved in front of the load of m_pEst (ours), the game loads it behind the store of m_FadeLength.
   Tried: m_Seed first (89%), m_IsAroundTarget first (93%, this text), a local for m_pEst (89%). Next idea: an inline function for the seed. */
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
