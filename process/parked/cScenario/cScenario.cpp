/* Drafts of the 9 functions of src/cScenario.cpp that are open, with the score of try.py.
   move 92%: one instruction less; the game keeps bnel to a shared end after each of the four flag tests and loads pMoveFunc into $a0 in the second arm
   startSoftEvent 87%: one instruction more; address of Sys + 0x5e4 in the arms of the switch
   endSoftEvent 84%: order of the three words of Sys; the clears of m_Flag5e4 first gave the right base register
   execUpCut 90%: the number of the task is copied to $t1 once more in the game
   upCutTask 96%: one nop too many; the test of m_UpCutNoWait (xori 1, andi 1) comes out right with isUpCutWait()
   isMess 73%: the game has b to the end and the 0 behind it; ours turns the test round
   beginExtraGame 84%: order of the constants, the room number and the stores of cVec::set
   endKurohukuBattle 88%: registers of the two masks of g_CasinoWork (9 places)
   isOmBreak 58%: movn of 0 and 1 for the bit of m_OmStat, the 1 of the two early exits last. The form with || and one return 0 had 68%
   Forms used: 1 to 4 each. */

void cScenario::move() {
    checkPlayerDead(this);
    if (bitCk(Sys.m_Flag58c, 31) || bitCk(Sys.m_Flag5e4, 27) || flagTest(Sys.m_Flag584, 3) || bitCk(Sys.m_StopFlag, 16) ||
        bitCk(Sys.m_Flag58c, 32)) {
        return;
    }
    if (!bitTest(m_Task.m_StopFlag, STOP_PLAYER_DEAD)) {
        func_002C14F8(&g_SceAt);
        if (m_pRoom->pMoveFunc) {
            m_pRoom->pMoveFunc();
        }
        m_Task.move();
        checkSkip();
    } else {
        if (m_pRoom->pMoveFunc) {
            m_pRoom->pMoveFunc();
        }
        m_Task.move();
    }
}

void cScenario::startSoftEvent(eSoftEventType type) {
    if (++m_SoftEventNum > 1) {
        return;
    }
    m_SoftEventType = type;
    if (type == SOFT_EVENT_5) {
        HideModelMgr::g_Singleton.ResetHiddenModels();
        HideModelMgr::g_Singleton.ClearHiddenModelList();
    } else {
        bitOn(Sys.m_Flag5e4[0], 30);
        bitOn(Sys.m_Flag5e4[0], 6);
        KeyStop();
        bitOn(Sys.m_StopFlag[0], 22);
        bitOn(Sys.m_StopFlag[0], 20);
        bitOn(Sys.m_StopFlag2, 20);
        bitOn(Sys.m_StopFlag2, 25);
        func_00126770((pl00 *)Getplayer());
        switch (m_SoftEventType) {
        case SOFT_EVENT_0:
        case SOFT_EVENT_1:
        case SOFT_EVENT_3:
            bitOn(Sys.m_StopFlag[0], 18);
            bitOn(Sys.m_Flag5e4[0], 16);
            bitOn(Sys.m_Flag5e4[0], 26);
            HideModelMgr::g_Singleton.ResetHiddenModels();
            HideModelMgr::g_Singleton.ClearHiddenModelList();
            g_EmManage.setSuspend(true);
            setOmSuspend(true);
            func_002FA470(true);
            Getplayer()->setSuspend(true);
            bitOn(Sys.m_Flag5e4[0], 24);
            break;
        case SOFT_EVENT_2:
            bitOn(Sys.m_StopFlag[0], 18);
            bitOn(Sys.m_StopFlag[0], 31);
            bitOn(Sys.m_StopFlag[0], 30);
            bitOn(Sys.m_StopFlag[0], 29);
            bitOn(Sys.m_StopFlag[0], 28);
            bitOn(Sys.m_StopFlag[0], 27);
            bitOn(Sys.m_StopFlag[0], 26);
            bitOn(Sys.m_StopFlag[0], 23);
            break;
        case SOFT_EVENT_PLAY:
            bitOn(Sys.m_StopFlag[0], 30);
            bitOn(Sys.m_StopFlag[0], 31);
            bitOn(Sys.m_StopFlag[0], 29);
            bitOn(Sys.m_StopFlag[0], 28);
            bitOn(Sys.m_StopFlag[0], 26);
            bitOn(Sys.m_Flag5e4[0], 19);
            break;
        case SOFT_EVENT_5:
            break;
        }
    }
    m_Task.onStopMask(m_Task.m_TaskNo, STOP_SOFT_EVENT);
    bitOn(m_Task.m_StopFlag, STOP_SOFT_EVENT);
}

