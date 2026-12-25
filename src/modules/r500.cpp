#include <new>

#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "dbObj.h"
#include "include_asm.h"
#include "memory.h"
#include "pl00.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* the game of quoits: three enemies hold a man, he can be saved */
class cR500 {
public:
    cR500();
    void Move();
    static void QuoitsEventTask();
    static void QuoitsEventHuman();
    static void QuoitsEventEnemy();
    static void QuoitsEventSuccess();
    static void QuoitsEventFailed();
};

enum {
    ROOM_FLAG_EVENT = 0x80000000,   /* the scene was shown, the fight begins */
    ROOM_FLAG_FAILED = 0x40000000,  /* the man is dead */
    ROOM_FLAG_SUCCESS = 0x20000000, /* the three enemies are dead */
    ROOM_FLAG_GOLD = 0x10000000     /* the gold at the entrance was given */
};

static cR500 *pRoom;

void R500Init() {
    pRoom = new cR500;
}

void R500Move() {
    if (pRoom) {
        pRoom->Move();
    }
}

cR500::cR500() {
    g_DataManager.loadWait(OBJ_ID_OMB1, RoomHeap, true);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT)) {
        Sce()->taskExec(cR500::QuoitsEventTask, -1);
    }
    Sce()->taskExec(cR500::QuoitsEventEnemy, -1);
    Sce()->taskExec(cR500::QuoitsEventHuman, -1);
}

void cR500::Move() {
}

void cR500::QuoitsEventTask() {
    Sce()->sleep(1);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GOLD)) {
        int gold = CoreSave.getClearNum() ? 20000 : 10000;
        CoreSave.addGold(gold, false);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GOLD;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    while (!g_SceAt.isHit(0, SCE_HIT_0)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Event.playStartWait(0x5D);
    displayScrollLayer(11, false);
    displayScrollLayer(10, true);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EVENT;
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->exit();
}

INCLUDE_ASM(QuoitsEventHuman__5cR500);

INCLUDE_ASM(QuoitsEventEnemy__5cR500);

void cR500::QuoitsEventSuccess() {
    Sce()->waitEventStartOk();
    Event.playStartWait(0x5E);
    displayScrollLayer(11, false);
    displayScrollLayer(10, true);
    cEmWrap human(10);
    human.release();
    cVec pos;
    cGameObj *item = (cGameObj *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
    g_SceAt.getCenterPos(4, pos);
    if (item) {
        item->Initialize();
        item->setPos(pos);
        item->m_DropItem = 0x911;
    }
    pos.set(-9.66f, -0.13f, -38.21f, 1.0f);
    setPlayerPos(pos, 1.4835298f);
    ((pl00 *)Getplayer())->reset();
    ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    Sce()->exit();
}

void cR500::QuoitsEventFailed() {
    Sce()->waitEventStartOk();
    Event.playStartWait(0x5F);
    displayScrollLayer(11, false);
    displayScrollLayer(10, true);
    Sce()->exit();
}
