/* 90.91%, first draft, tried once. Difference: [flow] +b -bnez; 8 blocks, the original 8 */
#include "sde_iss.h"
#include "sde_system.h"

SDE_CHANNEL *func_0037D0A8(int id) {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && !(ch->m_Kind & SDE_KIND_ISS) && ch->field_0x14 == id) {
            return ch;
        }
    }
    return 0;
}
