/* without -mvu0-use-vf0-vf15 this text matches, with it 91.7%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cR301CannonGame::ChkCannonBallReflect() {
    pl00 *pl = (pl00 *)Getplayer();
    if (!pl) {
        return;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_KICK) && !m_pBall[i]->IsFlag(cR301CannonBall::BIT_LEG)) {
            cVec pos;
            m_pBall[i]->GetPos(pos);
            if (getLengthXZ(pos - *pl->m_pPos) <= 2.0f) {
                u8 kicks[] = {1, 2, 3, 0}; /* for each cannon */
                pl->SetCannonReflect(kicks[m_pBall[i]->m_Cannon]);
                bitOn(m_pBall[i]->m_Flag, cR301CannonBall::BIT_LEG);
                break;
            }
        }
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_LEG) && !m_pBall[i]->IsFlag(cR301CannonBall::BIT_REFLECT)) {
            cVec pos;
            m_pBall[i]->GetPos(pos);
            if (getLengthXZ(pos - *pl->m_pPos) <= 1.5f) {
                m_pBall[i]->SetReflect();
                break;
            }
        }
    }
}
