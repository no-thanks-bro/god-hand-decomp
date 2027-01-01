#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEma2.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cDataManager.h"
#include "cObjBaseArray.h"
#include "cOmDoor.h"
#include "cOmeb.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "espSys.h"
#include "pl00.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "turn.h"
#include "types.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_AMBUSH = 1,
    AT_HOUSE = 2,
    AT_ADD_EM = 3,
    AT_AMBUSH_GOTO = 4, /* the _GOTO are where the enemies go to */
    AT_ADD_EM_GOTO_0 = 5,
    AT_ADD_EM_GOTO_1 = 6,
    AT_PAIR = 7,
    AT_RUNNER = 8,
    AT_PAIR_RUNNER = 9, /* for both */
    AT_GATE = 10,
    AT_ESCAPE = 11,
    AT_ESCAPE_GOTO_0 = 12,
    AT_ESCAPE_GOTO_2 = 13,
    AT_ESCAPE_GOTO_1 = 14,
    AT_PAIR_GOTO = 15,
    AT_HOUSE_GOTO = 16,
    AT_GATE_GOTO = 17,
    AT_GUARD = 20,
    AT_ROOF = 22,
    AT_GUARD_MOVE = 23 /* he does not stand still any more */
};

/* the ways out of the room */
enum {
    JUMP_EXIT = 0,
    JUMP_EXIT_E3 = 3 /* in the version for the show */
};

/* The first room of stage 1: a village full of enemies. When enough of them are dead, more come through the big gate. */
class cR100 {
public:
    int m_EmNum;    /* 0x0 how many enemies the room has had so far */
    s8 field_0x4;   /* 0x4 */
    u8 m_HasDevil;  /* 0x5 one of the living enemies is a devil */
    int field_0x8;  /* 0x8 */
};

/* the flags of the room */
enum {
    ROOM_FLAG_GATE = 0x80000000,      /* the enemies come through the gate */
    ROOM_FLAG_GATE_OPEN = 0x40000000, /* the gate is open */
    ROOM_FLAG_AMBUSH = 0x20000000,    /* the scenes with the enemies of the room were shown */
    ROOM_FLAG_HOUSE = 0x10000000,
    ROOM_FLAG_ESCAPE = 0x08000000,
    ROOM_FLAG_DEVIL = 0x02000000, /* the first devil appeared */
    ROOM_FLAG_START = 0x01000000, /* the first scene was shown */
    ROOM_FLAG_ROOF = 0x00800000,  /* two came through the roof */
    ROOM_FLAG_EXIT = 0x00400000   /* the scene at the way out was shown */
};
/* the bits of Sys.m_RoomWorkFlag */
enum {
    BIT_GUARD = 31,     /* the enemy at the gate may begin */
    BIT_GUARD_CAM = 30, /* the camera shows him */
    BIT_DEVIL = 29      /* a devil appears */
};
/* the free words of the room */
enum {
    FREE_DEAD_NUM = 0 /* how many enemies are dead */
};

/* the two that come through the roof */
enum {
    EM_ROOF_0 = 33,
    EM_ROOF_1 = 34
};

static cR100 *pRoom;

inline cR100 *&Room() { return pRoom; }

static void setTutorial();
static void taskStart();
static void taskExit();
static void startBattle();
static int getEmNum();
static void taskCountDead();
static void taskRoof();
static void taskGuard();
static void taskEscape();
static void taskGate();
static void taskRunner();
static void taskPair();
static void taskAddEm();
static void taskHouse();
static void taskAmbush();
static cEm00 *getDevil();
static void taskDevil();
static void taskRoofColl();

void R100PreInit() {
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE) && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_START) && !bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        g_EmSet.stopEmSet1Time();
    }
}

