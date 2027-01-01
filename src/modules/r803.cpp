#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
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
    MESS_NOSTALGIA = 0x1000
};

/* a battle; when it is won, a message stands where the leader died and the door opens */
class cR803 {
public:
    int getEmNum();
    static void checkBattle();

    cSceAtUnit m_Mess; /* 0x00 */
};

enum {
    ROOM_FLAG_CLEAR = 0x80000000,  /* the battle has begun: it is not fought again */
    ROOM_FLAG_OPENING = 0x40000000 /* the enemies were shown */
};

/* number of a bit of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_LEADER_COMES = 31 /* one of the two others is dead: the leader goes to the player */
};

static cR803 *pRoom;
inline cR803 *&Room() { return pRoom; }

void R803Init() {
    Room() = new cR803;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->taskExec(cR803::checkBattle, -1);
    }
}

void R803Move() {
}

void cR803::checkBattle() {
    Snd.SetBgmState(BGM_STATE_1);
    cEmWrap boss(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        Sce()->startSoftEvent(SOFT_EVENT_0);
        g_EmSet.setEm(boss.m_No);
        boss.setSuspend(false);
        g_EmSet.setEm(em1.m_No);
        em1.setSuspend(false);
        g_EmSet.setEm(em2.m_No);
        em2.setSuspend(false);
        Snd.SeCall(SE_BLK_ROOM, 60, -1, -1, 0, 0);
        Sce()->setCam("A00");
        Sce()->waitCam();
        Sce()->endSoftEvent();
        g_EmSet.updateSetDataAppPattern(0, 1);
        cVec pos;
        pos = em1.getPos();
        pos.x += 0.5f;
        g_EmSet.updateSetDataPos(1, pos);
        g_EmSet.updateSetDataAppPattern(1, 0);
        pos = em1.getPos();
        pos.x += 0.5f;
        g_EmSet.updateSetDataPos(2, pos);
        g_EmSet.updateSetDataAppPattern(2, 0);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    em1.StartAction();
    em2.StartAction();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    getCockpit()->m_MiddleBoss.roomInit();
    while (1) {
        if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_LEADER_COMES) && (em1.isDead() == true || em2.isDead() == true)) {
            bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_LEADER_COMES);
            boss.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        }
        if (!Room()->getEmNum()) {
            break;
        }
        Sce()->sleep(1);
    }
    Snd.SetBgmState(BGM_STATE_0);
    cVec pos = boss.getPos();
    Room()->m_Mess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
    Room()->m_Mess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    Room()->m_Mess.m_Mess.m_MessNo = MESS_NOSTALGIA;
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

int cR803::getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}
