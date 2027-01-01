#include "cGame.h"
#include "bg_mode.h"
#include "cActionButton.h"
#include "CasinoWork.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCollisionUnit.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cDataManager.h"
#include "cDoor.h"
#include "cDvd.h"
#include "cE3.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEvent.h"
#include "cFont.h"
#include "cHeatSys.h"
#include "cIDManager.h"
#include "classCFILTER_TAG.h"
#include "classFADE.h"
#include "cMessage.h"
#include "cMovie.h"
#include "cNowLoading.h"
#include "cObjBaseArray.h"
#include "cObjPtrArrayWrapper.h"
#include "cOmSetParam.h"
#include "cPadVib.h"
#include "cParts.h"
#include "cPlBase.h"
#include "cRelSys.h"
#include "cSaveLoad.h"
#include "cSaveManager.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSkillListManager.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cTaskManager.h"
#include "cWorldTime.h"
#include "dbObj.h"
#include "display.h"
#include "eekernel.h"
#include "espEmitter.h"
#include "espSys.h"
#include "espWork.h"
#include "move.h"
#include "gp.h"
#include "HideModelMgr.h"
#include "main.h"
#include "memory.h"
#include "mesh.h"
#include "objScroll.h"
#include "moji.h"
#include "pl00.h"
#include "scroll_set.h"
#include "stageData.h"
#include "Sys.h"
#include "texture.h"
#include "worldLight.h"

/* the sizes for the objects of a room; GUESS: the names */
struct ROOM_HEAP_TBL {
    s16 m_ScrNum;    /* 0x00 */
    s16 m_ObjNum;    /* 0x02 */
    u32 m_ObjSize;   /* 0x04 */
    u32 m_Unknown8;  /* 0x08 */
    u32 m_EspSize;   /* 0x0C */
    s16 m_PartsNum;  /* 0x10 */
    s16 m_MeshNum;   /* 0x12 */
};

void searchEnvData();

cCamera *pCamWork;
int UnusedTransWork;
int g_ScrollUnused;
int g_ScrollMoveNum;
cGame Game;
cCollisionScroll g_CollScr;

/* Shows a number and a letter behind it, a star for a space. GUESS: nothing calls this function, all that is left of it in the game are its texts */
void printNoLetter(int x, int y, int no, char letter) {
    printf(x, y, 0, 4, "%d", no);
    if (letter == ' ') {
        printf(x + 32, y, 0, 4, "*");
    } else if (letter != 0) {
        printf(x + 32, y, 0, 4, "%c", letter);
    } else {
        printf(x + 32, y, 0, 4, "");
    }
}

void gameTask() {
    bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_TASK);
    Game.init();
    while (bitCk(&Sys.m_Flag584, cSys::FLAG584_GAME_TASK)) {
        Game.waitDisc();
        Game.waitPad();
        switch (Game.m_Step) {
        case cGame::STEP_GAME_INIT:
            Game.gameInit();
            break;
        case cGame::STEP_SYSTEM_INIT:
            Game.systemInit();
            break;
        case cGame::STEP_STAGE_INIT:
            Game.stageInit();
            break;
        case cGame::STEP_ROOM_INIT:
            Game.roomInit();
            break;
        case cGame::STEP_LOOP:
            Game.gameLoop();
            break;
        case cGame::STEP_ROOM_EXIT:
            Game.roomExit();
            break;
        }
        GlobalTask.sleep(1);
    }
    GlobalTask.m_pTask->exit();
}

cGame::cGame() {
}

void cGame::init() {
    m_Step = 0;
    m_ExitStep = 0;
    field_0x002 = 0;
    field_0x003 = 0;
}

void cGame::gameInit() {
    WorldTime.gameInit();
    bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_INIT);
    CamManager.setPlCamera(0);
    m_Step = STEP_SYSTEM_INIT;
    g_EmManage.init();
    g_DmgManage.reset();
    g_HeatSys.Initialize();
    g_CasinoWork.init();
    CoreSave.gameInit();
    m_PathHeight = 0.5f;
}

