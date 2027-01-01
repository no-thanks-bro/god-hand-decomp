#include <new>
#include <stl_algobase.h>

#include "cCockpit.h"
#include "cEm00.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOmDoor2.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "objId.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery */
enum {
    LAYER_FENCE = 2,
    LAYER_EVENT = 3,
    LAYER_PIPE = 4
};

/* the areas of the room */
enum {
    AT_TRAP = 0,
    AT_TRAP_BOSS = 1 /* where the boss stands then */
};

/* the boss opens the gates for two others; he fights on when they are dead */
class cR302 {
public:
    cOmDoor2 *m_pDoor0; /* 0x0 */
    cOmDoor2 *m_pDoor1; /* 0x4 */
};

enum {
    ROOM_FLAG_CLEAR = 0x80000000,   /* the scene after the battle was shown */
    ROOM_FLAG_OPENING = 0x40000000, /* the opening scene was shown */
    ROOM_FLAG_ENDING = 0x20000000   /* the scene after the battle has begun */
};

enum {
    DOOR_CLOSE_FIX, /* closed at once */
    DOOR_CLOSE,
    DOOR_OPEN_FIX,  /* open at once */
    DOOR_OPEN
};

static cR302 *pRoom;
inline cR302 *&Room() { return pRoom; }

static void checkBattle();
static void startEvent13();
static void startEvent14();
static void checkTrap();
static void checkTrapBattle();
static void setDoor(u16 mode);

void R302Init() {
    Room() = new cR302;
    displayScrollLayer(LAYER_FENCE, true);
    displayScrollLayer(LAYER_EVENT, false);
    displayScrollLayer(LAYER_PIPE, false);
    Snd.SetBgmState(BGM_STATE_1);
    Sce()->taskExec(startEvent13, -1);
    getCockpit()->m_BossBar.roomInit();
    cOmDoor2 *pDoor0 = (cOmDoor2 *)objbaseArray.SearchOM("door00");
    Room()->m_pDoor0 = pDoor0;
    cOmDoor2 *pDoor1 = (cOmDoor2 *)objbaseArray.SearchOM("door01");
    Room()->m_pDoor1 = pDoor1;
    setDoor(DOOR_CLOSE_FIX);
    cOmBase *pTree = objbaseArray.SearchOM("tre");
    if (pTree) {
        pTree->m_DropItem = 0xA2A;
    }
}

void R302Move() {
}

static void checkBattle() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR) {
        Sce()->exit();
    }
    Sce()->sleep(1);
    cEmWrap boss(0);
    while (boss.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->taskExec(startEvent14, -1);
    Sce()->sleep(30);
    do {
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    Sce()->beginRoomJump(ROOM_RESULT, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}

static void startEvent13() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING) {
        Sce()->taskExec(checkTrap, -1);
        Sce()->taskExec(checkBattle, -1);
        Sce()->exit();
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(3);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Event.playStartWait(0x13);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(checkTrap, -1);
    Sce()->taskExec(checkBattle, -1);
    Sce()->exit();
}

static void startEvent14() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_ENDING) {
        Sce()->exit();
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(3);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_ENDING;
    Event.playStartWait(0x14);
    Snd.SetBgmState(BGM_STATE_0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Sce()->exit();
}

static void checkTrap() {
    while (g_SceAt.isHit(AT_TRAP, SCE_HIT_IN) != true || g_EmManage.CkPlCatched() || g_EmManage.m_SlotWait > 0) {
        Sce()->sleep(1);
    }
    cEmWrap em0(0); /* not used */
    cEm00 *pEm = g_EmManage.GetEm(0);
    if (pEm) {
        if (pEm->m_Hp <= 0) {
            Sce()->exit();
        }
    } else {
        Sce()->exit();
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    {
        cEmWrap boss(0);
        cEm00 *pBossEm = g_EmManage.GetEm(0);
        if (!pBossEm) {
            Sce()->exit();
        }
        boss.setSuspend(false);
        cVec pos;
        g_SceAt.getCenterPos(AT_TRAP_BOSS, pos);
        boss.setPos(pos, -PI / 2.0f);
        pBossEm->setR302Switch();
        Sce()->setCam("A00");
        Sce()->waitCam();
    }
    Sce()->endSoftEvent();
    setDoor(DOOR_OPEN);
    cEmWrap em1(1);
    cEmWrap em2(2);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    em1.StartAction();
    em2.StartAction();
    Sce()->taskExec(checkTrapBattle, -1);
    Sce()->exit();
}

static void checkTrapBattle() {
    cEmWrap em1(1);
    cEmWrap em2(2);
    while (em1.isDead() != true || em2.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->sleep(15);
    while (1) {
        bool found = false;
        for (EM_NODE *pNode = g_EmManage.m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
            if (pNode->m_pEm && pNode->m_pEm->m_HpBarType) {
                found = true;
            }
        }
        if (!found) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->sleep(15);
    setDoor(DOOR_CLOSE);
    cEmWrap boss(0);
    if (g_EmManage.GetEm(0)) {
        boss.StartAction();
    }
    Sce()->exit();
}

static void setDoor(u16 mode) {
    if (Room()->m_pDoor0 && Room()->m_pDoor1) {
        switch (mode) {
        case DOOR_CLOSE_FIX:
            Room()->m_pDoor0->setCloseFix();
            Room()->m_pDoor1->setCloseFix();
            break;
        case DOOR_CLOSE:
            Room()->m_pDoor0->setClose();
            Room()->m_pDoor1->setClose();
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CLOSE, *Room()->m_pDoor0, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CLOSE, *Room()->m_pDoor1, 0, 0, 0, 0);
            break;
        case DOOR_OPEN_FIX:
            Room()->m_pDoor0->setOpenFix();
            Room()->m_pDoor1->setOpenFix();
            break;
        case DOOR_OPEN:
            Room()->m_pDoor0->setOpen();
            Room()->m_pDoor1->setOpen();
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_OPEN, *Room()->m_pDoor0, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_OPEN, *Room()->m_pDoor1, 0, 0, 0, 0);
            break;
        }
    }
}
