/* r806, whole file: all 4 functions match (try.py --image r806). Waits only for headers: what stands between the two marks are stand-ins, put the
   #includes of the owners' headers in their place (process/leads/rooms.md, last section, says what these must give), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "Sys.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "espSys.h"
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
/* cCoreSave.h */
struct CORE_SAVE { u8 a[0x14]; u32 m_Flag; };
class cCoreSave { public:
    int getCostumeNo();
    void setCostumeNo(u8 no);
    int GetOliviaCostumeNo();
    CORE_SAVE *m_pSave;
};
extern cCoreSave CoreSave;
/* cEmManage.h */
class cEm00 { public: void offSunglass(bool a); };
class cEmManage { public: cEm00 *GetEm(u8 no); u8 a[4]; };
extern cEmManage g_EmManage;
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
/* classFADE.h */
class classFADE { public: void start(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f); u8 x[0x28]; };
extern classFADE Fade;
/* setScrollFlagScrollLayer.h */
void displayScrollLayer(u32 layer, bool on);
void setAlphaScrollLayer(u32 layer, f32 alpha);
cGameObj *Getplayer();
inline void setPosAng(cGameObj *obj, const cVec &pos, f32 angY) {
    obj->setPos(pos);
    obj->setRot(cVec(0.0f, angY, 0.0f));
}
/* stand-ins: end */

class cR806 {
public:
    static void checkEvent32();
    static void checkBattle();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR806 *pRoom;

void R806Init() {
    pRoom = new cR806;
    Cockpit->m_BossBar.roomInit();
    if (!(CoreSave.m_pSave->m_Flag & 0x10000)) {
        Sce()->taskExec(cR806::checkEvent32, -1);
    } else {
        Sce()->taskExec(cR806::checkBattle, -1);
    }
    if (CoreSave.GetOliviaCostumeNo() == 0) {
        displayScrollLayer(30, true);
        displayScrollLayer(31, false);
    } else {
        displayScrollLayer(30, false);
        displayScrollLayer(31, true);
    }
}

void R806Move() {
}

void cR806::checkEvent32() {
    while (g_SceAt.isHit(0, SCE_HIT_0) != 1) {
        Sce()->sleep(1);
    }
    displayScrollLayer(30, false);
    displayScrollLayer(31, false);
    Event.playStartWait(0x32);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    CoreSave.m_pSave->m_Flag |= 0x10000;
    setPosAng(Getplayer(), cVec(-0.02f, 2.72f, -7.12f), 0.11f);
    cEmWrap boss(0);
    g_EmSet.setEm(boss.m_No);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(cR806::checkBattle, -1);
    Sce()->exit();
}

void cR806::checkBattle() {
    if (CoreSave.GetOliviaCostumeNo() == 0) {
        displayScrollLayer(30, true);
        displayScrollLayer(31, false);
    } else {
        displayScrollLayer(30, false);
        displayScrollLayer(31, true);
    }
    Snd.SetBgmState(BGM_STATE_1);
    SetEffect(eEffDataType_1, eEffId_1, 0, 0, -1, (cObj *)0xffffffff);
    int se = Snd.SeCall(SE_BLK_2, 0x109, -1, -1, 0, 0);
    cEmWrap boss(0);
    while (boss.GetVital() > boss.GetVitalMax() / 2) {
        Sce()->sleep(1);
    }
    KillEffect(eEffDataType_1, eEffId_1, (eEspEraseMode)2);
    if (se != 0) {
        Snd.SeStop((eSndId)se);
    }
    Event.playStartWait(0x8a);
    SetEffect(eEffDataType_1, eEffId_1, 0, 0, -1, (cObj *)0xffffffff);
    Snd.SeCall(SE_BLK_2, 0x109, -1, -1, 0, 0);
    if (g_EmManage.GetEm(boss.m_No)) {
        g_EmManage.GetEm(boss.m_No)->offSunglass(true);
    }
    Cockpit->m_BossBar.m_B8 = 8;
    Snd.SetBgmState(BGM_STATE_2);
    while (boss.isDead() != 1) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Fade.start(0, 10, 0, 0, 0xFF000000, 30);
    Sce()->sleep(30);
    switch (CoreSave.getCostumeNo()) {
    case 0:
    default:
        CoreSave.setCostumeNo(1);
        break;
    case 2:
        CoreSave.setCostumeNo(3);
        break;
    case 4:
        CoreSave.setCostumeNo(5);
        break;
    case 6:
        CoreSave.setCostumeNo(7);
        break;
    }
    if (!(bitCk(Sys.m_Flag58c, 0x35))) {
        Sce()->beginRoomJump(0x801, cVec(0.23f, 2.72f, 5.35f), 3.1f, 1, 0, 1);
    }
    Sce()->exit();
}
