/* Drafts of the 9 functions of src/cEvent.cpp that are open.
   move: the bodies of the switch: table entries 8 bytes off
   moveFadeOut: registers of the masks of m_StopFlag; the word at Sys + 0x5e4 is loaded later in the game
   moveRelease: EventConfig is addressed twice (lui kept, full address made again): the flag is read through an inline function or a reference
   moveLoad: one instruction less, not looked at
   moveQuit: the game keeps two calls of quit(), ours joins them
   quit: like moveRelease: EventConfig addressed several times
   startLoadRel: the store of m_pRel stands in both arms of the test for the PC of the developer
   startLoadData: the text is loaded before getEventNo() is called
   releaseWork: the test of bit 8 is lbu, andi in the game
   Main cause: m_Flag of cEvent. Single tests come out right with a cast to u32 (lbu), two tests of one load and the clearing masks with int.
   Next: a member of type int, and a test function that takes the word as u32 where the game has lbu. */

void cEvent::move() {
    if (flagTest(m_Flag, FLAG_DEBUG_PLAY)) {
        movePlayMain();
    } else if (m_Flag & (1 << FLAG_PLAY)) {
        switch (m_State) {
        case STATE_FADE_OUT:
            if (!moveFadeOut()) {
                break;
            }
        case STATE_RELEASE:
            if (!moveRelease()) {
                break;
            }
        case STATE_LOAD:
            if (!moveLoad()) {
                break;
            }
        case STATE_PLAY:
            if (!movePlay()) {
                break;
            }
        case STATE_QUIT:
            moveQuit();
            break;
        }
    }
}

int cEvent::moveFadeOut() {
    switch (m_Step) {
    case 0:
        startFadeOut();
        m_Step++;
    case 1:
        if (isEndFadeOut()) {
            bitOn(Sys.m_StopFlag2, 25);
            HideModelMgr::g_Singleton.ResetHiddenModels();
            HideModelMgr::g_Singleton.ClearHiddenModelList();
            bitOn(Sys.m_StopFlag[0], 21);
            g_Sce->setOmSuspend(true);
            bitOff(Sys.m_StopFlag[0], 29);
            bitOff(Sys.m_StopFlag[0], 28);
            bitOff(Sys.m_StopFlag[0], 26);
            bitOn(Sys.m_Flag5e4[0], 24);
            Fade.start(0, 8, 0, 0xFF000000, 0xFF000000, 0);
            NowLoading->executeTask();
            setState(STATE_RELEASE);
            return 1;
        }
        break;
    }
    return 0;
}

int cEvent::moveRelease() {
    ((pl00 *)Getplayer())->reset();
    if (flagTest(EventConfig.m_Flag, cEventConfig::KEEP_ROOM)) {
        setState(STATE_LOAD);
        return 1;
    }
    switch (m_Step) {
    case 0:
        g_EmManage.ReleaseEmAll();
        m_Step++;
        break;
    case 6:
        if (flagTest(EventConfig.m_Flag, cEventConfig::KEEP_EM_DATA)) {
            setState(STATE_LOAD);
            return 1;
        }
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        m_Step++;
        break;
    case 8:
        g_EmdManager.clear();
        if (g_EmdManager.m_pHolder) {
            int i = g_EmdManager.m_Num;
            while (i--) {
                g_EmdManager.m_pHolder[i].systemInit();
            }
        }
        setState(STATE_LOAD);
        return 1;
    }
    return 0;
}

int cEvent::moveLoad() {
    switch (m_Step) {
    case 0:
        for (s16 i = 0; i < 0x34; i++) {
            func_002CBC58(&Snd, i, 0);
        }
        startLoadRel();
        if (m_pBgmInitFunc) {
            m_pBgmInitFunc();
            m_pBgmInitFunc = 0;
        } else {
            Snd.BgmEvDataInit(getEventNo());
        }
        m_Step++;
    case 1:
        if (!isEndLoadRel()) {
            return 0;
        }
        if (!m_pRel) {
            setState(STATE_QUIT);
            return 0;
        }
        linkRel();
        clearSystem(m_EventNo);
        m_Step++;
    case 2:
        startLoadData();
        m_Step++;
    case 3:
        if (flagTest(m_Flag, FLAG_DATA)) {
            if (!Snd.BgmEvDataCheck()) {
                break;
            }
            Snd.BgmEvCutSet(-1);
        }
        m_Step++;
    case 4:
        if (!isEndLoadData()) {
            return 0;
        }
        if (!flagTest(m_Flag, FLAG_DATA)) {
            setState(STATE_QUIT);
            return 0;
        }
        if (!Snd.BgmEvCutCheck(-1)) {
            return 0;
        }
        setData();
        startCreateWork();
        m_Step++;
        if (m_Flag & (1 << FLAG_NO_MEMORY)) {
            setState(STATE_QUIT);
            return 0;
        }
    case 5:
        if (!isEndCreateWork()) {
            break;
        }
        if (!EventActor.isEndNormal()) {
            func_002D1E18(&Snd, (eBgmPt)1, (eBgmReqNo)-1);
            setState(STATE_QUIT);
            return 0;
        }
        m_Flag |= 1 << FLAG_CREATED;
        if (!flagTest(m_Flag, FLAG_WAIT_START)) {
            NowLoading->exitTask();
            setState(STATE_PLAY);
            return 1;
        }
        m_Step++;
    case 6:
        if (flagTest(m_Flag, FLAG_START)) {
            setState(STATE_PLAY);
            NowLoading->exitTask();
            return 1;
        }
        break;
    }
    return 0;
}

