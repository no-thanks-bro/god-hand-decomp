#include <new>

#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cEmManage.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOl26.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "r6xx.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_EXIT = 1
};

/* the areas of the room */
enum {
    AT_EXIT_0 = 0,
    AT_GATE = 1,
    AT_EXIT_1 = 2,
    AT_EXIT_2 = 3
};

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000,
    MESS_UNLOCKED = 0x1001,
    MESS_BOSS = 0x1002 /* one for each of the five */
};

/* a battle with five enemies; the last one leaves the key of the gate, and each one a message */
enum {
    EM_NUM = 5
};

class cR603 {
public:
    cSceAtUnit m_Mess[EM_NUM]; /* 0x000 */
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR603 *pRoom;
inline cR603 *&Room() { return pRoom; }

static void taskBattle();
static void taskGate();
static void taskExit();

void R603End();

void R603Init() {
    Room() = new cR603;
    Snd.SetBgmState(BGM_STATE_1);
    getCockpit()->m_MiddleBoss.roomInit();
    g_SceAt.AtDataSet_exec(AT_GATE, -1, (void *)taskGate, 0, AREA_TRG_NONE);
    Sce()->taskExec(taskExit, -1);
    Sce()->taskExec(taskBattle, -1);
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    Sce()->SetRoomExitFunc((void *)R603End, 0);
}

void R603Move() {
}

void R603End() {
}

static void taskBattle() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Sce()->waitEventStartOk();
        Event.playStartWait(0x6C);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    cEmWrap em[EM_NUM] = {0, 1, 2, 3, 4};
    for (u32 i = 0; i < EM_NUM; i++) {
        em[i].StartAction();
        em[i].setDropItem(OBJ_ID_ITEM_NONE);
    }
    int last = getLastedDie(em, EM_NUM);
    g_EmManage.CreateItem(em[last].getPos(), OBJ_ID_ITEM_KEY, 0);
    for (u32 i = 0; i < EM_NUM; i++) {
        cVec pos = em[i].getPos();
        Room()->m_Mess[i].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
        Room()->m_Mess[i].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        Room()->m_Mess[i].m_Mess.m_MessNo = MESS_BOSS + i;
        g_SceAt.addUnitData(&Room()->m_Mess[i], SCE_PRIORITY_1, 0, -1);
    }
    Snd.SetBgmState(BGM_STATE_0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Sce()->exit();
}

static void taskGate() {
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED, (const char *)0, false, 0, 1);
    CoreSave.setKeyNum(CoreSave.getKeyNum() - 1);
    g_SceAt.SetDisable(AT_GATE);
    cOl26 *pGate = (cOl26 *)objbaseArray.SearchOM("gate");
    if (pGate) {
        pGate->setOpen();
        while (!pGate->isOpen()) {
            Sce()->sleep(1);
        }
    }
    g_CollScr.SetCollEnable("EX_WAL01", false);
    Sce()->exit();
}

static void taskExit() {
    while (!g_SceAt.isHit(AT_EXIT_0, SCE_HIT_IN) && !g_SceAt.isHit(AT_EXIT_1, SCE_HIT_IN) && !g_SceAt.isHit(AT_EXIT_2, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_EXIT_0);
    Event.playStartWait(0x6F);
    Sce()->beginRoomJump(JUMP_EXIT, 0, 0, 0);
    Sce()->exit();
}
