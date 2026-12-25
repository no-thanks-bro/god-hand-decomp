/* 35.00%, first draft, tried once. Difference: [flow] +beql +b -bnel -bnez; 10 blocks, the original 9 */
#include "sde_iss.h"
#include "sde_system.h"

void SdeIssReqStop(SDE_ISS_REQ *req) {
    for (SDE_VOICE *voice = Sde_voice; voice < &Sde_voice[SDE_VOICE_MAX]; voice++) {
        if (voice->m_BeFlag && (voice->m_Kind & req->m_Kind)) {
            if (req->m_SndId == 0 || voice->m_SndId == req->m_SndId) {
                SdeVoiceFadeOut(voice, req->m_Time);
                if (req->m_SndId) {
                    break;
                }
            }
        }
    }
}
