/* 85.71%, first draft, tried once. Difference: [flow] +b -bnez; 3 blocks, the original 3 */
#include "sde_iss.h"
#include "sde_system.h"

void SdeVoiceCalcPitch(SDE_VOICE *voice) {
    voice->m_OutPitch = voice->m_PitchRnd + voice->m_PitchAdd;
    if (!(voice->m_Kind & SDE_KIND_ISS)) {
        voice->m_OutPitch += voice->m_ReqPitch;
    }
}
