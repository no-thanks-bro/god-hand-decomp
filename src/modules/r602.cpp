#include <new>

#include "cCockpit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "setScrollFlagScrollLayer.h"

/* layers of the scenery */
enum {
    LAYER_END_GATE = 1
};

/* a battle with one enemy, a scene before it and a scene after it */
class cR602 {
};

enum {
    ROOM_FLAG_OPENING = 0x80000000 /* the opening scene was shown */
};

static cR602 *pRoom;
inline cR602 *&Room() { return pRoom; }

static void taskBattle();

void R602End();

void R602Init() {
    Room() = new cR602;
    Snd.SetBgmState(BGM_STATE_1);
    getCockpit()->m_BossBar.roomInit();
    Sce()->taskExec(taskBattle, -1);
    Sce()->SetRoomExitFunc((void *)R602End, 0);
}

void R602Move() {
}

void R602End() {
}

static void taskBattle() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Sce()->waitEventStartOk();
        Event.playStartWait(0x25);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    displayScrollLayer(LAYER_END_GATE, false);
    cEmWrap boss(0);
    while (boss.isDead() != true) {
        Sce()->sleep(1);
    }
    Event.playStartWait(0x26);
    Sce()->beginRoomJump(ROOM_RESULT, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}
