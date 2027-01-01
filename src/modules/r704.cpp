#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cEm00.h"
#include "cEmManage.h"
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

class cR704 {
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

/* numbers of the bits of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_SEPARATED = 30
};

static cR704 *pRoom;

static void taskOpening();
static void taskClear();
static void taskBattle();

void R704Init() {
    pRoom = new cR704;
    g_RoomSave.getFree(FREE_BATTLE) = 0;
    getCockpit()->m_BossBar.roomInit();
    Sce()->taskExec(taskOpening, -1);
}

void R704Move() {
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
    Event.playStartWait(0x29);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

static void taskClear() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Event.playStartWait(0x30);
    Sce()->beginRoomJump(ROOM_RESULT, ZeroVec, 0.0f, 0, 0, 1);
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
    int vitalMax = boss.GetVitalMax();
    int vital;
    while (1) {
        if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_SEPARATED) && (vital = boss.GetVital()) > 0 && vital * 2 <= vitalMax) {
            Sce()->waitEventStartOk();
            if (boss.GetVital() > 0) {
                Sce()->startSoftEvent(SOFT_EVENT_0);
                boss.setSuspend(false);
                g_EmManage.GetEm(boss.m_No)->setEm65Separate();
                bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_SEPARATED);
                Sce()->sleep(191);
                Sce()->endSoftEvent();
            }
        }
        if (boss.isDead() == true) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->taskExec(taskClear, -1);
    Sce()->exit();
}
