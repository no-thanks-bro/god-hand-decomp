#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cE3.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGameObj.h"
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
        g_SceAt.SetEnable(g_SceAt.getJumpPointAt(0));
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(1));
        pRoom->m_JumpPoint = 0;
        displayScrollLayer(2, false);
        getCockpit()->m_BossBar.roomInit();
    } else {
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(0));
        g_SceAt.SetEnable(g_SceAt.getJumpPointAt(1));
        pRoom->m_JumpPoint = 1;
    }
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(pRoom->m_JumpPoint));
    displayScrollLayer(3, false);
    displayScrollLayer(11, false);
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
    Event.playStartWait(5);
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
        Event.playStartWait(6);
    }
    Sce()->beginRoomJump(0x21, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}

static void taskBattle() {
    cOmItem *obj = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
    obj->Initialize();
    obj->setPos(cVec(-15.7f, 0.2f, -0.15f));
    obj->setRot(cVec(0.0f, -1.5707964f, 0.0f));
    obj->m_DropItem = 0xa5d;
    obj->m_ItemFlag.m_Flag |= 2;
    Getplayer()->setPosAng(cVec(-1.44f, 0.0f, 0.3f), -1.47f);
    Sce()->sleep(1);
    displayScrollLayer(3, true);
    f32 alpha = 0.1f;
    do {
        alpha += 0.04f;
        setAlphaScrollLayer(3, alpha);
        Sce()->sleep(1);
    } while (alpha < 1.0f);
    setAlphaScrollLayer(3, 1.0f);
    cEmWrap boss(0);
    while (boss.isDead() != 1) {
        Sce()->sleep(1);
    }
    Sce()->taskExec(taskClear, -1);
    Sce()->exit();
}
