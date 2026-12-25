/* 40.00%, first draft, tried once. Difference: [order] same operations, other order at 4 places */
#include "sde_iss.h"
#include "sde_system.h"

void SdeVoiceClear(SDE_VOICE *voice) {
    voice->m_pChannel = 0;
    voice->m_BeFlag = 0;
    voice->m_SndId = 0;
    voice->field_0x14 = 0;
}
