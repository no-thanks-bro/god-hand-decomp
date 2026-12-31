#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cHeatSys.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "objId.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"

class cR801 {
public:
    static void checkBattle();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000 /* the opening scene was shown */
};

static cR801 *pRoom;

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
    getCockpit()->m_LastBossBar.roomInit();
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
        getCockpit()->m_Scroll.OnScroll(0x18, 0);
        setHp(Getplayer(), Getplayer()->m_HpMax);
        g_HeatSys.SetHeatGage(g_HeatSys.m_HeatGageMax);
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
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE)) {
        Sce()->beginRoomJump(0x23, *Getplayer()->getPos(), Getplayer()->getRot()->y, 0, 0, 1);
    }
    Sce()->exit();
}
