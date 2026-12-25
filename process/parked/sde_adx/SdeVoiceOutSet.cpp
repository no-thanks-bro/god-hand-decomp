/* 77.08%, first draft, tried once. Difference: [flow] +bnez -bnel; 6 blocks, the original 6 */
#include "sde_iss.h"
#include "sde_system.h"

void SdeVoiceOutSet() {
    SDE_VOICE *voice = Sde_voice;
    SDE_VOICE_OUT *out = Sde_voice_out;

    for (int i = 0; i < SDE_VOICE_HARD; i++, voice++, out++) {
        if (voice->m_BeFlag == 0) {
            out->m_BeFlag = 0;
            out->m_SndId = 0;
            out->field_0x08 = 0;
        } else {
            out->m_BeFlag = voice->m_BeFlag;
            out->m_Type = voice->m_Type;
            out->m_Kind = voice->m_Kind;
            out->m_SndId = voice->m_SndId;
            out->field_0x08 = voice->field_0x14;
            out->m_BlkNo = voice->m_BlkNo;
            out->m_ReqNo = voice->m_ReqNo;
            out->field_0x10 = voice->field_0x20;
            out->field_0x12 = voice->field_0x18;
            out->field_0x14 = voice->field_0x1a;
            out->m_Flag = voice->m_Flag;
            out->m_Pitch = voice->m_OutPitch;
            out->m_VolL = voice->m_OutVolL;
            out->m_VolR = voice->m_OutVolR;
        }
    }
}
