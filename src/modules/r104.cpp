#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cE3.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cOmItem.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "objId.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_EXIT = 0,
    JUMP_EXIT_E3 = 1 /* in the version for the show */
};

/* layers of the scenery */
enum {
    LAYER_OUTSIDE = 2,
    LAYER_BATTLE = 3,
    LAYER_FLOOR = 11
};

class cR104 {
public:
    int m_JumpPoint;
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR104 *pRoom;

static void taskOpening();
static void taskClear();
static void taskBattle();

void R104PreInit() {
    if (!(bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE)) && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_EmSet.stopEmSet1Time();
    }
}

void R104Init() {
    pRoom = new cR104;
    if (!(Sys.m_Flag58c[2] & cSys::FLAG594_E3)) {
        g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT));
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT_E3));
        pRoom->m_JumpPoint = JUMP_EXIT;
        displayScrollLayer(LAYER_OUTSIDE, false);
        getCockpit()->m_BossBar.roomInit();
    } else {
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
        g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT_E3));
        pRoom->m_JumpPoint = JUMP_EXIT_E3;
    }
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(pRoom->m_JumpPoint));
    displayScrollLayer(LAYER_BATTLE, false);
    displayScrollLayer(LAYER_FLOOR, false);
    Snd.SetBgmState(BGM_STATE_1);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        Sce()->taskExec(taskOpening, -1);
    } else {
        Sce()->taskExec(taskBattle, -1);
    }
}

void R104Move() {
}

static void taskOpening() {
    Event.playStartWait(0x05);
    if (Sys.m_Flag58c[2] & cSys::FLAG594_E3) {
        g_E3.setEnding(false);
        Sce()->exit();
    }
    Getplayer()->setPosAng(cVec(-1.44f, 0.0f, 0.3f), -1.47f);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

static void taskClear() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
        Event.playStartWait(0x06);
    }
    Sce()->beginRoomJump(ROOM_RESULT, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}

static void taskBattle() {
    cOmItem *pObj = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
    pObj->Initialize();
    pObj->setPos(cVec(-15.7f, 0.2f, -0.15f));
    pObj->setRot(cVec(0.0f, -PI / 2.0f, 0.0f));
    pObj->m_DropItem = 0xA5D;
    pObj->m_ItemFlag.m_Flag |= 2;
    Getplayer()->setPosAng(cVec(-1.44f, 0.0f, 0.3f), -1.47f);
    Sce()->sleep(1);
    displayScrollLayer(LAYER_BATTLE, true);
    f32 alpha = 0.1f;
    do {
        alpha += 0.04f;
        setAlphaScrollLayer(LAYER_BATTLE, alpha);
        Sce()->sleep(1);
    } while (alpha < 1.0f);
    setAlphaScrollLayer(LAYER_BATTLE, 1.0f);
    cEmWrap boss(0);
    while (boss.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->taskExec(taskClear, -1);
    Sce()->exit();
}
