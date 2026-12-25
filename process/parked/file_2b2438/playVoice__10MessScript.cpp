/* 80.00%, 29 of 30 instructions. Stuck: the last number of the queue comes from a register ($v1 = 0), and `obj = NULL` stands in front of the saved registers.
   Tried: int and u32 as counter. Next: a function that takes the new number (moves the queue up, puts it at the end), with the 0 as its argument. */
void MessScript::playVoice() {
    cObj *obj = NULL;
    if (field_0x70 == 0) {
        obj = m_pObj;
    }
    playSe(m_VoiceId, 0, obj);
    for (u32 i = 0; i < VOICE_NUM - 1; i++) {
        m_VoiceQueue[i] = m_VoiceQueue[i + 1];
    }
    m_VoiceQueue[VOICE_NUM - 1] = 0;
    m_Flag &= ~FLAG_SPEAK;
}
