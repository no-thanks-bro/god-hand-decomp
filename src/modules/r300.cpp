#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEma2.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cObjPtrArrayWrapper.h"
#include "cOmb3.h"
#include "cOmDoor.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_DOOR = 1
};

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000,
    MESS_UNLOCKED = 0x1001
};

/* A yard with four spinning machines that go along rows of points. When enough enemies are dead a double door opens and
   more come out of it; one of the last ones has the key for the way out. */
class cR300 {
public:
    enum { PATH_A_NUM = 2, PATH_NUM = 4 };

    cVec m_PathA[PATH_A_NUM]; /* 0x000 the points of each machine */
    cOmb3 *m_pMachineA;       /* 0x020 */
    cVec m_PathB[PATH_NUM];   /* 0x030 */
    cOmb3 *m_pMachineB;       /* 0x070 */
    cVec m_PathC[PATH_NUM];   /* 0x080 */
    cOmb3 *m_pMachineC;       /* 0x0C0 */
    cVec m_PathD[PATH_NUM];   /* 0x0D0 */
    cOmb3 *m_pMachineD;       /* 0x110 */
    int m_EmNum;              /* 0x114 how many enemies the room has had so far */
};

/* the flags of the room */
enum {
    ROOM_FLAG_RUN = 0x40000000,       /* two enemies ran away from the player */
    ROOM_FLAG_MACHINE_A = 0x20000000, /* the machine is broken */
    ROOM_FLAG_MACHINE_B = 0x10000000,
    ROOM_FLAG_MACHINE_C = 0x08000000,
    ROOM_FLAG_MACHINE_D = 0x04000000,
    ROOM_FLAG_DOORS = 0x02000000,     /* the double door is open */
    ROOM_FLAG_LAST = 0x01000000,      /* the last part of the room, after its scene */
    ROOM_FLAG_KEY = 0x00800000        /* the way out was opened with the key */
};

/* the free words of the room */
enum {
    FREE_DEAD_NUM = 0 /* how many enemies are dead */
};

enum {
    AT_RUN = 2,
    AT_RUN_GOAL = 3,
    AT_BOSS_GOAL = 4,
    AT_LAST = 5,
    AT_DOORS_GOAL = 7,
    AT_PATH_A = 8, /* the first point of each machine */
    AT_PATH_B = 10,
    AT_PATH_C = 14,
    AT_PATH_D = 18
};

enum {
    LAYER_DOORS = 1, /* what is behind the double door */
    DOORS_DEAD_NUM = 7 /* so many must be dead */
};

static cR300 *pRoom;
inline cR300 *&Room() { return pRoom; }

static void setMachines();
static void taskMachines();
static void taskLockedDoor();
static void taskRun();
static void setLastEm();
static void taskLast();
static void taskBoss();
static void taskDoors();
static void setDoorEm0();
static void setDoorEm1();
static void setDoors(int isOpen, bool isFix);
static int getEmNum();
static void taskCountDead();

/* the enemies on a chair that is broken stand */
void R300PreInit() {
    if (Sce()->isOmBreak("chair2")) {
        g_EmSet.updateSetDataAppPattern(11, 0);
    }
    if (Sce()->isOmBreak("chair3")) {
        g_EmSet.updateSetDataAppPattern(10, 0);
    }
}