void cScenario::endSoftEvent() {
    if (m_SoftEventNum <= 0 || --m_SoftEventNum > 0) {
        return;
    }
    bitOff(Sys.m_Flag5e4[0], 30);
    bitOff(Sys.m_Flag5e4[0], 6);
    bitOff(Sys.m_Flag5e4[0], 16);
    bitOff(Sys.m_Flag5e4[0], 26);
    bitOff(Sys.m_Flag5e4[0], 24);
    bitOff(Sys.m_StopFlag[0], 25);
    bitOff(Sys.m_StopFlag[0], 22);
    bitOff(Sys.m_StopFlag[0], 20);
    bitOff(Sys.m_StopFlag[0], 18);
    bitOff(Sys.m_StopFlag[0], 31);
    bitOff(Sys.m_StopFlag[0], 30);
    bitOff(Sys.m_StopFlag[0], 29);
    bitOff(Sys.m_StopFlag[0], 28);
    bitOff(Sys.m_StopFlag[0], 27);
    bitOff(Sys.m_StopFlag[0], 26);
    bitOff(Sys.m_StopFlag[0], 23);
    bitOff(Sys.m_StopFlag2, 20);
    switch (m_SoftEventType) {
    case SOFT_EVENT_0:
    case SOFT_EVENT_1:
    case SOFT_EVENT_3:
        bitOff(Sys.m_StopFlag2, 25);
        func_002FA470(false);
        resetCam();
        break;
    case SOFT_EVENT_2:
        bitOff(Sys.m_StopFlag2, 25);
        func_002FA470(false);
        break;
    case SOFT_EVENT_PLAY:
        bitOff(Sys.m_Flag5e4[0], 19);
        ((pl00 *)Getplayer())->reset();
        resetCam();
        break;
    case SOFT_EVENT_5:
        resetCam();
        break;
    }
    g_EmManage.setSuspend(false);
    setOmSuspend(false);
    Getplayer()->setSuspend(false);
    m_Task.offStopMask(m_Task.m_TaskNo, STOP_SOFT_EVENT);
    bitOff(m_Task.m_StopFlag, STOP_SOFT_EVENT);
}

void cScenario::execUpCut(u16 mess, u32 *cam, bool asTask, u8 noWait, int no) {
    m_UpCutMess = mess;
    m_pUpCutCam = cam;
    m_UpCutTask = asTask;
    m_UpCutNoWait = noWait;
    if (asTask == true) {
        m_Task.onStopMask(taskExec(upCutTask, no), STOP_SOFT_EVENT);
    } else {
        upCutTask();
    }
}

static void upCutTask() {
    bool isCam = false;
    bool isMess = false;
    if (Sce()->m_pUpCutCam) {
        isCam = true;
        Sce()->setCam(Sce()->m_pUpCutCam);
    }
    if (Sce()->m_UpCutMess != cMessage::MESS_NONE) {
        isMess = true;
        Sce()->setMess(Sce()->m_UpCutMess);
    }
    eSoftEventType type = SOFT_EVENT_1;
    if (!isCam && isMess == true) {
        type = SOFT_EVENT_2;
    } else if (isCam == true && !isMess) {
        type = SOFT_EVENT_3;
    }
    Sce()->startSoftEvent(type);
    if (isMess == true) {
        if (Sce()->isUpCutWait()) {
            Sce()->waitMess();
        }
    } else if (isCam) {
        if (Sce()->isUpCutWait()) {
            Sce()->waitCam();
        }
    }
    Sce()->endSoftEvent();
    if (Sce()->m_UpCutTask == true) {
        Sce()->exit();
    }
}

bool cScenario::isMess() {
    if (m_MessNo != cMessage::MESS_NONE) {
        return Message->ckMessage(m_MessNo);
    } else {
        return false;
    }
}

void cScenario::beginExtraGame(u16 room, const cVec &pos, f32 angY) {
    if (m_IsExtraGame) {
        return;
    }
    g_EmManage.ReleaseEmAll();
    m_IsExtraGame = 1;
    m_BackRoomNo = Sys.m_RoomNo;
    m_BackPos = *Getplayer()->getPos();
    m_BackAngY = Getplayer()->getRot()->y;
    execRoomExitFunc();
    SaveManager()->setCheckPoint(false, 0, 0);
    bitOn(Sys.m_Flag584, 27);
    cVec jumpPos(pos);
    switch (Sys.m_RoomNo) {
    case 0x105:
        jumpPos.set(0.0f, 1.05f, 5.5f);
        room = 0x42;
        angY = 3.1415927f;
        break;
    case 0x102:
        jumpPos.set(4.8f, 1.6f, 0.0f);
        room = 0x44;
        angY = -1.5707964f;
        break;
    case 0x300:
        jumpPos.set(0.0f, 0.0f, 2.0f);
        room = 0x41;
        angY = 3.1415927f;
        break;
    case 0x404:
        jumpPos.set(4.8f, 1.6f, 0.0f);
        room = 0x4C;
        angY = -1.5707964f;
        break;
    case 0x503:
        jumpPos.set(0.0f, 1.6f, 5.5f);
        room = 0x43;
        angY = 3.1415927f;
        break;
    case 0x607:
        jumpPos.set(0.0f, 1.05f, 5.5f);
        room = 0x40;
        angY = 3.1415927f;
        break;
    case 0x701:
        jumpPos.set(4.8f, 1.6f, 0.0f);
        room = 0x4D;
        angY = -1.5707964f;
        break;
    case 0x204:
    case 0x802:
        jumpPos.set(0.0f, 41.66f, 5.0f);
        room = 0x45;
        angY = 3.1415927f;
        break;
    }
    beginRoomJump(room, jumpPos, angY, 0, 0, 1);
}

void cScenario::endKurohukuBattle() {
    u16 room = m_BackRoomNo;
    cVec pos(m_BackPos);
    f32 angY = m_BackAngY;
    func_002C02E8(SaveManager());
    if (bitTest(g_CasinoWork.m_Flag, 4)) {
        Sce()->beginRoomJump(room, pos, angY, 0, 2, 1);
    } else {
        Sce()->beginRoomJump(room, pos, angY, 0, 0, 1);
    }
    bitOff(g_CasinoWork.m_Flag, 3);
    bitOff(g_CasinoWork.m_Flag, 4);
    bitOff(Sys.m_Flag584, 27);
}

int cScenario::isOmBreak(cOmBase *om) {
    if (om && g_RoomSave.isOmBreak(om->m_SaveName) != 1) {
        return bitTest(om->m_OmStat, cOmBase::OM_STAT_NO_BREAK) ? 1 : 0;
    }
    return 1;
}
