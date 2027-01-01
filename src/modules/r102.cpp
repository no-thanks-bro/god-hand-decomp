#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEma2.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOm53.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "cCockpit.h"
#include "dbObj.h"
#include "objId.h"
#include "setScrollFlagScrollLayer.h"
#include "turn.h"
#include "types.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_FIRST = 0,
    AT_THIEF_GATE = 3, /* the stops of the enemy with the medicine: in front of the gate */
    AT_THIEF_0 = 4, /* behind it */
    AT_THIEF_1 = 5,
    AT_THIEF_2 = 6,
    AT_THIEF_3 = 7,
    AT_THIEF_WAY_0 = 8, /* only when the player takes the way 0 */
    AT_THIEF_WAY_1 = 9,
    AT_THIEF_END = 10,
    AT_AMBUSH = 11,
    AT_THIEF_GO_0 = 12, /* here the player makes him go on */
    AT_THIEF_BARREL = 13,
    AT_THIEF_GO_1 = 14,
    AT_GATE = 15,
    AT_WAY_1 = 17,
    AT_WAY_0 = 18,
    AT_THIEF_GO_3 = 19,
    AT_EM_ADD = 20,
    AT_LIFT = 21,
    AT_THIEF_DOOR = 23,
    AT_AMBUSH_GOTO = 25,
    AT_EMA = 26,
    AT_START_EM = 27
};

/* the numbers of some of the bits of ROOM_FLAG_... */
enum {
    ROOM_BIT_EMA_HEALED = 26,
    ROOM_BIT_THIEF_END = 28,
    ROOM_BIT_BATTLE = 31
};

/* the texts of the room */
enum {
    MESS_POISONED = 0x1000,
    MESS_DEAD = 0x1001
};

/* A woman is poisoned; an enemy that walks away through the whole room has what heals her. */
class cR102 {
public:
    int m_EmNum;     /* 0x0 all enemies of the room so far, the dead ones too */
    cOm53 *m_pLift;  /* 0x4 */
};

/* the flags of the room */
enum {
    ROOM_FLAG_BATTLE = 0x80000000,    /* the first scene was shown, the time of the poison runs */
    ROOM_FLAG_POISON_END = 0x40000000, /* the player has left the room since */
    ROOM_FLAG_GATE = 0x20000000,      /* the gate is open */
    ROOM_FLAG_THIEF_END = 0x10000000, /* the enemy with the medicine is at the end of his way */
    ROOM_FLAG_EMA_DEAD = 0x08000000,
    ROOM_FLAG_EMA_HEALED = 0x04000000,
    ROOM_FLAG_MEDICINE = 0x02000000,  /* the player has it */
    ROOM_FLAG_AMBUSH = 0x01000000,
    ROOM_FLAG_LIFT = 0x00800000,      /* three enemies have come down with the lift */
    ROOM_FLAG_BREAK = 0x00400000      /* om057 is broken */
};

/* cRoomSave::getFree */
enum {
    FREE_DEAD_NUM,
    FREE_POISON_TIME
};

enum {
    EM_THIEF_GUARD = 2,
    EM_LIFT_BREAK = 11,
    EM_THIEF_GUARD2 = 16,
    EM_EMA = 17, /* the woman */
    EM_THIEF = 18
};

enum {
    POISON_TIME = 12600, /* frames until she is dead */
    GATE_DEAD_NUM = 6    /* that many must be dead before the gate opens */
};

enum { LAYER_GATE = 10 };