void cEvent::moveQuit() {
    if (!flagTest(m_Flag, FLAG_REL_LINKED) || !flagTest(m_Flag, FLAG_DATA)) {
        quit();
    } else {
        switch (m_Step) {
        case 0:
            if (!flagTest(EventConfig.m_Flag, cEventConfig::QUIT_KEEP_FADE)) {
                Fade.start(0, 8, 0, 0xFF000000, 0xFF000000, 0);
                Set_bg_mode(1, 0, 0, 0);
                NowLoading->executeTask();
            }
            startReleaseObj();
            m_Step++;
            break;
        case 8:
            if (isEndReleaseObj()) {
                quit();
            }
            break;
        default:
            m_Step++;
            break;
        }
    }
}

void cEvent::quit() {
    releaseWork();
    if (m_pData) {
        cHeap::owner(m_pData)->free(m_pData);
    }
    bitOff(CoreSave.m_pSave->m_Flag, 30);
    pl00 *pPl = (pl00 *)Getplayer();
    cObjBase *pJacket = GetJacket();
    pPl->m_ModelFlag &= ~0x8000;
    pPl->m_ModelFlag &= ~2;
    if (pJacket) {
        pJacket->m_ModelFlag &= ~0x8000;
        pJacket->m_ModelFlag &= ~2;
    }
    if (pPl->m_pHair) {
        pPl->m_pHair->m_ModelFlag &= ~0x8000;
        pPl->m_pHair->m_ModelFlag &= ~2;
    }
    g_Sce->moveObjPos(pPl, m_PlPos.x, m_PlPos.y, m_PlPos.z, m_PlAngY);
    bitOff(Sys.m_Flag5e4[0], 29);
    bitOn(Sys.m_StopFlag[0], 30);
    bitOff(Sys.m_StopFlag[0], 21);
    if (flagTest(m_Flag, FLAG_REL_LINKED)) {
        EventEnv.setQuitFadeIn();
        unlinkRel();
        if (m_pRel) {
            cHeap::owner(m_pRel)->free(m_pRel);
        }
        m_pRel = 0;
    }
    initWork();
    if (!flagTest(EventConfig.m_Flag, cEventConfig::QUIT_KEEP_FADE) && !flagTest(EventConfig.m_Flag, cEventConfig::QUIT_NO_ENEMY) &&
        !flagTest(EventConfig.m_Flag, cEventConfig::KEEP_ROOM)) {
        g_EmSet.setEmAll();
        Set_bg_mode(1, World_light_work.m_BgR, World_light_work.m_BgG, World_light_work.m_BgB);
        bitOff(Sys.m_StopFlag2, 25);
        Fade.start(0, 8, 0, 0xFF000000, 0, 15);
        Game.m_NoSubScrTime = 15;
    }
    if (flagTest(EventConfig.m_Flag, cEventConfig::KEEP_ROOM)) {
        bitOff(Sys.m_StopFlag2, 25);
    }
    if (!flagTest(EventConfig.m_Flag, cEventConfig::QUIT_KEEP_FADE)) {
        NowLoading->exitTask();
    }
}

void cEvent::startLoadRel() {
    if (!flagTest(m_Flag, FLAG_REL_LINKED)) {
        char path[128];
        getRelPath(path);
        m_pRel = 0;
        m_DvdId = Dvd.ReadAlloc(path, &m_pRel, *MemDefalutHeapPtr, DVD_ID_NONE, 0, 0, 0);
    }
}

void cEvent::startLoadData() {
    char path[32];
    sprintf(path, "/event/ev%02x.dat", getEventNo());
    m_pData = 0;
    m_DvdId = Dvd.ReadAlloc(path, (void **)&m_pData, *MemDefalutHeapPtr, DVD_ID_NONE, 0, 0, 0);
    if (m_pData) {
        m_Flag |= 1 << FLAG_DATA;
    }
}

void cEvent::releaseWork() {
    if (flagTest(m_Flag, FLAG_DATA)) {
        EventActor.releaseWork();
        EventActor.unsuspendAllObj();
        EventEnv.releaseWork();
    }
}