void cGame::systemInit() {
    while (!bitCk(&Sys.m_Flag584, cSys::FLAG584_TEX_FILE)) {
        GlobalTask.sleep(1);
    }
    cVram_work.loadStatic((void *)(Sys.m_pRoomHead[1] + (u32)Sys.m_pRoomHead), 1);
    cVram_work.loadStatic((void *)(Sys.m_pRoomHead[2] + (u32)Sys.m_pRoomHead), 1);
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
    g_SkillList.SetData();
    m_Step = STEP_STAGE_INIT;
}

void cGame::stageInit() {
    g_SaveManager->stageClear();
    Snd.InitStage();
    m_Step = STEP_ROOM_INIT;
}

void cGame::allocObj(u16) {
    ROOM_HEAP_TBL *pTbl = (ROOM_HEAP_TBL *)SearchData(Sys.m_pRoomData, "RHT", 0);
    objArray.init(pTbl->m_ScrNum + pTbl->m_ObjNum);
    scrArray.init(pTbl->m_ScrNum);
    scrMoveArray.init(128);
    objbaseArray.init(pTbl->m_ObjNum);
    u32 size = pTbl->m_ScrNum * 0x380 + 0x20;
    ScrHeap.init(_MemoryAlloc(size, 16, *MemDefalutHeapPtr), size, 0);
    EspHeap.init(_MemoryAlloc(pTbl->m_EspSize, 16, *MemDefalutHeapPtr), pTbl->m_EspSize, 0);
    ObjHeap.init(_MemoryAlloc(pTbl->m_ObjSize, 16, *MemDefalutHeapPtr), pTbl->m_ObjSize, 0);
    initPartsPool(pTbl->m_PartsNum);
    initMeshPool(pTbl->m_MeshNum);
}