/* numbers of the bits of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_THIEF_GO_0 = 31,
    WORK_FLAG_THIEF_GO_1 = 30
};

static cR102 *pRoom;
inline cR102 *&Room() { return pRoom; }

static void onRoomExit();
static void taskStartEm();
static void setGateLayer();
static void taskBarrel();
static void taskOpenGate(void *arg);
static void taskGate();
static void taskEma();
static void taskPoison();
static void taskDoor(void *arg);
static void taskThief();
static void taskThiefBack();
static void moveThief();
static void taskMedicine();
static void taskMuteki(void *arg);
static void taskFirst();
static void taskAmbushBack();
static void taskAmbush();
static void taskEmAdd();
static void taskLift();
static void taskEscape();
static int getEmNum();
static void taskCountDead();

void R102PreInit() {
}

void R102Init() {
    Room() = new cR102;
    cObj *pObj = CreateObj(OBJ_ID_OM63, OBJ_ID_NONE);
    if (pObj) {
        pObj->Initialize();
        pObj->m_pPos->set(24.81f, 0.0f, -1.51f);
        pObj->m_Rot.set(0.0f, RAD(110.0f), 0.0f);
    }
    cOmBase *pBarrel = objbaseArray.SearchOM("om046");
    if (pBarrel) {
        pBarrel->m_BreakEffType = eEffDataType_Room;
        pBarrel->m_BreakEffId = eEffId_1;
        g_CollScr.SetCollEnable("aaa209", false);
        Sce()->taskExec(taskBarrel, -1);
    }
    cOmBase *pOm = objbaseArray.SearchOM("om095");
    if (pOm) {
        pOm->setMeshDispFromLayer(2, false);
    }
    Sce()->taskExec(taskAmbush, -1);
    Sce()->taskExec(taskEmAdd, -1);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LIFT)) {
        Sce()->taskExec(taskLift, -1);
    }
    Sce()->taskExec(taskCountDead, -1);
    Sce()->taskExec(taskStartEm, -1);
    cOmBase *pGate = objbaseArray.SearchOM("om094");
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE)) {
        Sce()->taskExec(taskGate, -1);
        if (pGate) {
            pGate->m_OmFlag |= 1 << cOmBase::OM_FLAG_CALC_ALWAYS;
        }
    } else if (pGate) {
        ReleaseObj(pGate);
    }
    Room()->m_pLift = (cOm53 *)CreateObj(OBJ_ID_OM53, OBJ_ID_NONE);
    if (Room()->m_pLift) {
        Room()->m_pLift->Initialize();
        Room()->m_pLift->m_pPos->set(4.22f, 20.0f, -76.67f);
        Room()->m_pLift->m_Rot.set(0.0f, 0.0f, 0.0f);
    }
    g_DataManager.loadWait(OBJ_ID_OMBC, RoomHeap, true);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BATTLE)) {
        Sce()->taskExec(taskFirst, -1);
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_POISON_END)) {
        Sce()->taskExec(taskThiefBack, -1);
        Sce()->taskExec(taskPoison, -1);
    }
    Sce()->SetRoomExitFunc((void *)onRoomExit, 0);
    Sce()->taskExec(taskMedicine, -1);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_POISON_END)) {
        g_SceAt.AtDataSet_exec(AT_EMA, -1, (void *)taskEma, 0, AREA_TRG_NONE);
    }
    getCockpit()->m_Item.LoadTicket();
    cEmWrap em0(14);
    em0.SetEscPos(em0.getPos());
    cEmWrap em1(15);
    if (!em1.isDead()) {
        Sce()->taskExec(taskEscape, -1);
    }
    setGateLayer();
}

void R102Move() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BREAK)) {
        if (Sce()->isOmBreak("om057") == true) {
            cEmWrap em(EM_LIFT_BREAK);
            g_EmSet.updateSetDataAppPattern(em.m_No, 0);
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BREAK;
        }
    }
}

/* who leaves the room while the woman is poisoned has lost her */
static void onRoomExit() {
    if (Sys.m_Flag584 & cSys::MASK584_CONTINUE) {
        return;
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BATTLE) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_POISON_END;
        g_RoomSave.setEmDeadFlag(EM_EMA);
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EMA_DEAD)) {
            if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EMA_HEALED)) {
                g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EMA_DEAD;
                CoreSave.addKillNpcNum();
            }
        }
    }
}

static void taskStartEm() {
    Sce()->sleep(1);
    while (g_SceAt.isHit(AT_START_EM, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    cEmWrap em(10);
    if (em.isDead() != true && em.CkActive() != true) {
        em.StartAction();
    }
    Sce()->exit();
}

static void setGateLayer() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE)) {
        displayScrollLayer(LAYER_GATE, false);
    } else {
        displayScrollLayer(LAYER_GATE, true);
    }
}

/* the collision behind om046 counts when it is broken */
static void taskBarrel() {
    Sce()->sleep(1);
    while (Sce()->isOmBreak("om046") != true) {
        Sce()->sleep(1);
    }
    g_CollScr.SetCollEnable("aaa209", true);
    Sce()->exit();
}

