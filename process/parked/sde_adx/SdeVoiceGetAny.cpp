/* 70.59%, first draft, tried once. Difference: [flow] +b; 6 blocks, the original 5 */
#include "sde_iss.h"
#include "sde_system.h"

SDE_VOICE *SdeVoiceGetAny(signed char ch) {
    for (SDE_VOICE *voice = Sde_voice; voice < &Sde_voice[SDE_VOICE_MAX]; voice++) {
        if (voice->m_BeFlag == 0) {
            return voice;
        }
    }
    return 0;
}