void cGame::roomInit() {
    memset(Sys.m_StopFlag, 0, sizeof(Sys.m_StopFlag));
    memset(&Sys.m_StopFlag2, 0, sizeof(Sys.m_StopFlag2));
    memset(&Sys.m_RoomWorkFlag, 0, 8);
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) && bitCk(&Sys.m_Flag584, cSys::FLAG584_FROM_TITLE)) {
        Cockpit->m_Loading.m_MessNo = 0x3101;
    }
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_CONTINUE)) {
        m_ContinueNum = 0;
    }
    if (Sys.m_RoomNo != ROOM_TITLE && !flagTest(Sys.m_Flag584, cSys::FLAG584_PL_DATA)) {
        while (!bitCk(&Sys.m_Flag584, cSys::FLAG584_PL_FILE)) {
            GlobalTask.sleep(1);
        }
        g_DataManager.setData(OBJ_ID_PL00, PlFile[0]);
        g_DataManager.setData(OBJ_ID_PL01, PlFile[1]);
        const PL_FILE_TBL *pTbl = PlFileTbl;
        for (int i = 1; pTbl->m_Id != OBJ_ID_NONE; i++) {
            g_DataManager.setData(pTbl->m_Id, PlFile[pTbl->m_No]);
            pTbl = &PlFileTbl[i];
        }
        bitOn(&Sys.m_Flag584, cSys::FLAG584_PL_DATA);
    }
    if (!flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_INIT)) {
        NowLoading->executeTask();
    }
    u8 costume = CoreSave.getCostumeNo();
    if (costume != CoreSave.getCostumeNoOld() || bitCk(&Sys.m_Flag584, cSys::FLAG584_AFTER_RESET) || flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED)) {
        switch (costume) {
        default:
        case COSTUME_ORIGINAL:
            loadPlayer(OBJ_ID_PL00);
            break;
        case COSTUME_ORIGINAL_END:
            loadPlayer(OBJ_ID_PL02);
            break;
        case COSTUME_DEVIL_HAND:
            loadPlayer(OBJ_ID_PL05);
            break;
        case COSTUME_DEVIL_HAND_END:
            loadPlayer(OBJ_ID_PL0F);
            break;
        case COSTUME_KARATE:
            loadPlayer(OBJ_ID_PL07);
            break;
        case COSTUME_KARATE_END:
            loadPlayer(OBJ_ID_PL10);
            break;
        case COSTUME_CARNIVAL:
            loadPlayer(OBJ_ID_PL0E);
            break;
        case COSTUME_CARNIVAL_END:
            loadPlayer(OBJ_ID_PL11);
            break;
        }
        CoreSave.initCostumeNo(costume);
    }
    Sys.m_pPlayer = 0;
    Sys.m_pHair = 0;
    WorldTime.roomInit();
    g_Sce->setRoom();
    pCamWork->init();
    Snd.StartRoom();
    SaveLoad->init();
    while (!Movie.MoveEndCk()) {
        GlobalTask.sleep(1);
    }
    InitEspWork();
    InitEmitterWork();
    clearWork();
    RoomHeap.clear();
    loadRoomFile();
    allocObj(Sys.m_RoomNo);
    RelSys.loadRoom(Sys.m_RoomNo);
    g_Sce->roomLoad();
    Snd.InitRoom();
    g_CollisionManager.setup();
    EspSys.roomInit();
    cFilter_tag.roomInit();
    World_light_work.roomInit();
    cVram_work.roomInit();
    Cockpit->roomInit();
    g_DmgManage.init();
    g_CollSolidManage.init();
    searchEnvData();
    initScroll();
    g_CollScr.setData();
    HideModelMgr::g_Singleton.roomInit();
    createPlayer();
    bitOff(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP);
    bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_ROOM_JUMP);
    g_SaveManager->roomInit();
    Sys.m_ScrNearDist = 20;
    cVram_work.loadStatic((void *)(Sys.m_pRoomHead[4] + (u32)Sys.m_pRoomHead), 1);
    SubScr->clearHistory();
    cFilter_tag.onRoomInit();
    Font->roomInit();
    Message->roomInit();
    g_SceAt.roomInit();
    g_ActBtn.roomInit();
    Door.roomInit();
    if (Sys.m_RoomNo != ROOM_TITLE) {
        g_EmManage.roomInit();
    }
    CoreSave.createSaveItem();
    if (!isFlag58c(cSys::FLAG58C_NO_EM_SET)) {
        g_EmSet.roomInit();
        u32 no = 0;
        if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) && (Sys.m_RoomNo == 0x4E || Sys.m_RoomNo == 0x4F)) {
            no = g_CasinoWork.getEntry().m_No + 8;
        }
        g_EmSet.setEmData(SearchData(Sys.m_pRoomData, "EMS", no));
    }
    if (!isFlag58c(cSys::FLAG58C_NO_OM_SET)) {
        cOmSetParam omSet;
        omSet.setOmData(SearchData(Sys.m_pRoomData, "OMS", 0));
    }
    CamManager.setAreaData((u32)SearchData(Sys.m_pRoomData, "ACD", 0));
    g_Sce->roomInit();
    m_Path.init();
    if (!isFlag58c(cSys::FLAG58C_NO_PATH)) {
        m_Path.setData(SearchData(Sys.m_pRoomData, "PFD", 0));
    }
    m_PathHeight = 0.5f;
    Sys.m_FrameRate = 2;
    m_Step = STEP_LOOP;
    if (!flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_INIT) && !bitCk(&Sys.m_Flag584, cSys::FLAG584_KEEP_LOADING)) {
        NowLoading->exitTask();
    }
    bitOff(&Sys.m_Flag584, cSys::FLAG584_GAME_INIT);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_KEEP_LOADING);
    World_light_work.Light_curent_set(0);
    Snd.ChangeRoomBgm();
    m_NoSubScrTime = 15;
    if (Sys.m_RoomNo != ROOM_TITLE) {
        Getplayer()->m_MutekiTime = 30.0f;
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) && bitCk(&Sys.m_Flag584, cSys::FLAG584_FROM_TITLE)) {
        Cockpit->m_Loading.m_MessNo = cCockLoading::MESS_NONE;
    }
    bitOff(&Sys.m_Flag584, cSys::FLAG584_FROM_TITLE);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_LOADED);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_CONTINUE);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_LOAD_DATA);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_AFTER_RESET);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_EXTRA_GAME_END);
    bitOff(&Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
}

