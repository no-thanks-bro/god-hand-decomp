/* 55.56%: ours 36, original 36  [order] same operations, other order at 28 places, also other registers. First version, only one or two forms tried. */
void SdeSsqNoteMain(SDE_SSQ_WORK *work) {
    SDE_SSQ_NOTE *note = work->m_Note;

    for (int i = 0; i < SDE_SSQ_WORK::NOTE_MAX; i++, note++) {
        if (note->m_BeFlag && !(note->m_BeFlag & SDE_SSQ_NOTE::BE_PLAY)) {
            if (note->m_Delay == 0) {
                note->m_BeFlag |= SDE_SSQ_NOTE::BE_PLAY;
                SdeSsqNotePlay(work, note);
            } else {
                note->m_Delay--;
            }
        }
    }
}
