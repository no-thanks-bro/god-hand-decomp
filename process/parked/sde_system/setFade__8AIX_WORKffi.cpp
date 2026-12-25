/* 93.65%: one mov.s short. In the arm for one track the original copies time into $f0 in front of the shared stores ("mov.s $f0, $f13").
   Excluded: ?: (41%), an inline function for the time (the same 93.65%), a store of m_FadeTime in each arm. Next: a parameter or local of its own for the second arm. */
void AIX_WORK::setFade(float vol, float time, int trk) {
    if (m_Handle == 0) {
        return;
    }
    if (trk == cAdx::CH_ALL) {
        for (int i = 0; i < m_TrkNum; i++) {
            float frame;
            if (time == 0.0f) {
                if (vol <= m_FadeEnd[i]) {
                    frame = m_DownTime;
                } else {
                    frame = m_UpTime;
                }
            } else {
                frame = time;
            }
            m_FadeTime[i] = frame;
            m_FadeEnd[i] = vol;
        }
        return;
    }
    float frame;
    if (time == 0.0f) {
        if (vol <= m_FadeEnd[trk]) {
            frame = m_DownTime;
        } else {
            frame = m_UpTime;
        }
    } else {
        frame = time;
    }
    m_FadeTime[trk] = frame;
    m_FadeEnd[trk] = vol;
}
