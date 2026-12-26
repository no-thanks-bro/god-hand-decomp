/* 99.4%: one place: "sw MovieId" stands behind "addiu $a0, $zero, 5" (MovieWait), ours in front of it.
   Excluded: the order of the statements behind Start, a local for the number, a reference, types, 5 minutes of permute.py. */
bool cSubScr::moveMovie() {
    switch (m_SubStep) {
    case 0: {
        int no = m_Bonus.m_MovieNo + 2;
        KeyStop();
        Snd.BattleBgmAllPause(1.0f);
        bitOnTop(&Sys.m_StopFlag2, 5);
        bitOnTop(&Sys.m_StopFlag2, 6);
        bitOnTop(&Sys.m_StopFlag2, 1);
        bitOnTop(&Sys.m_StopFlag2, 0);
        bitOnTop(&Sys.m_StopFlag2, 10);
        bitOnTop(&Sys.m_StopFlag2, 2);
        bitOnTop(&Sys.m_StopFlag2, 3);
        bitOnTop(&Sys.m_StopFlag2, 4);
        bitOnTop(Sys.m_StopFlag, 0);
        bitOnTop(Sys.m_StopFlag, 1);
        bitOnTop(Sys.m_StopFlag, 2);
        bitOnTop(Sys.m_StopFlag, 3);
        bitOnTop(Sys.m_StopFlag, 12);
        bitOnTop(Sys.m_StopFlag, 13);
        MovieId = Movie.Start(no, false);
        MovieWait = 5;
        bitOnTop(&Sys.m_StopFlag2, 6);
        m_SubStep++;
    }
    case 1:
        if (--MovieWait > 0) {
            return false;
        }
        Movie.PauseOff(MovieId);
        m_SubStep++;
    case 2:
        if (Movie.GetStatus(MovieId) != cMovie::STATUS_NONE) {
            return false;
        }
        Movie.Stop(MovieId);
        Snd.BattleBgmAllPauseOff(20.0f);
        bitOffTop(&Sys.m_StopFlag2, 5);
        bitOffTop(&Sys.m_StopFlag2, 6);
        bitOffTop(&Sys.m_StopFlag2, 1);
        bitOffTop(&Sys.m_StopFlag2, 0);
        bitOffTop(&Sys.m_StopFlag2, 10);
        bitOffTop(&Sys.m_StopFlag2, 2);
        bitOffTop(&Sys.m_StopFlag2, 3);
        bitOffTop(&Sys.m_StopFlag2, 4);
        bitOffTop(Sys.m_StopFlag, 0);
        bitOffTop(Sys.m_StopFlag, 1);
        bitOffTop(Sys.m_StopFlag, 2);
        bitOffTop(Sys.m_StopFlag, 3);
        bitOffTop(Sys.m_StopFlag, 12);
        bitOffTop(Sys.m_StopFlag, 13);
        bitOffTop(Sys.m_StopFlag, 6);
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 0);
        m_SubStep = 0;
        break;
    }
    return true;
}
