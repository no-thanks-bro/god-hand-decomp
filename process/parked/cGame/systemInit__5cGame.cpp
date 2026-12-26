/* systemInit__5cGame: 90%, the order of the loads around IDSys->pManager = IDManager */
void cGame::systemInit() {
    while (!bitCk(&Sys.m_Flag584, 13)) {
        GlobalTask.sleep(1);
    }
    func_00150C10(&cVram_work, (void *)(Sys.m_pRoomHead[1] + (u32)Sys.m_pRoomHead), 1);
    func_00150C10(&cVram_work, (void *)(Sys.m_pRoomHead[2] + (u32)Sys.m_pRoomHead), 1);
    IDSys->pManager = IDManager;
    IDManager->systemInit(SearchData(Sys.m_pSysData, "IDD", 0));
    g_SaveManager->systemInit();
    PadVib.systemInit();
    Font->systemInit();
    Message->systemInit();
    SubScr->init();
    Event.systemInit();
    Cockpit->systemInit();
    Door.systemInit();
    SaveLoad->systemInit();
    g_DataManager.systemInit(0);
    g_EmdManager.systemInit(&RoomHeap);
    func_002C8EF8(D_005FEC58);
    m_Step = STEP_STAGE_INIT;
}