void R300Init() {
    Room() = new cR300;
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_DOOR));
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_KEY)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)taskLockedDoor, 0, AREA_TRG_NONE);
    }
    g_DataManager.loadWait(OBJ_ID_OMB3, RoomHeap, true);
    Sce()->taskExec(taskCountDead, -1);
    cEma2 *pRunner = (cEma2 *)g_EmManage.GetEm(14);
    if (pRunner) {
        cVec pos(42.0f, 0.1f, 156.0f);
        pRunner->SetEscPos(pos);
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_EXTRA_GAME_END)) {
        cEmWrap boss(0);
        boss.setDropItem(OBJ_ID_ITEM_KEY);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LAST;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LAST) {
        setDoorEm0();
        setDoorEm1();
        setMachines();
        cEmWrap boss(0);
        boss.setDropItem(OBJ_ID_ITEM_KEY);
        Sce()->taskExec(taskBoss, -1);
        setDoors(1, true);
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOORS)) {
        Sce()->taskExec(taskRun, -1);
        Sce()->taskExec(taskDoors, -1);
        Sce()->taskExec(taskLast, -1);
    } else {
        setDoorEm0();
        setDoorEm1();
        setDoors(1, true);
        Sce()->taskExec(taskLast, -1);
    }
    cOmBase *pRoof = objbaseArray.SearchOM("roof2");
    if (pRoof) {
        pRoof->m_BreakEffType = eEffDataType_Room;
        pRoof->m_BreakEffId = eEffId_1;
    }
    pRoof = objbaseArray.SearchOM("roof3");
    if (pRoof) {
        pRoof->m_BreakEffType = eEffDataType_Room;
        pRoof->m_BreakEffId = eEffId_2;
    }
    pRoof = objbaseArray.SearchOM("roof0");
    if (pRoof) {
        pRoof->m_BreakEffType = eEffDataType_Room;
        pRoof->m_BreakEffId = eEffId_3;
    }
    pRoof = objbaseArray.SearchOM("roof1");
    if (pRoof) {
        pRoof->m_BreakEffType = eEffDataType_Room;
        pRoof->m_BreakEffId = eEffId_4;
    }
}

void R300Move() {
}

/* those that are not broken yet */
static void setMachines() {
    if (!Room()) {
        return;
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_MACHINE_A)) {
        cOmb3 *pMachine = (cOmb3 *)CreateObj(OBJ_ID_OMB3, OBJ_ID_NONE);
        Room()->m_pMachineA = pMachine;
        if (Room()->m_pMachineA) {
            Room()->m_pMachineA->Initialize();
            g_SceAt.getCenterPos(AT_PATH_A, Room()->m_PathA[0]);
            g_SceAt.getCenterPos(AT_PATH_A + 1, Room()->m_PathA[1]);
            Room()->m_pMachineA->SetPointTbl(Room()->m_PathA, cR300::PATH_A_NUM);
            Room()->m_pMachineA->setPos(Room()->m_PathA[0]);
            Room()->m_pMachineA->SetNextPoint(1);
            Room()->m_pMachineA->m_Flag |= 1 << cOmb3::FLAG_TO_AND_FRO;
            Room()->m_pMachineA->m_DropItem = OBJ_ID_ITEM_NONE;
        }
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_MACHINE_B)) {
        cOmb3 *pMachine = (cOmb3 *)CreateObj(OBJ_ID_OMB3, OBJ_ID_NONE);
        Room()->m_pMachineB = pMachine;
        if (Room()->m_pMachineB) {
            Room()->m_pMachineB->Initialize();
            g_SceAt.getCenterPos(AT_PATH_B, Room()->m_PathB[0]);
            g_SceAt.getCenterPos(AT_PATH_B + 1, Room()->m_PathB[1]);
            g_SceAt.getCenterPos(AT_PATH_B + 2, Room()->m_PathB[2]);
            g_SceAt.getCenterPos(AT_PATH_B + 3, Room()->m_PathB[3]);
            Room()->m_pMachineB->SetPointTbl(Room()->m_PathB, cR300::PATH_NUM);
            Room()->m_pMachineB->setPos(Room()->m_PathB[0]);
            Room()->m_pMachineB->SetNextPoint(1);
            Room()->m_pMachineB->m_Flag |= 1 << cOmb3::FLAG_TO_AND_FRO;
            Room()->m_pMachineB->m_DropItem = OBJ_ID_ITEM_NONE;
        }
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_MACHINE_C)) {
        cOmb3 *pMachine = (cOmb3 *)CreateObj(OBJ_ID_OMB3, OBJ_ID_NONE);
        Room()->m_pMachineC = pMachine;
        if (Room()->m_pMachineC) {
            Room()->m_pMachineC->Initialize();
            g_SceAt.getCenterPos(AT_PATH_C, Room()->m_PathC[0]);
            g_SceAt.getCenterPos(AT_PATH_C + 1, Room()->m_PathC[1]);
            g_SceAt.getCenterPos(AT_PATH_C + 2, Room()->m_PathC[2]);
            g_SceAt.getCenterPos(AT_PATH_C + 3, Room()->m_PathC[3]);
            Room()->m_pMachineC->SetPointTbl(Room()->m_PathC, cR300::PATH_NUM);
            Room()->m_pMachineC->setPos(Room()->m_PathC[0]);
            Room()->m_pMachineC->SetNextPoint(1);
            Room()->m_pMachineC->m_Flag |= 1 << cOmb3::FLAG_TO_AND_FRO;
            Room()->m_pMachineC->m_DropItem = OBJ_ID_ITEM_NONE;
        }
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_MACHINE_D)) {
        cOmb3 *pMachine = (cOmb3 *)CreateObj(OBJ_ID_OMB3, OBJ_ID_NONE);
        Room()->m_pMachineD = pMachine;
        if (Room()->m_pMachineD) {
            Room()->m_pMachineD->Initialize();
            g_SceAt.getCenterPos(AT_PATH_D, Room()->m_PathD[0]);
            g_SceAt.getCenterPos(AT_PATH_D + 1, Room()->m_PathD[1]);
            g_SceAt.getCenterPos(AT_PATH_D + 2, Room()->m_PathD[2]);
            g_SceAt.getCenterPos(AT_PATH_D + 3, Room()->m_PathD[3]);
            Room()->m_pMachineD->SetPointTbl(Room()->m_PathD, cR300::PATH_NUM);
            Room()->m_pMachineD->setPos(Room()->m_PathD[0]);
            Room()->m_pMachineD->SetNextPoint(1);
            Room()->m_pMachineD->m_Flag |= 1 << cOmb3::FLAG_TO_AND_FRO;
            Room()->m_pMachineD->m_DropItem = OBJ_ID_ITEM_NONE;
        }
    }
    Sce()->taskExec(taskMachines, -1);
}

