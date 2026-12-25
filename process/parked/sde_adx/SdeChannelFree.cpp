/* 66.67%, first draft, tried once. Difference: [order] same operations, other order at 4 places */
#include "sde_iss.h"
#include "sde_system.h"

void SdeChannelFree(SDE_VOICE *voice) {
    SDE_CHANNEL *ch = voice->m_pChannel;

    if (ch) {
        ch->m_pVoice = 0;
        ch->m_BeFlag = 0;
        ch->m_SndId = 0;
        ch->field_0x14 = 0;
    }
}
