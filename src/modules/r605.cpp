#include <new>

#include "cCockpit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cModel.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "setScrollFlagScrollLayer.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_DOOR = 1
};

/* layers of the scenery */
enum {
    LAYER_CLEAR = 10
};

/* the texts of the room */
enum {
    MESS_STOPPED = 0x1000,
    MESS_WRONG_GAME = 0x1001
};

/* a battle in the dark: when it is won, the lamp is on, a message stands where the enemy died and the door opens */
class cR605 {
public:
    cSceAtUnit m_Mess; /* 0x00 */
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR605 *pRoom;
inline cR605 *&Room() { return pRoom; }

static void taskBattle();
static void taskDoor();

void R605End();

void R605Init() {
    Room() = new cR605;
    Snd.SetBgmState(BGM_STATE_1);
    getCockpit()->m_MiddleBoss.roomInit();
    g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)taskDoor, 0, AREA_TRG_NONE);
    Sce()->taskExec(taskBattle, -1);
    Sce()->SetRoomExitFunc((void *)R605End, 0);
}

void R605Move() {
}

void R605End() {
}

static void taskBattle() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Sce()->waitEventStartOk();
        Event.playStartWait(0x6B);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    displayScrollLayer(LAYER_CLEAR, false);
    cModel *pLamp = (cModel *)scrArray.SearchScroll("EV_lamp");
    if (pLamp) {
        pLamp->getMeshPtr(0)->m_Flag &= ~MESH::NO_DISP;
        pLamp->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    cEmWrap em(0);
    em.setDropItem(OBJ_ID_ITEM_GOLD_3D2);
    while (!em.isDead()) {
        Sce()->sleep(1);
    }
    Snd.SetBgmState(BGM_STATE_0);
    displayScrollLayer(LAYER_CLEAR, true);
    pLamp = (cModel *)scrArray.SearchScroll("EV_lamp");
    if (pLamp) {
        pLamp->getMeshPtr(0)->m_Flag &= ~MESH::NO_DISP;
        pLamp->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR));
    cVec pos = em.getPos();
    Room()->m_Mess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
    Room()->m_Mess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    Room()->m_Mess.m_Mess.m_MessNo = MESS_WRONG_GAME;
    g_SceAt.addUnitData(&Room()->m_Mess, SCE_PRIORITY_1, 0, -1);
    Sce()->exit();
}

/* the door before the enemy is dead */
static void taskDoor() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->execUpCut(MESS_STOPPED, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    Sce()->exit();
}