void R100Init() {
    Room() = new cR100;
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT));
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT_E3));
        displayScrollLayer(1, false);
    } else {
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
        g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT_E3));
        displayScrollLayer(1, true);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EXIT)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_EXIT), -1, (void *)taskExit, 0, AREA_TRG_NONE);
    }
    cOmBase *pRoof0 = objbaseArray.SearchOM("rofF00");
    cOmBase *pRoof1 = objbaseArray.SearchOM("rofF01");
    if (pRoof0) {
        CollScr().SetCollEnable("H03_Jfl2", false);
    }
    if (pRoof1) {
        CollScr().SetCollEnable("H03_Jfl3", false);
    }
    if (pRoof0 || pRoof1) {
        Sce()->taskExec(taskRoofColl, -1);
    }
    cOmBase *pWall = objbaseArray.SearchOM("nosa000");
    if (pWall) {
        pWall->m_BreakEffType = eEffDataType_Room;
        pWall->m_BreakEffId = eEffId_1;
    }
    pWall = objbaseArray.SearchOM("nosa200");
    if (pWall) {
        pWall->m_BreakEffType = eEffDataType_Room;
        pWall->m_BreakEffId = eEffId_2;
    }
    pWall = objbaseArray.SearchOM("nosa100");
    if (pWall) {
        pWall->m_BreakEffType = eEffDataType_Room;
        pWall->m_BreakEffId = eEffId_3;
    }
    pWall = objbaseArray.SearchOM("nosa001");
    if (pWall) {
        pWall->m_BreakEffType = eEffDataType_Room;
        pWall->m_BreakEffId = eEffId_4;
    }
    pWall = objbaseArray.SearchOM("nosa300");
    if (pWall) {
        pWall->m_BreakEffType = eEffDataType_Room;
        pWall->m_BreakEffId = eEffId_5;
    }
    Room()->field_0x4 = 0;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_START) && !bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        Sce()->taskExec(taskStart, -1);
    } else {
        startBattle();
        Sce()->taskExec(taskCountDead, -1);
    }
    if (CoreSave.getClearNum() == 0 && !CoreSave.isHard()) {
        setTutorial();
    }
}

void R100Move() {
}

/* the four signs with a text */
static void setTutorial() {
    getCockpit()->m_Tutorial.roomInit();
    g_DataManager.loadWait(OBJ_ID_OMEB, RoomHeap, true);
    cOmeb *pSign = (cOmeb *)CreateObj(OBJ_ID_OMEB, OBJ_ID_NONE);
    if (pSign) {
        pSign->Initialize();
        pSign->setPos(cVec(-3.39f, 1.4f, 17.73f));
        pSign->m_TutorialNo = 0;
    }
    pSign = (cOmeb *)CreateObj(OBJ_ID_OMEB, OBJ_ID_NONE);
    if (pSign) {
        pSign->Initialize();
        pSign->setPos(cVec(-15.06f, 1.4f, -7.58f));
        pSign->m_TutorialNo = 1;
    }
    pSign = (cOmeb *)CreateObj(OBJ_ID_OMEB, OBJ_ID_NONE);
    if (pSign) {
        pSign->Initialize();
        pSign->setPos(cVec(-1.16f, 2.12f, -36.18f));
        pSign->m_TutorialNo = 2;
    }
    pSign = (cOmeb *)CreateObj(OBJ_ID_OMEB, OBJ_ID_NONE);
    if (pSign) {
        pSign->Initialize();
        pSign->setPos(cVec(8.81f, 1.4f, -25.95f));
        pSign->m_TutorialNo = 3;
    }
}

static void taskStart() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_START;
    Event.playStartWait(0x01);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskCountDead, -1);
    startBattle();
    Sce()->exit();
}

/* the way out: a scene is played in another room */
static void taskExit() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EXIT;
    Event.setReserveEvent(0x02, 0x105, cVec(-4.23f, -2.94f, 77.2f), -2.26f);
    Event.setReserveEventSaveEnable();
    Event.beginReserveEventJump(3, 2);
    Sce()->exit();
}

