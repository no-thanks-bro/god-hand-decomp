/* r202, whole file: all 6 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "bit.h"
#include "cCollisionUnit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "Sys.h"

/* stand-ins: begin */
class cCockScroll { public: void OnScroll(u16 no, u16 a); u8 f[0x110]; };
class cCockBossBar { public: void roomInit(); u8 f[0xD0]; };
class cCockMiddleBoss { public: void roomInit(); u8 field_0x000[0x90]; u32 m_Flag; u8 f[0x2FC]; };
class cCockLastBossBar { public: void roomInit(); u8 f[0xD0]; };
class cCockpit {
public:
    u8 field_0x0000[0x1CB0];
    cCockScroll m_Scroll;
    cCockBossBar m_BossBar;
    cCockMiddleBoss m_MiddleBoss;
    cCockLastBossBar m_LastBossBar;
};
extern cCockpit *Cockpit;
class cEmSetParam { public: int setEm(u8 no); void stopEmSet1Time(); u8 f[0x3C]; };
extern cEmSetParam g_EmSet;
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
void KeyStop();
void Set_bg_mode(u32 a, u8 r, u8 g, u8 b);
void displayScrollLayer(u32 layer, bool on);
/* stand-ins: end */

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
    if (!bitCk(Sys.m_Flag58c, 0x35) && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_EmSet.stopEmSet1Time();
    }
}

void R202Init() {
    pRoom = new cR202;
    Cockpit->m_BossBar.roomInit();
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
    Event.playStartWait(9);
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
    Sce()->beginRoomJump(0x21, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}

static void taskBattle() {
    if (g_RoomSave.getFree(0)) {
        Sce()->exit();
        return;
    }
    g_RoomSave.getFree(0) = 1;
    Sce()->sleep(1);
    cEmWrap boss(0);
    while (boss.isDead() != 1) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->taskExec(taskClear, -1);
    Sce()->exit();
}
