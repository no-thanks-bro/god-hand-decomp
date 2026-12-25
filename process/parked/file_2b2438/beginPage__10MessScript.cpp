/* 82.61%, 45 of 46 instructions. Stuck: the game reads m_pObj once more in front of `field_0x88 = 0xFFFF` and does not use it.
   Tried: a value first or an if / else for data. Next: two equal arms of `if (m_pObj != NULL)`, which are joined after the registers are given. */
void MessScript::beginPage() {
    u32 *data;
    if (m_pObj == NULL) {
        data = NULL;
    } else {
        data = SearchData(m_pObj->m_pData, "SES", 0);
    }
    if (data != m_pVoiceData) {
        if (m_pVoiceData != NULL) {
            Snd.SeDataDelete(m_VoiceId);
        }
        if (data != NULL) {
            m_VoiceId = Snd.SeDataLoad(data);
        }
        m_pVoiceData = data;
    }
    field_0x88 = 0xFFFF;
    m_Page++;
    m_PageTime = m_ScriptTime;
    m_pPage = m_pScript;
}