/* the two wings of the gate slide apart */
static void taskOpenGate(void *) {
    cOmBase *pGate = objbaseArray.SearchOM("om094");
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_SLIDE, -1, -1, 0, 0);
    if (pGate) {
        pGate->setScrSollEnable(false);
        if (pGate->getParts(0) && pGate->getParts(1)) {
            pGate->getParts(0)->m_PartsFlag |= 1 << cParts::PARTS_NO_CALC_WORLD;
            pGate->getParts(1)->m_PartsFlag |= 1 << cParts::PARTS_NO_CALC_WORLD;
            pGate->m_OmFlag |= 1 << cOmBase::OM_FLAG_CALC_ALWAYS;
            f32 start = pGate->getParts(1)->m_pPos->x;
            f32 speed = 0.1f;
            while (1) {
                f32 limit = 5.0f;
                if (pGate->getParts(1)->m_pPos->x - start > limit) {
                    break;
                }
                pGate->getParts(0)->m_pPos->x -= speed;
                pGate->getParts(1)->m_pPos->x += speed;
                Sce()->sleep(1);
            }
        }
        pGate->m_GameObjFlag |= 1;
        ReleaseObj(pGate);
    }
    Sce()->exit();
}

/* the gate opens for five more enemies when six are dead and the two guards are not both there */
static void taskGate() {
    cEmWrap guard0(EM_THIEF_GUARD);
    cEmWrap guard1(EM_THIEF_GUARD2);
    while (1) {
        u32 num = 0;
        if (!guard0.isDead()) {
            num++;
        }
        if (!guard1.isDead()) {
            num++;
        }
        if (g_RoomSave.getFree(FREE_DEAD_NUM) >= GATE_DEAD_NUM && num < 2 && Sce()->isEventStartOk() == true && g_SceAt.isHit(AT_GATE, SCE_HIT_IN) == true) {
            break;
        }
        Sce()->sleep(1);
    }
    SaveManager()->setCheckPoint(false, 0, 0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE;
    setGateLayer();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    Sce()->taskExec((void *)taskOpenGate, 0, -1);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    cEmWrap em0(25);
    cEmWrap em1(26);
    cEmWrap em2(10);
    cEmWrap em3(19);
    cEmWrap em4(63);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em2.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em3.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em4.m_No);
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* the player speaks to the woman */
static void taskEma() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EMA_DEAD)) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_MEDICINE)) {
            Sce()->execUpCut(MESS_POISONED, (const char *)0, false, 0, 1);
        } else {
            Sce()->endMess();
            getCockpit()->m_Item.m_IsTicketNum2 = 0;
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EMA_HEALED;
            Event.playStartWait(0x1C);
            cEmWrap ema(EM_EMA);
            g_EmManage.CreateItem(ema.getPos(), (eObjId)(OBJ_ID_ITEM_GOD_REEL + COMMAND_DRAGON_KICK), 0);
            g_RoomSave.setEmDeadFlag(EM_EMA);
            ema.release();
            g_SceAt.AtDataReset(AT_EMA);
        }
    } else {
        Sce()->execUpCut(MESS_DEAD, (const char *)0, false, 0, 1);
    }
    Sce()->exit();
}

/* the woman loses her vitality until she is healed or dead */
static void taskPoison() {
    int muteki = Sce()->taskExec((void *)taskMuteki, (void *)EM_EMA, -1);
    cEmWrap ema(EM_EMA);
    cEma2 *pEm = (cEma2 *)g_EmManage.GetEm(EM_EMA);
    if (pEm) {
        pEm->SetPoison();
    }
    g_RoomSave.getFree(FREE_POISON_TIME) = 0;
    while (1) {
        g_RoomSave.getFree(FREE_POISON_TIME)++;
        if ((u32)g_RoomSave.getFree(FREE_POISON_TIME) < POISON_TIME) {
            f32 rate = (u32)(POISON_TIME - g_RoomSave.getFree(FREE_POISON_TIME)) / 12600.0f;
            ema.SetVital(ema.GetVitalMax() * rate);
            if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_EMA_HEALED)) {
                break;
            }
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EMA_HEALED)) {
        ema.SetVital(0);
        cEma2 *pEm = (cEma2 *)g_EmManage.GetEm(ema.m_No);
        if (pEm) {
            pEm->SetPoisonDie();
        }
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EMA_DEAD;
    }
    Sce()->m_Task.m_pWork[muteki].kill();
    Sce()->exit();
}

