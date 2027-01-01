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
#include "memory.h"
#include "pl00.h"
#include "setScrollFlagScrollLayer.h"
#include "vec.h"

/* layers of the scenery */
enum {
    LAYER_NORMAL = 10,
    LAYER_EVENT = 11 /* only there until the scene of the game was shown */
};

/* the areas of the room */
enum {
    AT_EVENT = 0,
    AT_ENEMY = 2,
    AT_ITEM = 4
};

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
    while (!g_SceAt.isHit(AT_EVENT, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Event.playStartWait(0x5D);
    displayScrollLayer(LAYER_EVENT, false);
    displayScrollLayer(LAYER_NORMAL, true);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EVENT;
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->exit();
}

/* the game is lost when the man dies before it is won */
void cR500::QuoitsEventHuman() {
    do {
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    cEmWrap human(10);
    while (1) {
        if (human.isDead()) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_FAILED;
            break;
        }
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SUCCESS)) {
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) {
        Sce()->taskExec(cR500::QuoitsEventFailed, -1);
    }
    Sce()->exit();
}

/* the enemies who throw: they wait for the game, then have to be beaten before the man dies */
void cR500::QuoitsEventEnemy() {
    cEmWrap em0(3);
    cEmWrap em1(4);
    cEmWrap em2(5);
    while (1) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT)) {
            em0.setMutekiTimer(2.0f);
            em0.setLockOff(true);
            em1.setMutekiTimer(2.0f);
            em1.setLockOff(true);
            em2.setMutekiTimer(2.0f);
            em2.setLockOff(true);
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    em0.setLockOff(false);
    em1.setLockOff(false);
    em2.setLockOff(false);
    em0.StartAction();
    em1.StartAction();
    em2.StartAction();
    while (1) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) && !g_SceAt.isHit(AT_ENEMY, SCE_HIT_IN)) {
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    g_SceAt.SetDisable(AT_ENEMY);
    em0.setGoto(em0.getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em2.setGoto(em2.getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    while (1) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) && (!em0.isDead() || !em2.isDead())) {
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    em1.setGoto(em1.getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    while (1) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) && em0.isDead() && em1.isDead() && em2.isDead()) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_SUCCESS;
            break;
        }
        Sce()->sleep(1);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SUCCESS) {
        Sce()->taskExec(cR500::QuoitsEventSuccess, -1);
    }
    Sce()->exit();
}

void cR500::QuoitsEventSuccess() {
    Sce()->waitEventStartOk();
    Event.playStartWait(0x5E);
    displayScrollLayer(LAYER_EVENT, false);
    displayScrollLayer(LAYER_NORMAL, true);
    cEmWrap human(10);
    human.release();
    cVec pos;
    cGameObj *pItem = (cGameObj *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
    g_SceAt.getCenterPos(AT_ITEM, pos);
    if (pItem) {
        pItem->Initialize();
        pItem->setPos(pos);
        pItem->m_DropItem = 0x911;
    }
    pos.set(-9.66f, -0.13f, -38.21f, 1.0f);
    setPlayerPos(pos, RAD(85.0f));
    ((pl00 *)Getplayer())->reset();
    ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    Sce()->exit();
}

void cR500::QuoitsEventFailed() {
    Sce()->waitEventStartOk();
    Event.playStartWait(0x5F);
    displayScrollLayer(LAYER_EVENT, false);
    displayScrollLayer(LAYER_NORMAL, true);
    Sce()->exit();
}
