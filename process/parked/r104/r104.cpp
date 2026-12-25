/* r104, whole file: all 6 functions match (try.py --image r104; its static functions with -f NAME@r104:0x380, 0x4b8, 0x540). Waits only for headers: what stands between the two marks are stand-ins, put the
   #includes of the owners' headers in their place (process/leads/rooms.md, last section, says what these must give), and move the file to src/modules/. `#include "cCollisionUnit.h"` or the header of `ZeroVec` too; the flag 2 of the object 0x3da is the byte 0x676 of its class.
   */
#include <new>

#include "types.h"
#include "Sys.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cGameObj.h"

/* stand-ins: begin */
/* bit.h */
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
/* cCockpit.h */
class cCockBossBar { public: void roomInit(); u8 f[0xB8]; int m_B8; u8 g[0x14]; };
class cCockMiddleBoss { public: void roomInit(); u8 f[0x90]; u32 m_Flag; u8 g[0x2FC]; };
class cCockpit { public:
    u8 field_0x0000[0x1DC0];
    cCockBossBar m_BossBar;
    cCockMiddleBoss m_MiddleBoss;
};
extern cCockpit *Cockpit;
/* cE3.h */
class cE3 { public: void setEnding(bool a); u8 x[4]; };
extern cE3 g_E3;
/* cEmSetParam.h */
class cEmSetParam {
public:
    int setEm(u8 no);
    void stopEmSet1Time();
    u8 field_0x00[0x3C];
};
extern cEmSetParam g_EmSet;
/* cSceAtManager.h */
class cSceAtUnit;
enum eScehitType { SCE_HIT_0 };
class cSceAtManager {
public:
    int SetEnable(cSceAtUnit *unit);
    int SetDisable(cSceAtUnit *unit);
    int isHit(u32 no, eScehitType type);
    cSceAtUnit *getJumpPointAt(u32 no);
    u8 field_0x00[0x7C];
};
extern cSceAtManager g_SceAt;
/* setScrollFlagScrollLayer.h */
void displayScrollLayer(u32 layer, bool on);
void setAlphaScrollLayer(u32 layer, f32 alpha);
cGameObj *Getplayer();
inline void setPosAng(cGameObj *obj, const cVec &pos, f32 angY) {
    obj->setPos(pos);
    obj->setRot(cVec(0.0f, angY, 0.0f));
}
/* stand-ins: end */

class cR104 {
public:
    int m_JumpPoint;
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR104 *pRoom;

extern const cVec ZeroVec;
cGameObj *CreateObj(eObjId id, eObjId a);

static void taskOpening();
static void taskClear();
static void taskBattle();

void R104PreInit() {
    if (!(bitCk(Sys.m_Flag58c, 0x35)) && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_EmSet.stopEmSet1Time();
    }
}

void R104Init() {
    pRoom = new cR104;
    if (!(Sys.m_Flag594 & 0x800)) {
        g_SceAt.SetEnable(g_SceAt.getJumpPointAt(0));
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(1));
        pRoom->m_JumpPoint = 0;
        displayScrollLayer(2, false);
        Cockpit->m_BossBar.roomInit();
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
    if (Sys.m_Flag594 & 0x800) {
        g_E3.setEnding(false);
        Sce()->exit();
    }
    setPosAng(Getplayer(), cVec(-1.44f, 0.0f, 0.3f), -1.47f);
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
    cGameObj *obj = CreateObj((eObjId)0x3da, (eObjId)0xffff);
    obj->Initialize();
    obj->setPos(cVec(-15.7f, 0.2f, -0.15f));
    obj->setRot(cVec(0.0f, -1.5707964f, 0.0f));
    obj->field_0x560 = 0xa5d;
    ((u8 *)obj)[0x676] |= 2;
    setPosAng(Getplayer(), cVec(-1.44f, 0.0f, 0.3f), -1.47f);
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
