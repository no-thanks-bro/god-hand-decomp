#include <new>

#include "cCockpit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"

/* the free words of the room */
enum {
    FREE_BATTLE = 0 /* the boss was there once */
};

class cR703 {
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR703 *pRoom;

static void taskOpening();
static void taskClear();
static void taskBattle();

void R703Init() {
    pRoom = new cR703;
    getCockpit()->m_MiddleBoss.roomInit();
    g_RoomSave.getFree(FREE_BATTLE) = 0;
    Sce()->taskExec(taskOpening, -1);
}

void R703Move() {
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
    Event.playStartWait(0x7A);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

static void taskClear() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Sce()->beginRoomJump(0x701, cVec(0.0f, 0.02f, 142.0f), 3.1415927f, 0, 2, 0);
    Sce()->exit();
}

static void taskBattle() {
    if (g_RoomSave.getFree(FREE_BATTLE)) {
        Sce()->exit();
        return;
    }
    g_RoomSave.getFree(FREE_BATTLE) = 1;
    Snd.SetBgmState(BGM_STATE_1);
    Sce()->sleep(1);
    cEmWrap boss(0);
    while (boss.isDead() != 1) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->taskExec(taskClear, -1);
    Sce()->exit();
}
