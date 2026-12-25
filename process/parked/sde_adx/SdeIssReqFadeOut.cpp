/* 77.50%, first draft, tried once. Difference: [flow] +b x2 +beql -bnez x2; 11 blocks, the original 9 */
#include "sde_iss.h"
#include "sde_system.h"

void SdeIssReqFadeOut(SDE_ISS_REQ *req) {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && (ch->m_Kind & req->m_Kind)) {
            if (req->m_SndId == 0 || ch->m_SndId == req->m_SndId) {
                SdeVoiceFadeOut(ch->m_pVoice, req->m_Time);
                if (req->m_SndId) {
                    break;
                }
            }
        }
    }
}
