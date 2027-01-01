#include <new>

#include "cCockpit.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "classFADE.h"
#include "espSys.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_OPENING = 0
};

/* layers of the scenery */
enum {
    LAYER_OLIVIA_0 = 30, /* what she wears */
    LAYER_OLIVIA_1 = 31
};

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
    getCockpit()->m_BossBar.roomInit();
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_R806_OPENING)) {
        Sce()->taskExec(cR806::checkEvent32, -1);
    } else {
        Sce()->taskExec(cR806::checkBattle, -1);
    }
    if (CoreSave.GetOliviaCostumeNo() == OLIVIA_COSTUME_ORIGINAL) {
        displayScrollLayer(LAYER_OLIVIA_0, true);
        displayScrollLayer(LAYER_OLIVIA_1, false);
    } else {
        displayScrollLayer(LAYER_OLIVIA_0, false);
        displayScrollLayer(LAYER_OLIVIA_1, true);
    }
}

void R806Move() {
}

void cR806::checkEvent32() {
    while (g_SceAt.isHit(AT_OPENING, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    displayScrollLayer(LAYER_OLIVIA_0, false);
    displayScrollLayer(LAYER_OLIVIA_1, false);
    Event.playStartWait(0x32);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_R806_OPENING;
    Getplayer()->setPosAng(cVec(-0.02f, 2.72f, -7.12f), 0.11f);
    cEmWrap boss(0);
    g_EmSet.setEm(boss.m_No);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(cR806::checkBattle, -1);
    Sce()->exit();
}

void cR806::checkBattle() {
    if (CoreSave.GetOliviaCostumeNo() == OLIVIA_COSTUME_ORIGINAL) {
        displayScrollLayer(LAYER_OLIVIA_0, true);
        displayScrollLayer(LAYER_OLIVIA_1, false);
    } else {
        displayScrollLayer(LAYER_OLIVIA_0, false);
        displayScrollLayer(LAYER_OLIVIA_1, true);
    }
    Snd.SetBgmState(BGM_STATE_1);
    SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
    int se = Snd.SeCall(SE_BLK_ROOM, 265, -1, -1, 0, 0);
    cEmWrap boss(0);
    while (boss.GetVital() > boss.GetVitalMax() / 2) {
        Sce()->sleep(1);
    }
    KillEffect(eEffDataType_Room, eEffId_1, eEspEraseMode_Both);
    if (se != 0) {
        Snd.SeStop((eSndId)se);
    }
    Event.playStartWait(0x8A);
    SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
    Snd.SeCall(SE_BLK_ROOM, 265, -1, -1, 0, 0);
    if (g_EmManage.GetEm(boss.m_No)) {
        g_EmManage.GetEm(boss.m_No)->offSunglass(true);
    }
    getCockpit()->m_BossBar.m_NameNo = 8;
    Snd.SetBgmState(BGM_STATE_2);
    while (boss.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
    Sce()->sleep(30);
    switch (CoreSave.getCostumeNo()) {
    case COSTUME_ORIGINAL:
    default:
        CoreSave.setCostumeNo(COSTUME_ORIGINAL_END);
        break;
    case COSTUME_DEVIL_HAND:
        CoreSave.setCostumeNo(COSTUME_DEVIL_HAND_END);
        break;
    case COSTUME_KARATE:
        CoreSave.setCostumeNo(COSTUME_KARATE_END);
        break;
    case COSTUME_CARNIVAL:
        CoreSave.setCostumeNo(COSTUME_CARNIVAL_END);
        break;
    }
    if (!(bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE))) {
        Sce()->beginRoomJump(0x801, cVec(0.23f, 2.72f, 5.35f), 3.1f, 1, 0, 1);
    }
    Sce()->exit();
}