/* remembers which machines the player broke */
static void taskMachines() {
    Sce()->sleep(1);
    while (1) {
        for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
            if (isSame((*p)->m_Id, OBJ_ID_OMB3)) {
                cOmb3 *pMachine = (cOmb3 *)*p;
                if (pMachine->m_ModelFlag & cObj::MODEL_RELEASED) {
                    if (Room()->m_pMachineA == pMachine) {
                        Room()->m_pMachineA = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_A;
                    } else if (Room()->m_pMachineB == pMachine) {
                        Room()->m_pMachineB = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_B;
                    } else if (Room()->m_pMachineC == pMachine) {
                        Room()->m_pMachineC = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_C;
                    } else if (Room()->m_pMachineD == pMachine) {
                        Room()->m_pMachineD = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_D;
                    }
                }
            }
        }
        Sce()->sleep(1);
    }
}

static void taskLockedDoor() {
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    CoreSave.setKeyNum(0);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED, (const char *)0, false, 0, 1);
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR));
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_KEY;
    Sce()->exit();
}

static void taskRun() {
    Sce()->sleep(1);
    while (!(g_SceAt.isHit(AT_RUN, SCE_HIT_IN) == true)) {
        Sce()->sleep(1);
    }
    cEmWrap em0(12);
    cEmWrap em1(18);
    cVec pos;
    g_SceAt.getCenterPos(AT_RUN_GOAL, pos);
    em0.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em0.setSuspend(false);
    em1.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em1.setSuspend(false);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_RUN;
    Sce()->exit();
}

/* the one with the key and seven others */
static void setLastEm() {
    cEmWrap boss(0);
    g_EmSet.setEm(boss.m_No);
    boss.setDropItem(OBJ_ID_ITEM_KEY);
    boss.SetRaderType(4);
    Room()->m_EmNum++;
    cEmWrap em1(1);
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    Room()->m_EmNum++;
    cEmWrap em2(2);
    g_EmSet.setEm(em2.m_No);
    em2.StartAction();
    Room()->m_EmNum++;
    cEmWrap em3(3);
    g_EmSet.setEm(em3.m_No);
    em3.StartAction();
    Room()->m_EmNum++;
    cEmWrap em4(4);
    g_EmSet.setEm(em4.m_No);
    em4.StartAction();
    Room()->m_EmNum++;
    cEmWrap em5(5);
    g_EmSet.setEm(em5.m_No);
    em5.StartAction();
    Room()->m_EmNum++;
    cEmWrap em6(6);
    g_EmSet.setEm(em6.m_No);
    em6.StartAction();
    Room()->m_EmNum++;
    cEmWrap em7(7);
    g_EmSet.setEm(em7.m_No);
    em7.StartAction();
    Room()->m_EmNum++;
}

