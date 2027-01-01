#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCoreSave.h"
#include "cEma2.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOm4f.h"
#include "cOm53.h"
#include "cOm5a.h"
#include "cOmDoor.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_DOOR = 1,
    JUMP_BACK = 2 /* to r301 */
};

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000,
    MESS_UNLOCKED = 0x1001
};

/* A house with two double doors: enemies come out of them and later up with the lift. A lever opens the way to the
   next room. */
class cR304 {
public:
    cOm53 *m_pLift; /* 0x0 */
    int m_EmNum;    /* 0x4 how many enemies the room has had so far */
};

/* the numbers of the bits in the flags of the room */
enum {
    ROOM_BIT_LIFT = 31,
    ROOM_BIT_DOORS = 30
};
enum {
    ROOM_FLAG_LIFT = 1 << ROOM_BIT_LIFT,  /* the enemies on the lift came */
    ROOM_FLAG_DOORS = 1 << ROOM_BIT_DOORS /* the enemies behind the doors came */
};

/* the bits of Sys.m_RoomWorkFlag: where the player came in */
enum {
    WORK_FLAG_START = 31,
    WORK_FLAG_CHECK_POINT = 30,
    WORK_FLAG_BACK = 29 /* from the next room */
};

/* the free words of the room */
enum {
    FREE_DEAD_NUM = 0 /* how many enemies are dead */
};

enum {
    AT_1 = 1,
    AT_LIFT = 2,
    AT_DOOR_A = 3, /* where the enemies behind the doors go to */
    AT_DOOR_B = 4,
    AT_BACK = 5,
    AT_ESCAPE_0 = 6,
    AT_ESCAPE_1 = 7,
    AT_START = 8,
    AT_CHECK_POINT = 9,
    AT_NEXT_EM = 10
};

enum {
    EM_RUNNER_0 = 9,
    EM_RUNNER_1 = 15,
    DOORS_DEAD_NUM = 8, /* so many must be dead */
    LIFT_EM_NUM = 6     /* fewer enemies than this must live */
};

static cR304 *pRoom;
inline cR304 *&Room() { return pRoom; }

static int getEmNum();
static void taskCountDead();
static void taskCheckStart();
static void taskStart();
static void taskCheckPoint();
static void taskBack();
static void taskLift();
static void taskDoors();
static void taskSetBackEm();
static void taskNextEm();
static void setDoorA(int isOpen, int isScene);
static void setDoorB(int isOpen, int isScene);
static void taskLever();
static void taskLockedDoor();

void R304Init() {
    Room() = new cR304;
    cOm53 *pLift = (cOm53 *)CreateObj(OBJ_ID_OM53, OBJ_ID_NONE);
    Room()->m_pLift = pLift;
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_DOOR));
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_BACK));
    g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)taskLockedDoor, 0, AREA_TRG_NONE);
    Sce()->taskExec(taskCountDead, -1);
    Sce()->taskExec(taskCheckStart, -1);
    cOmBase *pRoof = objbaseArray.SearchOM("yane1");
    if (pRoof) {
        pRoof->m_BreakEffType = eEffDataType_Room;
        pRoof->m_BreakEffId = eEffId_1;
    }
    pRoof = objbaseArray.SearchOM("yane2");
    if (pRoof) {
        pRoof->m_BreakEffType = eEffDataType_Room;
        pRoof->m_BreakEffId = eEffId_2;
    }
}

void R304Move() {
}

static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true &&
            pEm->m_HpBarType != 1) {
            num++;
        }
    }
    return num;
}

/* keeps the number of the dead enemies in the saved words of the room */
static void taskCountDead() {
    Sce()->sleep(1);
    Room()->m_EmNum = getEmNum() + g_RoomSave.getFree(FREE_DEAD_NUM);
    while (1) {
        g_RoomSave.getFree(FREE_DEAD_NUM) = Room()->m_EmNum - getEmNum();
        Sce()->sleep(1);
    }
}

/* where did the player come in? */
static void taskCheckStart() {
    Sce()->sleep(1);
    g_SceAt.SetEnable(AT_START);
    g_SceAt.SetEnable(AT_CHECK_POINT);
    g_SceAt.SetEnable(AT_BACK);
    while (1) {
        if (g_SceAt.isHit(AT_START, SCE_HIT_IN)) {
            bitOn(&Sys.m_RoomWorkFlag, WORK_FLAG_START);
            Sce()->taskExec(taskStart, -1);
            break;
        }
        if (g_SceAt.isHit(AT_CHECK_POINT, SCE_HIT_IN)) {
            bitOn(&Sys.m_RoomWorkFlag, WORK_FLAG_CHECK_POINT);
            Sce()->taskExec(taskCheckPoint, -1);
            break;
        }
        if (g_SceAt.isHit(AT_BACK, SCE_HIT_IN)) {
            bitOn(&Sys.m_RoomWorkFlag, WORK_FLAG_BACK);
            g_SceAt.SetDisable(AT_1);
            Sce()->taskExec(taskBack, -1);
            break;
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_START);
    g_SceAt.SetDisable(AT_CHECK_POINT);
    g_SceAt.SetDisable(AT_BACK);
    Sce()->exit();
}

static void taskStart() {
    Sce()->sleep(1);
    setDoorA(0, 0);
    setDoorB(0, 0);
    Sce()->taskExec(taskLift, -1);
    Sce()->taskExec(taskDoors, -1);
    Sce()->taskExec(taskLever, -1);
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ESCAPE_0, pos);
        cEma2 *pRunner = (cEma2 *)g_EmManage.GetEm(EM_RUNNER_0);
        if (pRunner) {
            pRunner->SetEscPos(pos);
        }
    }
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ESCAPE_1, pos);
        cEma2 *pRunner = (cEma2 *)g_EmManage.GetEm(EM_RUNNER_1);
        if (pRunner) {
            pRunner->SetEscPos(pos);
        }
    }
    Sce()->exit();
}

