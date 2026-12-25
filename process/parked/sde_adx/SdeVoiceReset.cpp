/* 82.35%, first draft, tried once. Difference: [flow] +b; 12 blocks, the original 11 */
#include "sde_iss.h"
#include "sde_system.h"

void SdeVoiceReset(unsigned char kind, unsigned short type) {
    for (SDE_VOICE *voice = Sde_voice; voice < &Sde_voice[SDE_VOICE_MAX]; voice++) {
        if (voice->m_BeFlag && (voice->m_Kind & kind)) {
            switch (type) {
            case SDE_RESET_VOL:
                voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
                break;
            case SDE_RESET_PAN:
                voice->m_SetFlag |= SDE_VOICE::SET_PAN | SDE_VOICE::SET_OUT;
                break;
            }
        }
    }
}
