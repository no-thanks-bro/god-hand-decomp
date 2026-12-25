/* 75.38%: ours 62, original 65  [flow] +b x2 -beql x2; 12 blocks, the original 12. First version, only one or two forms tried. */
void SdeStrVoiceSet(SDE_STR_WORK *work, unsigned short type) {
    for (int i = 0; i < SDE_VOICE_HARD; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag && (voice->m_Kind & SDE_KIND_STR) && voice->m_OwnerId == work->m_SndId) {
            short trk = voice->m_OwnerTrk;

            switch (type) {
            case SDE_STR_WORK::SET_VOL:
                voice->m_ReqSteVol = work->m_OutSteVol[trk / 2];
                voice->m_ReqSrdVol = work->m_OutSrdVol[trk / 2];
                voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
                break;
            case SDE_STR_WORK::SET_PAN:
                voice->m_ReqPan = work->m_StePan[trk % 2];
                voice->m_SetFlag |= SDE_VOICE::SET_PAN | SDE_VOICE::SET_OUT;
                break;
            }
        }
    }
}