/* the small door in the gate. arg 1: opens, 0: closes */
static void taskDoor(void *arg) {
    int isOpen = (int)arg;
    cOmBase *pGate = objbaseArray.SearchOM("om094");
    if (pGate && pGate->getParts(2)) {
        if (isOpen == 1) {
            while (1) {
                pGate->getParts(2)->m_Rot.x += -RAD(20.0f);
                if (pGate->getParts(2)->m_Rot.x < -PI / 2.0f) {
                    break;
                }
                Sce()->sleep(1);
            }
            pGate->getParts(2)->m_Rot.x = -PI / 2.0f;
        } else {
            while (1) {
                pGate->getParts(2)->m_Rot.x += RAD(20.0f);
                if (pGate->getParts(2)->m_Rot.x > 0.0f) {
                    break;
                }
                Sce()->sleep(1);
            }
            pGate->getParts(2)->m_Rot.x = 0.0f;
        }
    }
    Sce()->exit();
}

/* the enemy with the medicine goes through the door in the gate and closes it */
static void taskThief() {
    cEmWrap em(EM_THIEF);
    em.SetRaderType(4);
    em.setAlphaMode(false);
    em.setDropItem(OBJ_ID_OMBC);
    em.setLockOff(true);
    g_EmSet.updateSetDataFlag(EM_THIEF, 0);
    int muteki = Sce()->taskExec((void *)taskMuteki, (void *)EM_THIEF, -1);
    cVec pos;
    g_SceAt.getCenterPos(AT_THIEF_GATE, pos);
    em.setGoto(pos, EM00_GOTO_0, 1, EM00_GOTO_NO_LIMIT);
    em.setScrCollEnable(false);
    while (!em.ckGoto()) {
        Sce()->sleep(1);
    }
    Sce()->taskExec((void *)taskDoor, (void *)1, -1);
    g_SceAt.getCenterPos(AT_THIEF_DOOR, pos);
    em.setGoto(pos, EM00_GOTO_12, 1, 30.0f);
    while (!em.ckGoto()) {
        Sce()->sleep(1);
    }
    Sce()->taskExec((void *)taskDoor, 0, -1);
    Sce()->m_Task.m_pWork[muteki].kill();
    em.setLockOff(false);
    moveThief();
}

/* the player comes back into the room: he is behind the gate already */
static void taskThiefBack() {
    Sce()->sleep(1);
    cEmWrap em(EM_THIEF);
    em.setAlphaMode(false);
    cVec pos;
    g_SceAt.getCenterPos(AT_THIEF_0, pos);
    em.setPos(pos);
    em.SetRaderType(4);
    moveThief();
}

/* which of the two ways the player takes. GUESS: the name */
inline int waitWay() {
    int way;
    while (1) {
        if (g_SceAt.isHit(AT_WAY_0, SCE_HIT_IN) == true) {
            way = 0;
            break;
        }
        if (g_SceAt.isHit(AT_WAY_1, SCE_HIT_IN) == true) {
            way = 1;
            break;
        }
        Sce()->sleep(1);
    }
    return way;
}

