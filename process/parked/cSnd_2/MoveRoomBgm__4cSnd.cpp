/* without -mvu0-use-vf0-vf15 this text matches, with it 88.3%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cSnd::MoveRoomBgm() {
    cBgm *bgm;

    m_RoomBgmWait--;
    if (m_RoomBgmWait > 0) {
        return;
    }
    m_RoomBgmWait = -1;
    int no = GetRoomBgmNo(Sys.m_RoomNo);
    if (no != BGM_REQ_ROOM && no != m_RoomBgmNo) {
        for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
            f32 time = 30.0f;
            if (bgm->m_Step == cBgm::STEP_FADE_OUT || bgm->m_BgmNo == no) {
                continue;
            }
            if (Sys.getStage() == 8 && no != BGM_NO_HEAT && no != BGM_NO_EM_1 && bgm->m_BgmNo != BGM_NO_EM_2E && no != BGM_NO_EM_1B) {
                bgm->FadeOut(10.0f);
                continue;
            }
            if (checkFlag(bgm, cBgm::FLAG_SUSPEND) || bgm->isFadeOut()) {
                continue;
            }
            if (bgm->m_BgmNo == BGM_NO_EM_1 || bgm->m_BgmNo == BGM_NO_EM_2E) {
                bgm->FadeOut(30.0f);
                continue;
            }
            if (bgm->GetUser(3)) {
                time = 70.0f;
                m_ChangeWait = 50;
            } else if (bgm->GetUser(5)) {
                m_ChangeWait = 30;
                bgm->FadeOut(40.0f);
                continue;
            } else {
                m_ChangeWait = 0;
            }
            if (no == BGM_NO_HEAT || no == BGM_NO_EM_1 || bgm->m_BgmNo == BGM_NO_EM_2E || no == BGM_NO_EM_1B) {
                bgm->Suspend(cBgm::FLAG_SUSPEND_0, time);
            } else {
                bgm->FadeOut(time);
            }
        }
        m_ChangeWait--;
        if (m_ChangeWait <= 0) {
            int found = 0;
            m_ChangeWait = 0;
            m_RoomBgmNo = no;
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == m_RoomBgmNo && !bgm->GetUser(5)) {
                    if (bgm->m_Flag & cBgm::FLAG_SUSPEND) {
                        found = 1;
                        if (bgm->m_Flag & cBgm::FLAG_SUSPEND_1) {
                            bgm->Resume(0x400000, cBgm::FLAG_SUSPEND_1, 15.0f);
                        }
                        if (bgm->m_Flag & cBgm::FLAG_SUSPEND_0) {
                            bgm->Resume(0x200000, cBgm::FLAG_SUSPEND_0, 40.0f);
                        }
                    }
                }
            }
            if (!found) {
                bgm = GetFreeBgm();
                if (bgm) {
                    bgm->Start(0, m_RoomBgmNo, cBgm::KIND_EVENT, 0xFFFFFFFF, 0, 0);
                    bgm->setOutVol(0.0f, -1);
                    bgm->FadeIn(40.0f);
                }
            }
        }
    }
    if (Sys.m_RoomNo != 0) {
        if (!g_HeatSys.isHeatMode()) {
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == BGM_NO_HEAT && !bgm->isFadeOut()) {
                    bgm->FadeOut(60.0f);
                }
            }
        }
        if (GetEmBgmNo() == BGM_REQ_ROOM || (m_BgmState == BGM_STATE_1 && (Sys.m_RoomNo == 0x604 || Sys.m_RoomNo == 0x606))) {
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && !bgm->isFadeOut()) {
                    if (bgm->m_BgmNo == BGM_NO_EM_1 || bgm->m_BgmNo == BGM_NO_EM_2E || bgm->m_BgmNo == BGM_NO_EM_1B) {
                        bgm->FadeOut(20.0f);
                    }
                }
            }
        }
        if (m_BgmState != BGM_STATE_1 && (Sys.m_RoomNo == 0x604 || Sys.m_RoomNo == 0x606)) {
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && !bgm->isFadeOut() && bgm->m_BgmNo == BGM_NO_BATTLE) {
                    bgm->FadeOut(20.0f);
                }
            }
        }
    }
    if (m_SuspendFlag & SUSPEND_START) {
        for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
            if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == m_RoomBgmNo) {
                if (!checkFlag(bgm, cBgm::FLAG_SUSPEND_0) && !checkFlag(bgm, 0x20000)) {
                    bgm->Fade(0.2f, 10.0f);
                    bgm->m_Flag |= 0x20000;
                    bgm->ClearFlag(0x40000);
                }
            }
        }
    } else {
        for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
            if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == m_RoomBgmNo) {
                if (!checkFlag(bgm, cBgm::FLAG_SUSPEND_0) && !checkFlag(bgm, 0x40000)) {
                    bgm->Fade(1.0f, 10.0f);
                    bgm->m_Flag |= 0x40000;
                    bgm->ClearFlag(0x20000);
                }
            }
        }
    }
}
