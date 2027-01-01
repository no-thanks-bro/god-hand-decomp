#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGame.h"
#include "cObj.h"
#include "cOmSub.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "vec.h"

/* layers of the scenery */
enum {
    LAYER_SLOPE = 1,
    LAYER_NO_SLOPE = 2 /* what stands there before */
};

/* the battle on the slope: at half of his strength the enemy ends it, and the way out opens */
class cR406 {
public:
    static void checkBattle();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR406 *pRoom;

void R406Init() {
    pRoom = new cR406;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        getCockpit()->m_BossBar.roomInit();
        Sce()->taskExec(cR406::checkBattle, -1);
    } else {
        g_CollScr.SetCollEnable("stextw", false);
        g_CollScr.SetCollEnable("stentw", false);
    }
}

void R406Move() {
}

void cR406::checkBattle() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Getplayer()->setPosAng(cVec(0.81f, 5.0f, 0.52f), -1.51f);
        Event.playStartWait(0x17);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    displayScrollLayer(LAYER_SLOPE, false);
    Snd.SetBgmState(BGM_STATE_1);
    cEmWrap boss(0);
    while (boss.GetVital() > boss.GetVitalMax() / 2) {
        Sce()->sleep(1);
    }
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_UNPLAYABLE);
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_ACT_BTN);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_SCE_AT);
    Game.m_NoSubScrTime = 90;
    Getplayer()->m_MutekiTime = 90.0f;
    Sys.m_SpeedRate = 0.1f;
    bitOn(Sys.m_Flag5e4[0], 17);
    Sce()->sleep(75);
    Sys.m_SpeedRate = 1.0f;
    bitOff(Sys.m_Flag5e4[0], 17);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    getCockpit()->m_BossBar.m_Flag &= ~cCockBossBar::FLAG_SHOW;
    Event.playStartWait(0x18);
    Snd.SetBgmState(BGM_STATE_0);
    displayScrollLayer(LAYER_NO_SLOPE, false);
    cObj *pSlope0 = scrArray.SearchScroll("Slope0");
    cObj *pSlope1 = scrArray.SearchScroll("Slope1");
    displayScrollLayer(LAYER_SLOPE, true);
    if (pSlope0 && pSlope1) {
        cOmSub sub0;
        cOmSub sub1;
        cVec move(0.0f, -5.0f, 0.0f);
        sub0.initMove1_pos(pSlope0, -1, 100, move, 0.2f, 0.2f);
        sub1.initMove1_pos(pSlope1, -1, 100, move, 0.2f, 0.2f);
        sub0.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
        sub1.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
        sub0.setReverse(true);
        sub1.setReverse(true);
        while (1) {
            int moving0 = sub0.move();
            int moving1 = sub1.move();
            if (!moving0 && !moving1) {
                break;
            }
            Sce()->sleep(1);
        }
    }
    g_CollScr.SetCollEnable("stextw", false);
    g_CollScr.SetCollEnable("stentw", false);
    Sce()->exit();
}
