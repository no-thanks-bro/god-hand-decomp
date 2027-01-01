#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "objId.h"
#include "Sys.h"

/* the free words of the room */
enum {
    FREE_BATTLE = 0 /* the boss was there once */
};

class cR202 {
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR202 *pRoom;

static void taskOpening();
static void taskClear();
static void taskBattle();

void R202PreInit() {
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE) && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_EmSet.stopEmSet1Time();
    }
}

void R202Init() {
    pRoom = new cR202;
    getCockpit()->m_BossBar.roomInit();
    Snd.SetBgmState(BGM_STATE_1);
    Sce()->taskExec(taskOpening, -1);
}

void R202Move() {
}

static void taskOpening() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING) {
        Sce()->taskExec(taskBattle, -1);
        Sce()->exit();
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Event.playStartWait(0x09);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

static void taskClear() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Event.playStartWait(0x10);
    Sce()->beginRoomJump(ROOM_RESULT, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}

static void taskBattle() {
    if (g_RoomSave.getFree(FREE_BATTLE)) {
        Sce()->exit();
        return;
    }
    g_RoomSave.getFree(FREE_BATTLE) = 1;
    Sce()->sleep(1);
    cEmWrap boss(0);
    while (boss.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->taskExec(taskClear, -1);
    Sce()->exit();
}
