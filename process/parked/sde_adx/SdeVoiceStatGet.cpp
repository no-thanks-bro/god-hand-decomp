/* 61.80%, first draft, tried once. Difference: [calls] +SdeChannelFree +SdeVoiceClear */
#include "sde_iss.h"
#include "sde_system.h"

void SdeVoiceStatGet() {
    SDE_VOICE *voice = Sde_voice;
    SDE_VOICE_STAT *stat = Sde_voice_stat;
    int i;

    for (i = 0; i < SDE_VOICE_HARD; i++, voice++, stat++) {
        if (voice->m_BeFlag && stat->m_SndId == voice->m_SndId) {
            if (stat->m_Stat & SDE_VOICE_STAT::STAT_WAIT) {
                if (!(voice->m_BeFlag & SDE_VOICE::BE_WAIT)) {
                    voice->m_BeFlag |= SDE_VOICE::BE_WAIT;
                }
            } else {
                if (voice->m_BeFlag & SDE_VOICE::BE_WAIT) {
                    voice->m_BeFlag &= ~SDE_VOICE::BE_WAIT;
                }
                if (stat->m_Stat & SDE_VOICE_STAT::STAT_PLAY) {
                    if (!(voice->m_BeFlag & SDE_VOICE::BE_PLAY)) {
                        voice->m_BeFlag |= SDE_VOICE::BE_PLAY;
                    }
                    if (stat->m_Stat & SDE_VOICE_STAT::STAT_END) {
                        SdeChannelFree(voice);
                        SdeVoiceClear(voice);
                    } else {
                        voice->m_FrameCnt++;
                    }
                } else if (stat->m_Stat & SDE_VOICE_STAT::STAT_STOP) {
                    SdeChannelFree(voice);
                    SdeVoiceClear(voice);
                }
            }
        }
    }
    for (; i < SDE_VOICE_MAX; i++) {
        voice = &Sde_voice[i];
        if (voice->m_BeFlag) {
            if (!(voice->m_BeFlag & SDE_VOICE::BE_PLAY)) {
                voice->m_BeFlag |= SDE_VOICE::BE_PLAY;
            }
            voice->m_FrameCnt++;
        }
    }
}