static void startBattle() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_AMBUSH)) {
        Sce()->taskExec(taskAmbush, -1);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_HOUSE)) {
        Sce()->taskExec(taskHouse, -1);
    }
    Sce()->taskExec(taskAddEm, -1);
    Sce()->taskExec(taskPair, -1);
    Sce()->taskExec(taskRunner, -1);
    Sce()->taskExec(taskGuard, -1);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DEVIL)) {
        Sce()->taskExec(taskDevil, -1);
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_ROOF)) {
        Sce()->taskExec(taskRoof, -1);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE_OPEN)) {
        Sce()->taskExec(taskGate, -1);
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_ESCAPE)) {
        Sce()->taskExec(taskEscape, -1);
    }
    cEma2 *pEm0 = (cEma2 *)EmManage().GetEm(6);
    cEma2 *pEm1 = (cEma2 *)EmManage().GetEm(14);
    cVec pos0(8.13f, 0.13f, 19.06f);
    if (pEm0) {
        pEm0->SetEscPos(pos0);
    }
    cVec pos1(14.02f, 0.46f, -56.16f);
    if (pEm1) {
        pEm1->SetEscPos(pos1);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE_OPEN)) {
        cOmDoor *pGate = (cOmDoor *)objbaseArray.SearchOM("gate00");
        if (pGate) {
            pGate->setLock(true);
            pGate->releaseObjCollision();
        }
        pGate = (cOmDoor *)objbaseArray.SearchOM("gate01");
        if (pGate) {
            pGate->setLock(true);
            pGate->releaseObjCollision();
        }
    } else {
        CollScr().SetCollEnable("H03_gt", false);
        cOmDoor *pGate = (cOmDoor *)objbaseArray.SearchOM("gate00");
        if (pGate) {
            pGate->setOpen(DOOR_OPEN_MINUS, true);
            pGate->setLock(true);
            pGate->releaseObjCollision();
        }
        pGate = (cOmDoor *)objbaseArray.SearchOM("gate01");
        if (pGate) {
            pGate->setOpen(DOOR_OPEN_PLUS, true);
            pGate->setLock(true);
            pGate->releaseObjCollision();
        }
    }
}

/* how many enemies live; the devil is one of them */
static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
            if (pEm->m_HpBarType == 1) {
                Room()->m_HasDevil = 1;
            }
        }
    }
    return num;
}

/* keeps the number of the dead enemies in the saved words of the room */
static void taskCountDead() {
    Sce()->sleep(1);
    Room()->m_EmNum = getEmNum() + g_RoomSave.getFree(FREE_DEAD_NUM);
    while (1) {
        Room()->m_HasDevil = 0;
        g_RoomSave.getFree(FREE_DEAD_NUM) = Room()->m_EmNum - getEmNum();
        Sce()->sleep(1);
    }
}