void cGame::gameLoop() {
    FrameTime = *T1_COUNT;
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        g_E3.move();
    }
    checkPath();
    if ((Sys.m_Key.m_Push & KEY_MENU_START) && canOpenSubScr() == true && !bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_NO_SUB_SCR) && !bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_TITLE) &&
        !bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP) && !bitCk(Sys.m_StopFlag, cSys::STOP_KEY) && ((pl00 *)Getplayer())->CkSubScreen() == 1) {
        SubScr->SubScrOn(SUB_SCR_MENU, 0, 0);
    }
    if (m_NoSubScrTime != 0) {
        m_NoSubScrTime--;
    }
    Move();
    UnusedTransWork = 0;
    Trans();
    FrameTime -= *T1_COUNT;
}

void cGame::roomExit() {
    switch (Game.m_ExitStep) {
    case 0:
        NowLoading->executeTask();
        Game.m_ExitStep++;
        break;
    case 1:
        bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP);
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        Fade.kill();
        Movie.StopAll();
        EspSys.roomExit();
        g_Sce->roomExit();
        if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) && ((Sys.m_RoomNo >= 0x40 && Sys.m_RoomNo <= 0x42) || Sys.m_RoomNo == 0x4E || Sys.m_RoomNo == 0x4F)) {
            g_SaveManager->endCasinoBattle();
        } else if (bitCk(&Sys.m_Flag584, cSys::FLAG584_CONTINUE)) {
            g_SaveManager->continueGame();
        }
        Event.roomInit();
        Snd.FadeOutRoom();
        RelSys.unlinkRoom();
        execReleaseObj();
        g_CollScr.clearData();
        bitOff(Sys.m_Flag58c, 121);
        CamManager.setPlCamera(0);
        Cockpit->beginRoomExit();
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
        Sys.m_LastRoomNo = Sys.m_RoomNo;
        u8 old = Sys.m_DoorNo;
        Sys.m_DoorNo = Sys.m_NextDoorNo;
        Sys.m_LastDoorNo = old;
        Sys.m_RoomNo = Sys.m_NextRoomNo;
        if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) && Sys.m_RoomNo == 0) {
            setStep(STEP_ROOM_INIT);
        } else if (Sys.m_RoomNo == ROOM_TITLE) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_SOFT_RESET);
            break;
        } else if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP) && Sys.m_LastStage != Sys.m_Stage && Sys.m_LastStage != 0 && Sys.m_Stage != 0) {
            setStep(STEP_STAGE_INIT);
        } else {
            if (flagTest(CoreSave.m_pSave->m_StartFlag.m_Flag, CORE_SAVE_FLAG::START_STAGE_INIT) == true) {
                m_Step = STEP_STAGE_INIT;
                bitOff(CoreSave.m_pSave->m_StartFlag.m_Flag, CORE_SAVE_FLAG::START_STAGE_INIT);
            } else {
                m_Step = STEP_ROOM_INIT;
            }
            m_ExitStep = 0;
            field_0x002 = 0;
            field_0x003 = 0;
        }
        break;
    }
}

void cGame::setReleaseActiveHeap(int) {
    g_EmManage.ReleaseEmAll();
    m_ReleaseWait = 5;
}

int cGame::isReleaseActiveHeap() {
    if (m_ReleaseWait > 0) {
        m_ReleaseWait--;
        return 0;
    }
    return 1;
}

void cGame::clearWork() {
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].field_0x0 = 0xFFFF;
        m_Work[i].field_0x4 = -1;
        m_Work[i].field_0x8 = 0;
    }
}

