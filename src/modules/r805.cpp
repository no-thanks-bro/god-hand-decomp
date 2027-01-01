#include <new>

#include "cCockpit.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_EXIT = 1
};

/* layers of the scenery */
enum {
    LAYER_BATTLE = 3
};

/* the texts of the room */
enum {
    MESS_NINJA = 0x1000
};

/* a battle; when it is won, a message stands where the leader died and the door opens */
class cR805 {
public:
    int getEmNum();
    static void checkBattle();

    cSceAtUnit m_Mess; /* 0x00 */
};

enum {
    ROOM_FLAG_CLEAR = 0x80000000,  /* the battle has begun: it is not fought again */
    ROOM_FLAG_OPENING = 0x40000000 /* the enemies were shown */
};

static cR805 *pRoom;
inline cR805 *&Room() { return pRoom; }

void R805Init() {
    Room() = new cR805;
    getCockpit()->m_MiddleBoss.roomInit();
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->taskExec(cR805::checkBattle, -1);
    }
}

void R805Move() {
}

void cR805::checkBattle() {
    Snd.SetBgmState(BGM_STATE_1);
    cEmWrap boss(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Snd.SeCall(SE_BLK_ROOM, 60, -1, -1, 0, 0);
        Sce()->setCam("A00");
        Sce()->sleep(60);
        g_EmSet.setEm(boss.m_No);
        boss.setSuspend(false);
        g_EmSet.setEm(em1.m_No);
        em1.setSuspend(false);
        g_EmSet.setEm(em2.m_No);
        em2.setSuspend(false);
        Sce()->waitCam();
        Sce()->endSoftEvent();
        g_EmSet.updateSetDataPos(0, boss.getPos());
        g_EmSet.updateSetDataAppPattern(0, 0);
        g_EmSet.updateSetDataPos(1, em1.getPos());
        g_EmSet.updateSetDataAppPattern(1, 0);
        g_EmSet.updateSetDataPos(2, em2.getPos());
        g_EmSet.updateSetDataAppPattern(2, 0);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    boss.StartAction();
    em1.StartAction();
    em2.StartAction();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    while (Room()->getEmNum()) {
        Sce()->sleep(1);
    }
    Snd.SetBgmState(BGM_STATE_0);
    cVec pos = boss.getPos();
    Room()->m_Mess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
    Room()->m_Mess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    Room()->m_Mess.m_Mess.m_MessNo = MESS_NINJA;
    g_SceAt.addUnitData(&Room()->m_Mess, SCE_PRIORITY_1, 0, -1);
    Sce()->sleep(30);
    f32 alpha = 1.0f;
    do {
        alpha -= 0.02f;
        setAlphaScrollLayer(LAYER_BATTLE, alpha);
        Sce()->sleep(1);
    } while (alpha > 0.1f);
    displayScrollLayer(LAYER_BATTLE, false);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    Sce()->exit();
}

int cR805::getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}
