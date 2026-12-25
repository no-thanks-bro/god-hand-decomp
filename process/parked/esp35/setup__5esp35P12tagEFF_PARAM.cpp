/* 93%: only the start differs. The load of m_RandSeed is moved in front of the load of m_ParamF[0] (ours), the game loads it behind the store of m_FadeLength.
   Tried: all orders of the four assignments (85 to 93%), locals for the seed, the flag or m_pEst, inline functions with references (89 to 93%), an own fabsf (77%), tools/permute.py for 5 minutes (nothing better).
   A `do { } while (0)` around the first two assignments stops the move (96%, one nop and the order of the last two loads are left): so something in the game
   ends the stretch in which the compiler reorders, behind the store of m_FadeLength. Next idea: which natural form does that, a macro for the parameters? */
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