/* two enemies come through the roof of a house */
static void taskRoof() {
    Sce()->sleep(1);
    cEmWrap old0(10);
    cEmWrap old1(11);
    while (1) {
        if (g_SceAt.isHit(AT_ROOF, SCE_HIT_IN) == true && !Room()->m_HasDevil && old0.isDead() == true && old1.isDead() == true &&
            Sce()->isEventStartOk() == true) {
            break;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_ROOF;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A07");
    cEmWrap em0(EM_ROOF_0);
    cEmWrap em1(EM_ROOF_1);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    em0.StartAction();
    em1.StartAction();
    em0.setSuspend(false);
    em1.setSuspend(false);
    Sce()->sleep(25);
    cOmBase *pRoof0 = objbaseArray.SearchOM("rofF00");
    cOmBase *pRoof1 = objbaseArray.SearchOM("rofF01");
    if (!Sce()->isOmBreak(pRoof0)) {
        pRoof0->setBreak();
        SetEffect(eEffDataType_Room, eEffId_6, 0, 0, -1, EFF_OWNER_SAME);
    }
    if (!Sce()->isOmBreak(pRoof1)) {
        pRoof1->setBreak();
        SetEffect(eEffDataType_Room, eEffId_7, 0, 0, -1, EFF_OWNER_SAME);
    }
    if (!Sce()->isOmBreak(pRoof0) || !Sce()->isOmBreak(pRoof1)) {
        Snd.SeCall(SE_BLK_ROOM, SE_ROOM_BREAK, -1, -1, 0, 0);
    }
    Sce()->waitCam();
    g_EmSet.updateSetDataPos(EM_ROOF_0, em0.getPos());
    g_EmSet.updateSetDataPos(EM_ROOF_1, em1.getPos());
    g_EmSet.updateSetDataAppPattern(EM_ROOF_0, 0);
    g_EmSet.updateSetDataAppPattern(EM_ROOF_1, 0);
    Sce()->endSoftEvent();
    SetEffect(eEffDataType_Room, eEffId_8, 0, 0, -1, EFF_OWNER_SAME);
    Sce()->exit();
}

/* the enemy that waits until the player comes near */
static void taskGuard() {
    Sce()->sleep(1);
    while (1) {
        cEmWrap em(18);
        if (em.isDead() == true || em.CkActive() == true) {
            break;
        }
        if (g_SceAt.isHit(AT_GUARD, SCE_HIT_IN) == true) {
            if (bitCk(&Sys.m_RoomWorkFlag, BIT_GUARD)) {
                em.StartAction();
                Sce()->startSoftEvent(SOFT_EVENT_5);
                bitOn(Sys.m_RoomWorkFlag, BIT_GUARD_CAM);
                Sce()->setCam("A04");
                while (Sce()->isCamEnd() != true && ((pl00 *)Getplayer())->ckMotionCam() != true) {
                    if (bitCk(&Sys.m_RoomWorkFlag, BIT_DEVIL)) {
                        break;
                    }
                    cEm00 *pDevil = getDevil();
                    if (pDevil && pDevil->CkDevilEvent() == true) {
                        break;
                    }
                    Sce()->sleep(1);
                }
                Sce()->resetCam();
                bitOff(Sys.m_RoomWorkFlag, BIT_GUARD_CAM);
                Sce()->endSoftEvent();
            }
            break;
        }
        if (g_SceAt.isHit(AT_GUARD_MOVE, SCE_HIT_IN) == true) {
            em.clearNoMove();
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* one enemy runs away, three others come */
static void taskEscape() {
    int isActive = 0;
    Sce()->sleep(1);
    cVec escPos(14.02f, 0.46f, -56.16f);
    cEmWrap runner(14);
    runner.SetEscPos(escPos);
    cEmWrap em(13);
    while (g_SceAt.isHit(AT_ESCAPE, SCE_HIT_IN) != true) {
        if (em.CkActive() == true) {
            isActive = 1;
        }
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_ESCAPE;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    if (!isActive && !em.isDead()) {
        Sce()->setCam("A05");
        Snd.SeCall(SE_BLK_ROOM, 53, -1, -1, 0, 0);
        em.StartAction();
        em.setSuspend(false);
        runner.setSuspend(false);
        Sce()->sleep(60);
        runner.StartEscape();
        Sce()->waitCam();
        runner.setSuspend(true);
        em.setSuspend(true);
    } else {
        runner.StartEscape();
    }
    Sce()->setCam("A06");
    Snd.SeCall(SE_BLK_ROOM, 54, -1, -1, 0, 0);
    {
        cEmWrap em0(23);
        cEmWrap em1(24);
        cEmWrap em2(25);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em2.m_No);
        Room()->m_EmNum++;
        {
            cVec pos;
            g_SceAt.getCenterPos(AT_ESCAPE_GOTO_0, pos);
            em0.StartAction();
            em0.setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            em0.setSuspend(false);
        }
        {
            cVec pos;
            g_SceAt.getCenterPos(AT_ESCAPE_GOTO_1, pos);
            em1.StartAction();
            em1.setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            em1.setSuspend(false);
        }
        {
            cVec pos;
            g_SceAt.getCenterPos(AT_ESCAPE_GOTO_2, pos);
            em2.StartAction();
            em2.setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            em2.setSuspend(false);
        }
        Sce()->waitCam();
        Sce()->endSoftEvent();
    }
    cVec pos(2.86f, 0.0f, -62.92f);
    Getplayer()->setPosAng(pos, -3.0f);
    Sce()->exit();
}

/* the gate opens when enough enemies are dead */
static void taskGate() {
    u32 num = bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) ? 9 : 12;
    while (1) {
        if ((g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE) || ((g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DEVIL) && !Room()->m_HasDevil && Sce()->isEventStartOk() == true &&
            g_SceAt.isHit(AT_GATE, SCE_HIT_IN) == true && g_RoomSave.getFree(FREE_DEAD_NUM) >= num)) {
            break;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE;
    SaveManager()->setCheckPoint(false, 0, 0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE_OPEN;
    cEmWrap em0(26);
    cEmWrap em1(27);
    cEmWrap em2(28);
    cEmWrap em3(2);
    cEmWrap em4(13);
    cEmWrap em5(16);
    cEmWrap em6(17);
    cEmWrap em7(14);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em2.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em3.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em4.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em5.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em6.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em7.m_No);
    cOmDoor *pGate = (cOmDoor *)objbaseArray.SearchOM("gate00");
    if (pGate) {
        pGate->setLock(false);
        pGate->setOpen(DOOR_OPEN_MINUS, false);
        pGate->setLock(true);
        pGate->setObjCollision();
    }
    pGate = (cOmDoor *)objbaseArray.SearchOM("gate01");
    if (pGate) {
        pGate->setLock(false);
        pGate->setOpen(DOOR_OPEN_PLUS, false);
        pGate->setLock(true);
        pGate->setObjCollision();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_TURN, -1, -1, 0, 0);
    CollScr().SetCollEnable("H03_gt", false);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    cVec pos;
    g_SceAt.getCenterPos(AT_GATE_GOTO, pos);
    em0.setSuspend(false);
    em0.StartAction();
    em0.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em1.setSuspend(false);
    em1.StartAction();
    em1.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em2.setSuspend(false);
    em2.StartAction();
    em2.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    Sce()->setCam("A01");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    pGate = (cOmDoor *)objbaseArray.SearchOM("gate00");
    if (pGate) {
        pGate->releaseObjCollision();
    }
    pGate = (cOmDoor *)objbaseArray.SearchOM("gate01");
    if (pGate) {
        pGate->releaseObjCollision();
    }
    Sce()->taskExec(taskEscape, -1);
    Sce()->exit();
}

/* an enemy runs to the player */
static void taskRunner() {
    Sce()->sleep(1);
    while (1) {
        if (Sce()->isEventStartOk() == true && (g_SceAt.isHit(AT_RUNNER, SCE_HIT_IN) == true || g_SceAt.isHit(AT_PAIR_RUNNER, SCE_HIT_IN) == true)) {
            break;
        }
        Sce()->sleep(1);
    }
    cEmWrap em(8);
    em.StartAction();
    em.setGoto(*Getplayer()->m_pPos, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

/* two enemies that stand together see the player */
static void taskPair() {
    Sce()->sleep(1);
    while (1) {
        if (Sce()->isEventStartOk() == true && (g_SceAt.isHit(AT_PAIR, SCE_HIT_IN) == true || g_SceAt.isHit(AT_PAIR_RUNNER, SCE_HIT_IN) == true)) {
            break;
        }
        Sce()->sleep(1);
    }
    cEmWrap em0(10);
    cEmWrap em1(11);
    if (em0.isDead() == true) {
        Sce()->exit();
    }
    if (em1.isDead() == true) {
        Sce()->exit();
    }
    if (!em0.CkActive() && !em1.CkActive()) {
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Sce()->setCam("A02");
        Snd.SeCall(SE_BLK_ROOM, 52, -1, -1, 0, 0);
        cVec pos;
        g_SceAt.getCenterPos(AT_PAIR_GOTO, pos);
        em0.setSuspend(false);
        em1.setSuspend(false);
        em1.StartAction();
        em1.setGoto(pos, EM00_GOTO_1, 0, EM00_GOTO_NO_LIMIT);
        Sce()->sleep(15);
        em0.StartAction();
        em0.setGoto(pos, EM00_GOTO_1, 0, EM00_GOTO_NO_LIMIT);
        Sce()->waitCam();
        Sce()->endSoftEvent();
    }
    Sce()->exit();
}

/* two more enemies when five are dead */
static void taskAddEm() {
    Sce()->sleep(1);
    while (g_SceAt.isHit(AT_ADD_EM, SCE_HIT_IN) != true || g_RoomSave.getFree(FREE_DEAD_NUM) < 5) {
        Sce()->sleep(1);
    }
    cEmWrap em0(31);
    cEmWrap em1(32);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ADD_EM_GOTO_0, pos);
        em0.StartAction();
        em0.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
        em0.setSuspend(false);
    }
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_ADD_EM_GOTO_1, pos);
        em1.StartAction();
        em1.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
        em1.setSuspend(false);
    }
    Sce()->exit();
}

/* two enemies come when at most one of the three at the house lives */
static void taskHouse() {
    cEmWrap old0(3);
    cEmWrap old1(4);
    cEmWrap old2(5);
    Sce()->sleep(1);
    while (1) {
        u32 num = 0;
        if (!old0.isDead()) {
            num++;
        }
        if (!old1.isDead()) {
            num++;
        }
        if (!old2.isDead()) {
            num++;
        }
        if (g_SceAt.isHit(AT_HOUSE, SCE_HIT_IN) == true && num < 2 && Sce()->isEventStartOk() == true) {
            break;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_HOUSE;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, 51, -1, -1, 0, 0);
    Sce()->setCam("A03");
    cEmWrap em0(29);
    cEmWrap em1(30);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    cVec pos;
    g_SceAt.getCenterPos(AT_HOUSE_GOTO, pos);
    em0.setSuspend(false);
    em0.StartAction();
    em0.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em0.SetKeepPos(pos);
    em1.setSuspend(false);
    em1.StartAction();
    em1.setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    em1.SetKeepPos(pos);
    Sce()->waitCam();
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* an enemy comes out of a door when the player cannot see it */
static void taskAmbush() {
    Sce()->sleep(1);
    cEmWrap old0(19);
    cEmWrap old1(20);
    cEmWrap em(0);
    while (1) {
        int num = 0;
        if (!old0.isDead()) {
            num++;
        }
        if (!old1.isDead()) {
            num++;
        }
        if (g_SceAt.isHit(AT_AMBUSH, SCE_HIT_IN) == true && num == 0 && Sce()->isEventStartOk() == true) {
            cVec emPos = em.getPos();
            cVec plPos = *Getplayer()->getPos();
            emPos.y += 1.0f;
            plPos.y += 1.0f;
            if (!Dest_ck(plPos.v, Getplayer()->getRot()->y, emPos.v, PI / 4.0f) || ChkLine(emPos, plPos, 0, 0,
                                                                                           AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
                break;
            }
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_AMBUSH;
    if (!em.CkActive() && !em.isDead()) {
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Sce()->setCam("A00");
        Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
        em.setSuspend(false);
        em.setPos(cVec(6.86f, 0.36f, 3.79f), -1.58f);
        cVec pos;
        g_SceAt.getCenterPos(AT_AMBUSH_GOTO, pos);
        em.setGoto(pos, EM00_GOTO_9, 1, EM00_GOTO_NO_LIMIT);
        cOmBase *pDoor = objbaseArray.SearchOM("dor003");
        if (pDoor) {
            bitOn(pDoor->m_OmFlag, cOmBase::OM_FLAG_NO_DAMAGE);
        }
        Sce()->waitCam();
        if (pDoor) {
            bitOff(pDoor->m_OmFlag, cOmBase::OM_FLAG_NO_DAMAGE);
        }
        Sce()->endSoftEvent();
    }
    Sce()->exit();
}

/* the devil that lives, 0: there is none */
static cEm00 *getDevil() {
    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true &&
            pEm->m_HpBarType == 1) {
            return (cEm00 *)pEm;
        }
    }
    return 0;
}

/* a dead enemy comes back as a devil: the first time all others wait */
static void taskDevil() {
    cEm00 *pDevil;

    Sce()->sleep(1);
    cEmWrap em(8);
    if (em.isDead() == true) {
        Sce()->exit();
    }
    while (1) {
        pDevil = getDevil();
        if (pDevil && pDevil->CkDevilEvent() == true) {
            break;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DEVIL;
    bitOn(Sys.m_RoomWorkFlag, BIT_DEVIL);
    while (bitCk(&Sys.m_RoomWorkFlag, BIT_GUARD_CAM)) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    em.setSuspend(false);
    pDevil = getDevil();
    if (pDevil) {
        pDevil->setSuspend(false);
    }
    while (1) {
        pDevil = getDevil();
        if (!pDevil || !pDevil->CkDevilEvent()) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->endSoftEvent();
    bitOff(Sys.m_RoomWorkFlag, BIT_DEVIL);
    Sce()->taskExec(taskRoof, -1);
    Sce()->exit();
}

/* the floor below a part of the roof exists when that part is broken */
static void taskRoofColl() {
    int isBreak0 = 0;
    int isBreak1 = 0;
    while (1) {
        if (Sce()->isOmBreak("rofF00") == true && !isBreak0) {
            CollScr().SetCollEnable("H03_Jfl2", true);
            isBreak0 = 1;
        }
        if (Sce()->isOmBreak("rofF01") == true && !isBreak1) {
            CollScr().SetCollEnable("H03_Jfl3", true);
            isBreak1 = 1;
        }
        if (isBreak0 == 1 && isBreak1 == 1) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}
