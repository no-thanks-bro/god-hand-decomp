/* 94.03%, 351 of 352 instructions. Only the second loop (over way) is open: the game moves the 0.0f of the comparison with m_MaxLength out of
   the loop ($f20, 0.1f in $f22) and calculates the address of pull for the call each time; here the address is moved out ($s2) and 0.0f stays in.
   Excluded: `if (m_MaxLength)`, && in one condition, locals for the quotient and for the products, pull.v and &pull.x as arguments, pull declared later.
   Next idea: loops.py for the two candidates; one more or one less use of the address of pull. */
void esp31::update() {
    f32 rate = 1.0f;
    espStrip::update();
    m_SwingAng += m_SwingSpeed;
    m_SwingAng = Adjust_theta(m_SwingAng);
    cMatrix mtx;
    cVec rot;
    rot.y = m_AngY;
    rot.z = m_AngZ;
    rot.x = 0.0f;
    scaleSpeed(rot);
    MtxInitRotVec(mtx, rot, 4);
    static cVec s_Swing;
    s_Swing.x = m_SwingSize * capVu0Sin(m_SwingAng);
    s_Swing.z = m_SwingSize * capVu0Cos(m_SwingAng * 1.3f);
    s_Swing.y = 0.0f;
    s_Swing *= mtx;
    cVec force = m_Force;
    scaleSpeed(force);
    force *= mtx;
    for (int i = m_PointNum - 1; i > 0; i--) {
        cVec pull = m_pPoint[i - 1] - m_pPoint[i];
        sceVu0ScaleVector(pull, (const cVec &)pull, m_Spring);
        m_pSpeed[i] += pull;
    }
    for (int i = 0; i < m_PointNum - 1; i++) {
        cVec way = m_pPoint[i + 1] - m_pPoint[i];
        cVec pull;
        if (m_MaxLength != 0.0f) {
            f32 length = way.magnitude();
            if (length > m_MaxLength) {
                way *= m_MaxLength / length;
                m_pPoint[i + 1] = m_pPoint[i] + way;
                way = m_pPoint[i + 1] - m_pPoint[i];
                m_pSpeed[i + 1] -= way * m_Spring * 0.1f;
            }
        }
        sceVu0ScaleVector(pull, (const cVec &)way, m_Spring);
        m_pSpeed[i] += pull;
    }
    for (int i = 1; i < m_PointNum; i++) {
        if (m_pEst->m_ParamB[11] && i < m_SwingEnd) {
            m_pPoint[i] += s_Swing * rate;
            rate *= 0.97f;
        }
        m_pSpeed[i] += force;
        sceVu0ScaleVector(m_pSpeed[i], (const cVec &)m_pSpeed[i], m_SpeedKeep);
        m_pPoint[i] += m_pSpeed[i];
    }
    m_pPoint[0] = getWorldTranslation();
}