/* the way of the enemy with the medicine; at each stop he waits until the player is near */
static void moveThief() {
    cEmWrap em(EM_THIEF);
    em.setAlphaMode(false);
    em.setDropItem(OBJ_ID_OMBC);
    g_EmSet.updateSetDataFlag(EM_THIEF, 0);
    cVec pos;
    g_SceAt.getCenterPos(AT_THIEF_0, pos);
    em.setGoto(pos, EM00_GOTO_11, 1, EM00_GOTO_NO_LIMIT);
    while (g_SceAt.isHit(AT_THIEF_GO_0, SCE_HIT_IN) != true) {
        if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_THIEF_GO_0)) {
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    em.setScrCollEnable(true);
    g_SceAt.getCenterPos(AT_THIEF_1, pos);
    em.setGoto(pos, EM00_GOTO_11, 1, EM00_GOTO_NO_LIMIT);
    while (g_SceAt.isHit(AT_THIEF_GO_1, SCE_HIT_IN) != true) {
        if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_THIEF_GO_1)) {
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    g_SceAt.getCenterPos(AT_THIEF_BARREL, pos);
    em.setGoto(pos, EM00_GOTO_0, 1, EM00_GOTO_NO_LIMIT);
    while (!em.ckGoto() && Sce()->isOmBreak("om046") != true) {
        Sce()->sleep(1);
    }
    g_SceAt.getCenterPos(AT_THIEF_2, pos);
    em.setGoto(pos, EM00_GOTO_10, 1, EM00_GOTO_NO_LIMIT);
    while (!em.ckGoto()) {
        Sce()->sleep(1);
    }
    if (waitWay() == 0) {
        cEmWrap em0(30);
        cEmWrap em1(31);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
        g_SceAt.getCenterPos(AT_THIEF_WAY_0, pos);
        em.setGoto(pos, EM00_GOTO_0, 1, EM00_GOTO_NO_LIMIT);
        while (!em.ckGoto()) {
            Sce()->sleep(1);
        }
        g_SceAt.getCenterPos(AT_THIEF_WAY_1, pos);
        em.setGoto(pos, EM00_GOTO_0, 1, EM00_GOTO_NO_LIMIT);
        while (!em.ckGoto()) {
            Sce()->sleep(1);
        }
    } else {
        cEmWrap em0(28);
        cEmWrap em1(29);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
    }
    g_SceAt.getCenterPos(AT_THIEF_3, pos);
    em.setGoto(pos, EM00_GOTO_11, 1, EM00_GOTO_NO_LIMIT);
    while (!em.ckGoto()) {
        Sce()->sleep(1);
    }
    while (g_SceAt.isHit(AT_THIEF_GO_3, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    g_SceAt.getCenterPos(AT_THIEF_END, pos);
    em.setGoto(pos, EM00_GOTO_11, 1, EM00_GOTO_NO_LIMIT);
    while (!em.ckGoto()) {
        Sce()->sleep(1);
    }
    if (!Sce()->isOmBreak("om058")) {
        cEm00 *pThief = g_EmManage.GetEm(em.m_No);
        if (pThief) {
            cOmBase *pChair = objbaseArray.SearchOM("om058");
            cVec diff = *pChair->m_pPos - *pThief->getPos();
            diff.y = 0.0f;
            if (diff.magnitudeSq() <= 2.25f) {
                pThief->setSitChair(*pChair->m_pPos, pChair->m_Rot.y);
            }
        }
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_THIEF_END;
    while (em.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* until the player has the medicine */
static void taskMedicine() {
    while (Sys.m_PickUpId != OBJ_ID_OMBC) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_THIEF_END;
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MEDICINE;
    getCockpit()->m_Item.m_IsTicketNum2 = 1;
    Sce()->exit();
}

/* the enemy arg cannot be hurt while the task runs */
static void taskMuteki(void *arg) {
    cEmWrap em((int)arg);
    while (1) {
        em.setMutekiTimer(5.0f);
        Sce()->sleep(1);
    }
}

/* GUESS: the name */
inline bool isInFront(const cVec &pos, f32 angY, const cVec &dest) { return Dest_ck(pos.v, angY, dest.v, RAD(7.0f)); }

/* the battle begins when the player sees the enemies or is near them */
static void taskFirst() {
    Sce()->sleep(1);
    cOmBase *pOm = objbaseArray.SearchOM("om099");
    if (pOm) {
        pOm->m_OmFlag |= 1 << cOmBase::OM_FLAG_NO_DAMAGE;
    }
    cEmWrap guard0(EM_THIEF_GUARD);
    cEmWrap guard1(EM_THIEF_GUARD2);
    cEmWrap thief(EM_THIEF);
    guard0.setLockOff(true);
    guard1.setLockOff(true);
    thief.setLockOff(true);
    int muteki0 = Sce()->taskExec((void *)taskMuteki, (void *)EM_THIEF_GUARD, -1);
    int muteki1 = Sce()->taskExec((void *)taskMuteki, (void *)EM_THIEF_GUARD2, -1);
    int muteki2 = Sce()->taskExec((void *)taskMuteki, (void *)EM_EMA, -1);
    int muteki3 = Sce()->taskExec((void *)taskMuteki, (void *)EM_THIEF, -1);
    while (1) {
        if (g_SceAt.isHit(AT_FIRST, SCE_HIT_IN) == true) {
            break;
        }
        cVec emPos(guard0.getPos());
        cVec plPos(*Getplayer()->getPos());
        cVec diff = emPos - plPos;
        if (diff.magnitudeSq() < 900.0f && isInFront(plPos, Getplayer()->getRot()->y, emPos) &&
            !ChkLine(emPos, plPos, 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
            break;
        }
        if (diff.magnitudeSq() < 196.0f && !ChkLine(emPos, plPos, 0, 0,
                                                    AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_OBJECT, 0, 0, 0, 0, 0, 0, true)) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->sleep(13);
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    pOm = objbaseArray.SearchOM("om099");
    if (pOm) {
        pOm->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE)) {
        Event.playStartWait(0x1B);
    }
    pOm = objbaseArray.SearchOM("om099");
    if (pOm) {
        pOm->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        bitOff(pOm->m_OmFlag, cOmBase::OM_FLAG_NO_DAMAGE);
    }
    g_EmSet.updateSetDataAppPattern(EM_THIEF_GUARD, 0);
    Sce()->taskExec(taskAmbushBack, -1);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BATTLE;
    Sce()->m_Task.m_pWork[muteki0].kill();
    Sce()->m_Task.m_pWork[muteki1].kill();
    Sce()->m_Task.m_pWork[muteki2].kill();
    Sce()->m_Task.m_pWork[muteki3].kill();
    guard0.setLockOff(false);
    guard1.setLockOff(false);
    guard0.clearNoMove();
    guard1.clearNoMove();
    Sce()->taskExec(taskThief, -1);
    Sce()->taskExec(taskPoison, -1);
    Sce()->exit();
}

/* the two enemies of the ambush, when they are there already */
static void taskAmbushBack() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_AMBUSH)) {
        Sce()->exit();
    }
    while (g_SceAt.isHit(AT_AMBUSH, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_AMBUSH;
    cVec pos;
    g_SceAt.getCenterPos(AT_AMBUSH_GOTO, pos);
    cEmWrap em0(23);
    em0.setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    cEmWrap em1(7);
    Sce()->sleep(30);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

static void taskAmbush() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_AMBUSH) {
        Sce()->taskExec(taskAmbushBack, -1);
        Sce()->exit();
    }
    {
        cEmWrap em(7);
        em.setLockOff(true);
    }
    while (g_SceAt.isHit(AT_AMBUSH, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_AMBUSH;
    cVec pos;
    g_SceAt.getCenterPos(AT_AMBUSH_GOTO, pos);
    cEmWrap em0(23);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    em0.setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    cEmWrap em1(7);
    em1.StartAction();
    em1.setLockOff(false);
    g_EmSet.updateSetDataPos(7, cVec(-11.7f, 0.1f, -4.88f));
    Sce()->sleep(30);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

static void taskEmAdd() {
    while (1) {
        if (g_SceAt.isHit(AT_EM_ADD, SCE_HIT_IN) == true && bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_BATTLE)) {
            break;
        }
        Sce()->sleep(1);
    }
    cEmWrap em0(21);
    cEmWrap em1(22);
    g_EmSet.setEm(em0.m_No);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    Room()->m_EmNum++;
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

static void taskLift() {
    while (1) {
        if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_THIEF_END) && g_SceAt.isHit(AT_LIFT, SCE_HIT_IN) == true) {
            break;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LIFT;
    Room()->m_pLift->setGetOnEm(32);
    Room()->m_pLift->setGetOnEm(33);
    Room()->m_pLift->setGetOnEm(34);
    Room()->m_EmNum++;
    Room()->m_EmNum++;
    Room()->m_EmNum++;
    Room()->m_pLift->setGetOffEm(3);
    Sce()->exit();
}

/* when one of the enemies 14 and 15 is dead: 14 runs away if it is the other one */
static void taskEscape() {
    cEmWrap em0(15);
    cEmWrap em1(14);
    while (em0.isDead() != true && em1.isDead() != true) {
        Sce()->sleep(1);
    }
    if (!em1.isDead()) {
        em1.SetEscPos(em1.getPos());
        em1.StartEscape();
    }
    Sce()->exit();
}

/* GUESS: the name */
inline bool isDevil(int id) {
    bool isOver = id >= OBJ_ID_DEVIL;
    return isOver && id < OBJ_ID_OM;
}

/* the enemies that live */
static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isDevil(pEm->m_Id) && pEm->checkDeadFlag() != true) {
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
