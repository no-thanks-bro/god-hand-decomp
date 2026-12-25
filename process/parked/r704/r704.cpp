/* r704, whole file: all 5 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "bit.h"
#include "cCollisionUnit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObj.h"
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
class cEmBase : public cObj { public: bool checkDeadFlag(); };
class cEm00 : public cEmBase { public: void setEm65Separate(); };
struct EM_NODE { int field_0x00; EM_NODE *m_pNext; cEmBase *m_pEm; };
class cEmManage {
public:
    cEm00 *GetEm(u8 no);
    u8 field_0x000[0x500];
    EM_NODE *m_pList;
    u8 field_0x504[0xB1];
    u8 field_0x5b5;
};
extern cEmManage g_EmManage;
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
void KeyStop();
void Set_bg_mode(u32 a, u8 r, u8 g, u8 b);
void displayScrollLayer(u32 layer, bool on);
/* stand-ins: end */

class cR704 {
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR704 *pRoom;

static void taskOpening();
static void taskClear();
static void taskBattle();

void R704Init() {
    pRoom = new cR704;
    g_RoomSave.getFree(0) = 0;
    Cockpit->m_BossBar.roomInit();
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
    Sce()->beginRoomJump(0x21, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}

static void taskBattle() {
    if (g_RoomSave.getFree(0)) {
        Sce()->exit();
        return;
    }
    g_RoomSave.getFree(0) = 1;
    Snd.SetBgmState(BGM_STATE_1);
    Sce()->sleep(1);
    cEmWrap boss(0);
    int vitalMax = boss.GetVitalMax();
    int vital;
    while (1) {
        if (!bitCk(&Sys.m_Flag5ec, 30) && (vital = boss.GetVital()) > 0 && vital * 2 <= vitalMax) {
            Sce()->waitEventStartOk();
            if (boss.GetVital() > 0) {
                Sce()->startSoftEvent(SOFT_EVENT_0);
                boss.setSuspend(false);
                g_EmManage.GetEm(boss.m_No)->setEm65Separate();
                bitOn(Sys.m_Flag5ec, 30);
                Sce()->sleep(191);
                Sce()->endSoftEvent();
            }
        }
        if (boss.isDead() == 1) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->taskExec(taskClear, -1);
    Sce()->exit();
}
