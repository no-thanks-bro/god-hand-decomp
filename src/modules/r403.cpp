#include <new>

#include "cCockpit.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "objId.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"

/* the areas of the room */
enum {
    AT_BATTLE = 0
};

/* the ways out of the room */
enum {
    JUMP_EXIT = 1
};

/* layers of the scenery */
enum {
    LAYER_BATTLE = 3
};

class cR403 {
public:
    static void checkBattle();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR403 *pRoom;

void R403Init() {
    pRoom = new cR403;
    getCockpit()->m_MiddleBoss.roomInit();
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->taskExec(cR403::checkBattle, -1);
    }
}

void R403Move() {
}

void cR403::checkBattle() {
    displayScrollLayer(LAYER_BATTLE, false);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        while (g_SceAt.isHit(AT_BATTLE, SCE_HIT_IN) != true) {
            Sce()->sleep(1);
        }
        while (!Sce()->isEventStartOk()) {
            Sce()->sleep(1);
        }
        Event.playStartWait(0x4A);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        Getplayer()->setPosAng(cVec(-0.92f, 0.0f, 1.99f), 3.1f);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    getCockpit()->m_MiddleBoss.m_Flag |= cCockMiddleBoss::FLAG_SHOW;
    Snd.SetBgmState(BGM_STATE_1);
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    em0.setDropItem(OBJ_ID_ITEM_GOLD_200);
    em1.setDropItem(OBJ_ID_ITEM_GOLD_500);
    em2.setDropItem(OBJ_ID_ITEM_GOLD_1000);
    em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    displayScrollLayer(LAYER_BATTLE, true);
    f32 alpha = 0.1f;
    do {
        alpha += 0.04f;
        setAlphaScrollLayer(LAYER_BATTLE, alpha);
        Sce()->sleep(1);
    } while (alpha < 1.0f);
    setAlphaScrollLayer(LAYER_BATTLE, 1.0f);
    while (!(em0.isDead() == true && em1.isDead() == true && em2.isDead() == true && Sce()->isEventStartOk() == true)) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Snd.SetBgmState(BGM_STATE_0);
    Event.playStartWait(0x4B);
    f32 rest = 1.0f;
    do {
        rest -= 0.02f;
        setAlphaScrollLayer(LAYER_BATTLE, rest);
        Sce()->sleep(1);
    } while (rest > 0.1f);
    displayScrollLayer(LAYER_BATTLE, false);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    Sce()->exit();
}
