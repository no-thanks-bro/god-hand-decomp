/* roomExit__5cGame: 92%, complete; the order of Sys 0x5B0 to 0x5BB, all four are loaded before the first store */
void cGame::roomExit() {
    switch (Game.m_ExitStep) {
    case 0:
        NowLoading->executeTask();
        Game.m_ExitStep++;
        break;
    case 1:
        bitOff(Sys.m_Flag5e4, 25);
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        Fade.kill();
        Movie.StopAll();
        EspSys.roomExit();
        g_Sce->roomExit();
        if ((CoreSave.m_pSave->m_Flag & 0x4000000) && ((Sys.m_RoomNo >= 0x40 && Sys.m_RoomNo <= 0x42) || Sys.m_RoomNo == 0x4E || Sys.m_RoomNo == 0x4F)) {
            g_SaveManager->endCasinoBattle();
        } else if (bitCk(&Sys.m_Flag584, 26)) {
            g_SaveManager->continueGame();
        }
        Event.roomInit();
        Snd.FadeOutRoom();
        RelSys.unlinkRoom();
        execReleaseObj();
        g_CollScr.clearData();
        bitOff(Sys.m_Flag58c, 121);
        CamManager.setPlCamera(0);
        func_00141620(Cockpit);
        Cockpit->roomExit();
        SubScr->finish();
        g_SceAt.roomExit();
        IDManager->releaseRoom();
        Game.m_ExitStep++;
        break;
    case 2:
        execReleaseObj();
        if (Snd.IsRoomSilent() == true) {
            Game.m_ExitStep++;
        } else {
            g_DataManager.move();
            g_EmdManager.move();
        }
        break;
    case 3:
        Game.m_ExitStep++;
        break;
    case 4:
        Game.m_ExitStep++;
        break;
    case 5:
        Dvd.CancelAll();
        Snd.EndRoom();
        g_DataManager.clear();
        g_EmdManager.clear();
        g_EmdManager.initHolder();
        releaseObjAll();
        releasePartsPool();
        releaseMeshPool();
        EspHeap.release();
        g_DmgManage.releaseAll();
        g_CollisionManager.releaseAll();
        g_CollisionManager.free();
        World_light_work.roomExit();
        Sys.m_Unknown5B6 = Sys.m_RoomNo;
        Sys.m_Unknown5BB = Sys.m_Unknown5B9;
        Sys.m_Unknown5B9 = Sys.m_Unknown5BA;
        Sys.m_RoomNo = Sys.m_NextRoomNo;
        if ((CoreSave.m_pSave->m_Flag & 0x4000000) && Sys.m_RoomNo == 0) {
            m_Step = STEP_ROOM_INIT;
            field_0x003 = 0;
        } else if (Sys.m_RoomNo == 0x20) {
            bitOn(&Sys.m_Flag584, 15);
            break;
        } else if (flagTest(Sys.m_Flag58c[3], 6) && Sys.m_LastStage != Sys.m_Stage && Sys.m_LastStage != 0 && Sys.m_Stage != 0) {
            m_Step = STEP_STAGE_INIT;
            field_0x003 = 0;
        } else {
            if (flagTest(CoreSave.m_pSave->field_0xb8c.m_Flag, 0) == true) {
                m_Step = STEP_STAGE_INIT;
                bitOff(CoreSave.m_pSave->field_0xb8c.m_Flag, 0);
            } else {
                m_Step = STEP_ROOM_INIT;
            }
            field_0x003 = 0;
        }
        m_ExitStep = 0;
        field_0x002 = 0;
        break;
    }
}
