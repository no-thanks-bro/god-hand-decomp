#include <new>

#include "cCockpit.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_DOOR = 1
};

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000,
    MESS_UNLOCKED = 0x1001,
    MESS_ZIPPER = 0x1003 /* on the back of the boss */
};

/* the enemy who dances: when he is dead, his key opens the door */
class cR303 {
public:
    cSceAtUnit m_Mess; /* 0x00 */
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_EM1 = 0x40000000      /* the second enemy has come */
};

static cR303 *pRoom;
inline cR303 *&Room() { return pRoom; }

static void openDoor();
static void startEvent3A();
static void checkDance();
static void checkBossDead();

void R303Init() {
    Room() = new cR303;
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_DOOR));
    g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)openDoor, 0, AREA_TRG_NONE);
    getCockpit()->m_MiddleBoss.roomInit();
    Snd.SetBgmState(BGM_STATE_1);
    Sce()->taskExec(startEvent3A, -1);
    Sce()->taskExec(checkBossDead, -1);
}

void R303Move() {
}

static void setKeyItem() {
    cEmWrap boss(0);
    boss.setDropItem(OBJ_ID_ITEM_KEY);
}

static void openDoor() {
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    CoreSave.setKeyNum(0);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED, (const char *)0, false, 0, 1);
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR));
    Sce()->exit();
}

static void startEvent3A() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING) {
        setKeyItem();
        Sce()->taskExec(checkDance, -1);
        Sce()->exit();
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(3);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Event.playStartWait(0x3A);
    setKeyItem();
    Sce()->taskExec(checkDance, -1);
    cVec pos(89.3f, 3.0f, -37.6f);
    cVec ang(0.0f, -RAD(169.0f), 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    Sce()->exit();
}

static void checkDance() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EM1) {
        Sce()->exit();
    }
    cEmWrap boss(0);
    cEm00 *pEm = g_EmManage.GetEm(boss.m_No);
    if (pEm) {
        while (!pEm->ckBananaDance()) {
            Sce()->sleep(1);
        }
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    boss.setSuspend(false);
    cVec pos = boss.getPos();
    cVec rot = boss.getRot();
    cVec camPos(83.4f, 3.0f, -50.7f);
    boss.setPos(camPos, RAD(20.0f));
    Sce()->setCam("A00");
    Sce()->waitCam();
    cEmWrap em1(1);
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    Sce()->setCam("A01");
    Sce()->waitCam();
    boss.setPos(pos, rot.y);
    Sce()->endSoftEvent();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EM1;
    Sce()->exit();
}

static void checkBossDead() {
    cEmWrap boss(0);
    while (boss.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Snd.SetBgmState(BGM_STATE_0);
    cVec pos = boss.getPos();
    Room()->m_Mess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
    Room()->m_Mess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    Room()->m_Mess.m_Mess.m_MessNo = MESS_ZIPPER;
    g_SceAt.addUnitData(&Room()->m_Mess, SCE_PRIORITY_1, 0, -1);
    Sce()->exit();
}
