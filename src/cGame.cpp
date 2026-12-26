#include "cGame.h"
#include "include_asm.h"
#include "CasinoWork.h"
#include "cCamManager.h"
#include "cCollisionScroll.h"
#include "cCollisionUnit.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cOmSetParam.h"
#include "cObjBaseArray.h"
#include "cParts.h"
#include "cSaveManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "cTaskManager.h"
#include "cWorldTime.h"
#include "memory.h"
#include "mesh.h"
#include "stageData.h"
#include "Sys.h"

/* gives an array of objects its memory */
extern "C" void func_003127B0(void *pArray, int num);
extern u8 objArray[];
extern u8 D_00754C50[];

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

cGame Game;
cCollisionScroll g_CollScr;

void gameTask() {
    bitOn(&Sys.m_Flag584, 31);
    Game.init();
    while (bitCk(&Sys.m_Flag584, 31)) {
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
    bitOn(&Sys.m_Flag584, 4);
    CamManager.setPlCamera(0);
    m_Step = STEP_SYSTEM_INIT;
    g_EmManage.init();
    g_DmgManage.reset();
    g_HeatSys.Initialize();
    g_CasinoWork.init();
    CoreSave.gameInit();
    m_PathHeight = 0.5f;
}

INCLUDE_ASM(systemInit__5cGame);

void cGame::stageInit() {
    g_SaveManager->stageClear();
    Snd.InitStage();
    m_Step = STEP_ROOM_INIT;
}

void cGame::allocObj() {
    ROOM_HEAP_TBL *pTbl = (ROOM_HEAP_TBL *)SearchData(Sys.m_pRoomData, "RHT", 0);
    func_003127B0(objArray, pTbl->m_ScrNum + pTbl->m_ObjNum);
    func_003127B0(&scrArray, pTbl->m_ScrNum);
    func_003127B0(D_00754C50, 128);
    func_003127B0(&objbaseArray, pTbl->m_ObjNum);
    u32 size = pTbl->m_ScrNum * 0x380 + 0x20;
    ScrHeap.init(_MemoryAlloc(size, 16, *MemDefalutHeapPtr), size, 0);
    EspHeap.init(_MemoryAlloc(pTbl->m_EspSize, 16, *MemDefalutHeapPtr), pTbl->m_EspSize, 0);
    ObjHeap.init(_MemoryAlloc(pTbl->m_ObjSize, 16, *MemDefalutHeapPtr), pTbl->m_ObjSize, 0);
    initPartsPool(pTbl->m_PartsNum);
    initMeshPool(pTbl->m_MeshNum);
}

INCLUDE_ASM(roomInit__5cGame);

INCLUDE_ASM(gameLoop__5cGame);

INCLUDE_ASM(roomExit__5cGame);

void cGame::setReleaseActiveHeap(int) {
    g_EmManage.ReleaseEmAll();
    field_0x1b2 = 5;
}

int cGame::isReleaseActiveHeap() {
    if (field_0x1b2 > 0) {
        field_0x1b2--;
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

INCLUDE_ASM(waitDisc__5cGame);

INCLUDE_ASM(waitPad__5cGame);

INCLUDE_ASM(checkPath__5cGame);

void searchEnvData() {
    Sys.m_pEnv = SearchData(Sys.m_pRoomData, "ENV", 0);
}

INCLUDE_ASM(releaseAll__t8cManager1Z14cCollisionUnit);

INCLUDE_ASM(free__t8cManager1Z14cCollisionUnit);

INCLUDE_INLINE(__11cOmSetParam, 12);
