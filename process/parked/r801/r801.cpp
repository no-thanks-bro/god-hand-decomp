/* r801, whole file: 3 of 4 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/.
   checkBattle: 98.9%, one register: the address of g_SaveManager at 0x3b8 gets $v0, needs $v1. Excluded: g_SaveManager without the reference, NULL or 0, a pointer to g_HeatSys, a loop for the
   six items. Next idea: $v0 is still in use after the last addGodItem: its return type, or an inline function around it. */
#include <new>

#include "types.h"
#include "bit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGameObj.h"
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
class cMatrix;
struct CORE_SAVE { u8 field_0x00[0x14]; u32 m_Flag; };
class cCoreSave {
public:
    void addGodItem(u8 no);
    void addKillEmNum();
    int GetOliviaCostumeNo();
    void setCostumeNo(u8 no);
    void translateSaveItem(u16 from, u16 to, const cMatrix &mtx);
    CORE_SAVE *m_pSave;
};
extern cCoreSave CoreSave;
class cHeatSys { public: void SetHeatGage(f32 v); f32 m_GageMax; u8 f[0x18]; };
extern cHeatSys g_HeatSys;
class cPlBase : public cGameObj { public: void setHp(s16 hp) { if (hp >= m_HpMax) { m_Hp = m_HpMax; } else { m_Hp = hp; } } };
cPlBase *Getplayer();
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
void KeyStop();
void Set_bg_mode(u32 a, u8 r, u8 g, u8 b);
void displayScrollLayer(u32 layer, bool on);
inline cCockpit *&CockpitRef() { return Cockpit; }
/* stand-ins: end */

class cR801 {
public:
    static void checkBattle();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000 /* the opening scene was shown */
};

static cR801 *pRoom;

extern const cMatrix ZeroMat;

/* what can be broken in this room and in room 0x806 */
static const char *omName[] = { "a1", "a2", "a3", "a4", "a5", "a6" };

void R801PreInit() {
    for (u32 i = 0; i < sizeof(omName) / sizeof(omName[0]); i++) {
        if (Sce()->isOmBreak(0x806, omName[i])) {
            Sce()->setOmBreak(omName[i]);
        }
    }
    CoreSave.translateSaveItem(0x801, 0x806, ZeroMat);
}

void R801Init() {
    pRoom = new cR801;
    CockpitRef()->m_LastBossBar.roomInit();
    Snd.SetBgmState(BGM_STATE_1);
    Sce()->taskExec(cR801::checkBattle, -1);
}

void R801Move() {
}

void cR801::checkBattle() {
    displayScrollLayer(30, false);
    displayScrollLayer(31, false);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Event.playStartWait(0x33);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        CockpitRef()->m_Scroll.OnScroll(0x18, 0);
        Getplayer()->setHp(Getplayer()->m_HpMax);
        g_HeatSys.SetHeatGage(g_HeatSys.m_GageMax);
        CoreSave.addGodItem(1);
        CoreSave.addGodItem(1);
        CoreSave.addGodItem(1);
        CoreSave.addGodItem(1);
        CoreSave.addGodItem(1);
        CoreSave.addGodItem(1);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    if (CoreSave.GetOliviaCostumeNo() == 0) {
        displayScrollLayer(30, true);
        displayScrollLayer(31, false);
    } else {
        displayScrollLayer(30, false);
        displayScrollLayer(31, true);
    }
    displayScrollLayer(1, false);
    displayScrollLayer(3, false);
    displayScrollLayer(2, true);
    cEmWrap boss(0);
    while (boss.GetVital() > 0) {
        Sce()->sleep(1);
    }
    CoreSave.addKillEmNum();
    displayScrollLayer(1, false);
    displayScrollLayer(3, true);
    displayScrollLayer(2, false);
    Event.playStartWait(0x34);
    displayScrollLayer(30, false);
    displayScrollLayer(31, false);
    CoreSave.setCostumeNo(0);
    if (!bitCk(Sys.m_Flag58c, 0x35)) {
        Sce()->beginRoomJump(0x23, *Getplayer()->getPos(), Getplayer()->getRot()->y, 0, 0, 1);
    }
    Sce()->exit();
}