void cGame::waitDisc() {
    while (Dvd.CheckDisc() == 1) {
        /* the picture behind gets darker */
        f32 pos[4][4];
        GP_INFO info;
        memset(&info, 0, sizeof(info));
        info.m_Flag |= GP_INFO::TEST;
        info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
        pos[0][0] = pos[1][0] = 0.0f;
        pos[0][1] = pos[2][1] = 0.0f;
        pos[2][0] = pos[3][0] = DISPLAY_WF;
        pos[1][1] = pos[3][1] = DISPLAY_HF;
        pos[0][2] = pos[1][2] = pos[2][2] = pos[3][2] = 65535.0f;
        pos[0][3] = pos[1][3] = pos[2][3] = pos[3][3] = 1.0f;
        Gp_draw_poly4(pos, 0x80000000, 1, &info, OT_TYPE_6, 5);
        GlobalTask.sleep(1);
    }
}

/* GUESS: the name */
inline void setFlag(u32 &flag, u32 value) { flag = value; }

void cGame::waitPad() {
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER) || isFlag5e4(cSys::FLAG5E4_SUB_SCR) || isFlag5e4(cSys::FLAG5E4_EVENT) || isFlag5e4(cSys::FLAG5E4_UNPLAYABLE) ||
        isFlag5e4(cSys::FLAG5E4_DOOR_JUMP) || isFlag5e4(cSys::FLAG5E4_SAVE_LOAD)) {
        return;
    }
    if (Sys.m_RoomNo == ROOM_TITLE || Game.m_Step != STEP_LOOP || Sys.m_Pad[0].m_Connected) {
        return;
    }
    u32 stop = Sys.m_StopFlag2;
    Cockpit->m_Mess.SetMessNo(0x3007, 256.0f, 220.0f, 0);
    bitOn(&Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(&Sys.m_StopFlag2, cSys::STOP2_FADE);
    while (1) {
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            if (Sys.m_Pad[0].m_Push & PAD_CIRCLE) {
                break;
            }
        } else {
            if (Sys.m_Pad[0].m_Push & PAD_CROSS) {
                break;
            }
        }
        Cockpit->move();
        Cockpit->trans();
        f32 pos[4][4];
        GP_INFO info;
        memset(&info, 0, sizeof(info));
        info.m_Flag |= GP_INFO::TEST;
        info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
        pos[0][0] = pos[1][0] = 0.0f;
        pos[0][1] = pos[2][1] = 0.0f;
        pos[2][0] = pos[3][0] = DISPLAY_WF;
        pos[1][1] = pos[3][1] = DISPLAY_HF;
        pos[0][2] = pos[1][2] = pos[2][2] = pos[3][2] = 65535.0f;
        pos[0][3] = pos[1][3] = pos[2][3] = pos[3][3] = 1.0f;
        Gp_draw_poly4(pos, 0x80000000, 1, &info, OT_TYPE_6, 5);
        GlobalTask.sleep(1);
    }
    setFlag(Sys.m_StopFlag2, stop);
    Cockpit->m_Mess.m_MessNo = cCockMess::MESS_NONE;
    GlobalTask.sleep(1);
}

void cGame::checkPath() {
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_PATH)) {
        return;
    }
    if (getPath()->m_LineNum <= 0) {
        return;
    }
    for (int i = 0; i < PATH_CHECK_NUM; i++) {
        PATH_LINE *pLine = getPath()->getLine(m_PathNo);
        if (pLine && pLine->m_PointNo[0] != PathFinding::NO_POINT && pLine->m_PointNo[1] != PathFinding::NO_POINT) {
            PATH_POINT *pPoint0 = getPath()->getPoint(pLine->m_PointNo[0]);
            PATH_POINT *pPoint1 = getPath()->getPoint(pLine->m_PointNo[1]);
            if (ChkLine(pPoint0->m_Pos, pPoint1->m_Pos, 0, 0, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_PATH, 0, 0, 0, 0, 0, 0, true)) {
                bitOnTop(&pLine->m_Flag, 0);
            } else {
                bitOffTop(&pLine->m_Flag, 0);
            }
        }
        m_PathNo = (m_PathNo + 1) % (u32)getPath()->m_LineNum;
    }
}

/* GUESS: nothing calls this function, all that is left of it in the game is its text */
void printPathCheck() {
    printf(100, 100, 0, 4, "PATHCHECK");
}

void searchEnvData() {
    Sys.m_pEnv = SearchData(Sys.m_pRoomData, "ENV", 0);
}