static void taskCheckPoint() {
    Sce()->sleep(1);
    setDoorA(0, 0);
    setDoorB(0, 0);
    Sce()->taskExec(taskLift, -1);
    Sce()->taskExec(taskDoors, -1);
    Sce()->taskExec(taskLever, -1);
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ESCAPE_0, pos);
        cEmWrap runner(EM_RUNNER_0);
        runner.setPos(pos);
    }
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ESCAPE_1, pos);
        cEmWrap runner(EM_RUNNER_1);
        runner.SetEscPos(pos);
        runner.StartEscape();
    }
    Sce()->exit();
}

static void taskBack() {
    Sce()->sleep(1);
    setDoorA(1, 0);
    setDoorB(1, 0);
    Sce()->taskExec(taskSetBackEm, -1);
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ESCAPE_0, pos);
        cEma2 *pRunner = (cEma2 *)g_EmManage.GetEm(EM_RUNNER_0);
        if (pRunner) {
            pRunner->SetEscPos(pos);
        }
    }
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ESCAPE_1, pos);
        cEma2 *pRunner = (cEma2 *)g_EmManage.GetEm(EM_RUNNER_1);
        if (pRunner) {
            pRunner->SetEscPos(pos);
        }
    }
    cOm5a *pDoor = (cOm5a *)objbaseArray.SearchOM("door00");
    if (pDoor) {
        pDoor->setCloseFix();
        pDoor->setFaceClose();
    }
    Sce()->exit();
}

/* the lift brings three enemies when the player comes there and few of the others live */
static void taskLift() {
    Sce()->sleep(1);
    if (!Room()->m_pLift) {
        Sce()->exit();
    }
    Room()->m_pLift->Initialize();
    Room()->m_pLift->m_pPos->set(19.7f, 10.0f, -100.0f);
    Room()->m_pLift->m_Rot.set(0.0f, PI * 1.5f, 0.0f);
    while (1) {
        if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_DOORS) && (u32)getEmNum() < LIFT_EM_NUM && g_SceAt.isHit(AT_LIFT, SCE_HIT_IN)) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    if (Room()->m_pLift) {
        Room()->m_pLift->setRiseWaitTime(90);
        Room()->m_pLift->setGetOnEm(10);
        Room()->m_pLift->setGetOnEm(11);
        Room()->m_pLift->setGetOnEm(12);
        Room()->m_EmNum++;
        Room()->m_EmNum++;
        Room()->m_EmNum++;
        Room()->m_pLift->setGetOffEm(3);
        Sce()->setCam("A03");
        Sce()->waitCam();
    }
    Sce()->endSoftEvent();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LIFT;
    Sce()->exit();
}

static void taskDoors() {
    if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_CHECK_POINT)) {
        while (g_RoomSave.getFree(FREE_DEAD_NUM) < DOORS_DEAD_NUM) {
            Sce()->sleep(1);
        }
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOORS;
        cVec pos;
        g_SceAt.SetEnable(AT_CHECK_POINT);
        g_SceAt.getCenterPos(AT_CHECK_POINT, pos);
        g_SceAt.SetDisable(AT_CHECK_POINT);
        cVec ang(0.0f, RAD(-85.0f), 0.0f);
        SaveManager()->setCheckPoint(false, &pos, &ang);
    }
    Sce()->sleep(5);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    {
        cEmWrap em0(19);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        cEmWrap em1(23);
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
        setDoorA(1, 1);
        cVec pos;
        g_SceAt.getCenterPos(AT_DOOR_A, pos);
        em0.setGoto(pos, EM00_GOTO_4, 0, 60.0f);
        em1.setGoto(pos, EM00_GOTO_4, 0, 60.0f);
        em0.SetKeepPos(pos);
        em0.setSuspend(false);
        em1.SetKeepPos(pos);
        em1.setSuspend(false);
        cEmBase *pEm = g_EmManage.GetEm(em0.m_No);
        Snd.SeCall(SE_BLK_ROOM, 50, *pEm, 0, 0, 0, 0);
        Sce()->setCam("A00");
        Sce()->waitCam();
    }
    {
        cEmWrap em0(0);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        setDoorB(1, 1);
        cVec pos;
        g_SceAt.getCenterPos(AT_DOOR_B, pos);
        em0.setGoto(pos, EM00_GOTO_4, 0, 60.0f);
        em0.SetKeepPos(pos);
        em0.setSuspend(false);
        cEmBase *pEm = g_EmManage.GetEm(em0.m_No);
        Snd.SeCall(SE_BLK_ROOM, 52, *pEm, 0, 0, 0, 0);
        Sce()->setCam("A01");
        Sce()->waitCam();
    }
    cEmWrap em0(3);
    g_EmSet.setEm(em0.m_No);
    em0.StartAction();
    Room()->m_EmNum++;
    cEmWrap em1(1);
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    Room()->m_EmNum++;
    cEmWrap em2(2);
    g_EmSet.setEm(em2.m_No);
    em2.StartAction();
    Room()->m_EmNum++;
    cEmWrap em3(6);
    g_EmSet.setEm(em3.m_No);
    em3.StartAction();
    Room()->m_EmNum++;
    Sce()->endSoftEvent();
    Sce()->exit();
}