static void taskLast() {
    Sce()->sleep(1);
    while (!(g_SceAt.isHit(AT_LAST, SCE_HIT_IN) == true)) {
        Sce()->sleep(1);
    }
    setMachines();
    setLastEm();
    Sce()->taskExec(taskBoss, -1);
    Sce()->exit();
}

/* the one with the key comes when his two guards are dead */
static void taskBoss() {
    Sce()->sleep(1);
    while (1) {
        cEmWrap em0(1);
        cEmWrap em1(2);
        if (em0.isDead() == true && em1.isDead() == true) {
            break;
        }
        Sce()->sleep(1);
    }
    cEmWrap boss(0);
    cVec pos;
    g_SceAt.getCenterPos(AT_BOSS_GOAL, pos);
    boss.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    boss.setSuspend(false);
    Sce()->exit();
}

/* the double door opens and four enemies come */
static void taskDoors() {
    Sce()->sleep(1);
    setDoors(0, true);
    displayScrollLayer(LAYER_DOORS, false);
    while (g_RoomSave.getFree(FREE_DEAD_NUM) < DOORS_DEAD_NUM) {
        Sce()->sleep(1);
    }
    Sce()->sleep(15);
    cVec pos(30.8f, 0.0f, 104.3f);
    cVec ang(0.0f, RAD(133.0f), 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    cEmWrap em0(21);
    cEmWrap em1(22);
    cEmWrap em2(8);
    cEmWrap em3(9);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em2.m_No);
    em2.StartAction();
    Room()->m_EmNum++;
    g_EmSet.setEm(em3.m_No);
    em3.StartAction();
    Room()->m_EmNum++;
    setDoors(1, false);
    Sce()->sleep(5);
    displayScrollLayer(LAYER_DOORS, true);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    cVec goal;
    g_SceAt.getCenterPos(AT_DOORS_GOAL, goal);
    em0.setGoto(goal, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em0.SetKeepLength(200.0f);
    em0.SetKeepPos(goal);
    em0.setSuspend(false);
    em1.setGoto(goal, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em1.SetKeepLength(200.0f);
    em1.SetKeepPos(goal);
    em1.setSuspend(false);
    Sce()->setCam("A00");
    Sce()->waitCam();
    em0.SetKeepLength(30.0f);
    em1.SetKeepLength(30.0f);
    Sce()->endSoftEvent();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOORS;
    Sce()->exit();
}

static void setDoorEm0() {
    cEmWrap em0(21);
    cEmWrap em1(22);
    g_EmSet.setEm(em0.m_No);
    em0.StartAction();
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    Room()->m_EmNum++;
}

static void setDoorEm1() {
    cEmWrap em0(8);
    cEmWrap em1(9);
    g_EmSet.setEm(em0.m_No);
    em0.StartAction();
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    Room()->m_EmNum++;
}

/* isFix: at once and without a sound */
static void setDoors(int isOpen, bool isFix) {
    cOmDoor *pDoorL = (cOmDoor *)objbaseArray.SearchOM("door00");
    cOmDoor *pDoorR = (cOmDoor *)objbaseArray.SearchOM("door01");
    if (pDoorL && pDoorR) {
        if (isOpen) {
            pDoorL->setLock(false);
            pDoorL->setOpen(DOOR_OPEN_PLUS, isFix);
            pDoorL->setLock(true);
            pDoorR->setLock(false);
            pDoorR->setOpen(DOOR_OPEN_MINUS, isFix);
            pDoorR->setLock(true);
            if (!isFix) {
                cVec pos(37.1f, 1.0f, 97.8f);
                Snd.SeCall(SE_BLK_ROOM, 50, &pos.x, 0, 0);
            }
        } else {
            pDoorL->setLock(false);
            pDoorL->setClose(isFix);
            pDoorL->setLock(true);
            pDoorR->setLock(false);
            pDoorR->setClose(isFix);
            pDoorR->setLock(true);
            if (!isFix) {
                cVec pos(37.1f, 1.0f, 97.8f);
                Snd.SeCall(SE_BLK_ROOM, 50, &pos.x, 0, 0);
            }
        }
    }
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
