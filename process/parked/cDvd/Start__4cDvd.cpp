/* without -mvu0-use-vf0-vf15 this text matches, with it 93.1%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cDvd::Start() {
    int i;
    int j;
    for (i = 0; i < REQUEST_NUM; i++) {
        if (!IsUsed(m_Request, i)) {
            for (j = i + 1; j < REQUEST_NUM; j++) {
                if (IsUsed(m_Request, j)) {
                    m_Request[i] = m_Request[j];
                    Clear(&m_Request[j]);
                    break;
                }
            }
            if (j == REQUEST_NUM) {
                break;
            }
        }
    }
    for (i = 0; i < REQUEST_NUM - 1 && IsUsed(m_Request, i); i++) {
        REQUEST *p = &m_Request[i];
        for (j = i + 1; j < REQUEST_NUM; j++) {
            if (IsUsed(m_Request, j) && p->priority < m_Request[j].priority) {
                p = &m_Request[j];
            }
        }
        if (&m_Request[i] != p) {
            REQUEST tmp = m_Request[i];
            m_Request[i] = *p;
            *p = tmp;
        }
    }
    if (m_Request[0].used) {
        m_pReading = m_Request;
        Open(m_Request);
        m_Step = STEP_READ;
    } else {
        m_Step = STEP_IDLE;
    }
}