static void taskSetBackEm() {
    cEmWrap em0(21);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    cEmWrap em1(22);
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    Sce()->exit();
}

/* two more enemies behind the door that the lever opened */
static void taskNextEm() {
    while (!g_SceAt.isHit(AT_NEXT_EM, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    cEmWrap em0(4);
    g_EmSet.setEm(em0.m_No);
    em0.StartAction();
    Room()->m_EmNum++;
    cEmWrap em1(5);
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    Room()->m_EmNum++;
    Sce()->exit();
}

/* isScene: with a sound, and the wings turn slowly */
static void setDoorA(int isOpen, int isScene) {
    cOmDoor *pDoorL = (cOmDoor *)objbaseArray.SearchOM("door03");
    cOmDoor *pDoorR = (cOmDoor *)objbaseArray.SearchOM("door02");
    if (pDoorL && pDoorR) {
        if (isOpen) {
            pDoorL->setLock(false);
            pDoorL->setOpen(DOOR_OPEN_PLUS, !isScene);
            pDoorL->setLock(true);
            pDoorR->setLock(false);
            pDoorR->setOpen(DOOR_OPEN_MINUS, !isScene);
            pDoorR->setLock(true);
            if (isScene) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_TURN, *pDoorL, 0, 0, 0, 0);
            }
        } else {
            pDoorL->setLock(false);
            pDoorL->setClose(false);
            pDoorL->setLock(true);
            pDoorR->setLock(false);
            pDoorR->setClose(false);
            pDoorR->setLock(true);
        }
    }
}

static void setDoorB(int isOpen, int isScene) {
    cOmDoor *pDoorL = (cOmDoor *)objbaseArray.SearchOM("door01");
    cOmDoor *pDoorR = (cOmDoor *)objbaseArray.SearchOM("door04");
    if (pDoorL && pDoorR) {
        if (isOpen) {
            pDoorL->setLock(false);
            pDoorL->setOpen(DOOR_OPEN_PLUS, !isScene);
            pDoorL->setLock(true);
            pDoorR->setLock(false);
            pDoorR->setOpen(DOOR_OPEN_MINUS, !isScene);
            pDoorR->setLock(true);
            if (isScene) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_TURN, *pDoorR, 0, 0, 0, 0);
            }
        } else {
            pDoorL->setLock(false);
            pDoorL->setClose(false);
            pDoorL->setLock(true);
            pDoorR->setLock(false);
            pDoorR->setClose(false);
            pDoorR->setLock(true);
        }
    }
}

/* the camera shows the door that the lever opened */
static void taskLever() {
    cOm4f *pLever = (cOm4f *)objbaseArray.SearchOM("lever1");
    cOm5a *pDoor = (cOm5a *)objbaseArray.SearchOM("door00");
    if (!pLever || !pDoor) {
        Sce()->exit();
    }
    if (bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_BACK)) {
        pLever->setLock(false);
        pLever->setOpenFix();
        pLever->setLock(true);
        pDoor->setOpenFix();
        pDoor->setFaceOpen();
        Sce()->exit();
    } else {
        pLever->setOpenCloseRot(0.0f, -PI / 3.0f);
        pLever->setCloseFix();
        pDoor->setCloseFix();
        pDoor->setFaceClose();
    }
    while (!pLever->isOpen()) {
        Sce()->sleep(1);
    }
    pLever->setLock(true);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    Sce()->sleep(30);
    pDoor->setFaceOpen();
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->taskExec(taskNextEm, -1);
    Sce()->exit();
}

static void taskLockedDoor() {
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
        Sce()->endSoftEvent();
        Sce()->exit();
    }
    CoreSave.setKeyNum(0);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED, (const char *)0, false, 0, 1);
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR));
    Sce()->exit();
}
