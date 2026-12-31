#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cObjPtrArrayWrapper.h"
#include "cOl16.h"
#include "cOm4f.h"
#include "cOmDoor2.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "include_asm.h"
#include "math.h"
#include "memory.h"
#include "pl00.h"
#include "r301CannonGame.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* The ship: a battle on the deck, then the game with the cannons that brings down the mast. The enemy that comes after
   it has the key of the cabin, and in there two more wait. */
class cR301 : public cR301CannonGame {
public:
    int m_EmNum; /* 0x460 how many enemies the room has had so far */
};

/* the numbers of the bits in the flags of the room */
enum {
    ROOM_BIT_BATTLE = 31,
    ROOM_BIT_LEVER = 30,
    ROOM_BIT_LEVER_SAVE = 29,
    ROOM_BIT_CANNON_GAME = 28,
    ROOM_BIT_KEY = 27,
    ROOM_BIT_OPENING = 26
};
enum {
    ROOM_FLAG_BATTLE = 1 << ROOM_BIT_BATTLE,       /* the battle on the deck is won */
    ROOM_FLAG_LEVER = 1 << ROOM_BIT_LEVER,         /* the lever is pulled and the game has begun */
    ROOM_FLAG_LEVER_SAVE = 1 << ROOM_BIT_LEVER_SAVE, /* the lever is pulled */
    ROOM_FLAG_CANNON_GAME = 1 << ROOM_BIT_CANNON_GAME, /* the mast is down */
    ROOM_FLAG_KEY = 1 << ROOM_BIT_KEY,             /* the player has the key */
    ROOM_FLAG_OPENING = 1 << ROOM_BIT_OPENING      /* the scene in front of the battle was shown */
};

/* the free words of the room */
enum {
    FREE_DEAD_NUM = 0 /* how many enemies are dead */
};

/* units of g_SceAt */
enum {
    AT_4 = 4, /* there until the mast is down */
    AT_OPENING = 5,
    AT_CABIN = 6,
    AT_CLOSE_CABIN = 7,
    AT_MESSAGE_0 = 9,
    AT_MESSAGE_1 = 10
};
enum { JUMP_NEXT = 1 };

enum {
    LAYER_MAST = 1,
    LAYER_MAST_BROKEN = 2,
    LAYER_3 = 3 /* there after the battle on the deck */
};

enum {
    EM_CABIN_0 = 5,
    EM_CABIN_1 = 6,
    EM_KEY = 8,
    EM_CANNON_GAME = 9
};

enum { ITEM_BOX_NUM = 6 };

enum { MESS_LOCKED = 0x1005 }; /* GUESS: what it says */

static cR301 *pRoom;
inline cR301 *&Room() { return pRoom; }

/* bit: its number in the flags of the room */
inline bool ckRoomFlag(int bit) { return bitCk(&g_RoomSave.m_pSave->m_Flag, bit); }

static int getEmNum();
static void taskCountDead();
static void taskOpening();
static void taskBattle();
static void taskKeyEm();
static void taskCannonGame();
static void taskMastBreak();
static void taskGetKey();
static void taskCabin();
static void setDropItems();
static void setExitDoor(int isOpen, int isMove);
static void taskExitDoorSound();
static void setCabinDoor(int isOpen, int isMove);
static void taskCabinDoorSound();
static void moveLever();
static void taskCloseCabin();
static void removeOl16();
static void taskMessage();

void R301Init() {
    g_DataManager.loadWait(OBJ_ID_OMB2, RoomHeap, true);
    Room() = new cR301;
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_NEXT));
    Sce()->taskExec(taskCountDead, -1);
    Room()->Initialize();
    if (!ckRoomFlag(ROOM_BIT_OPENING)) {
        displayScrollLayer(LAYER_3, false);
        setExitDoor(true, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskOpening, -1);
        g_SceAt.SetEnable(AT_4);
    } else if (!ckRoomFlag(ROOM_BIT_BATTLE)) {
        displayScrollLayer(LAYER_3, false);
        setExitDoor(false, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskBattle, -1);
        g_SceAt.SetEnable(AT_4);
    } else if (ckRoomFlag(ROOM_BIT_BATTLE) & !ckRoomFlag(ROOM_BIT_CANNON_GAME)) {
        displayScrollLayer(LAYER_3, true);
        setExitDoor(false, false);
        setCabinDoor(true, false);
        Sce()->taskExec(taskCannonGame, -1);
        g_SceAt.SetEnable(AT_4);
        Sce()->taskExec(taskCloseCabin, -1);
    } else if (ckRoomFlag(ROOM_BIT_BATTLE) & ckRoomFlag(ROOM_BIT_CANNON_GAME) & !ckRoomFlag(ROOM_BIT_KEY)) {
        displayScrollLayer(LAYER_3, true);
        displayScrollLayer(LAYER_MAST, false);
        displayScrollLayer(LAYER_MAST_BROKEN, true);
        CollScr().SetLayerCollEnable(LAYER_MAST, false);
        CollScr().SetLayerCollEnable(LAYER_MAST_BROKEN, true);
        setExitDoor(false, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskKeyEm, -1);
        g_SceAt.SetDisable(AT_4);
        removeOl16();
    } else if (ckRoomFlag(ROOM_BIT_BATTLE) & ckRoomFlag(ROOM_BIT_CANNON_GAME) & ckRoomFlag(ROOM_BIT_KEY)) {
        displayScrollLayer(LAYER_3, true);
        displayScrollLayer(LAYER_MAST, false);
        displayScrollLayer(LAYER_MAST_BROKEN, true);
        CollScr().SetLayerCollEnable(LAYER_MAST, false);
        CollScr().SetLayerCollEnable(LAYER_MAST_BROKEN, true);
        setExitDoor(false, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskCabin, -1);
        g_SceAt.SetDisable(AT_4);
        removeOl16();
    }
    setDropItems();
    cOm4f *lever = (cOm4f *)objbaseArray.SearchOM("lever1");
    if (lever) {
        lever->setOpenCloseRot(0.17453292f, -PI / 2.0f);
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CANNON_GAME)) {
            lever->setLock(false);
            lever->setCloseFix();
            if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LEVER_SAVE) {
                setCabinDoor(false, false);
                g_SceAt.SetDisable(AT_CLOSE_CABIN);
            }
        } else {
            lever->setLock(false);
            lever->setOpenFix();
            lever->setLock(true);
        }
    }
    g_SceAt.AtDataSet_exec(AT_MESSAGE_0, -1, (void *)taskMessage, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_MESSAGE_1, -1, (void *)taskMessage, 0, AREA_TRG_NONE);
    getCockpit()->m_MiddleBoss.roomInit();
    bitOff(Sys.m_RoomWorkFlag, 31);
}

void R301Move() {
    moveLever();
}

/* the enemies that live, without the devils and without the one with a bar */
static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(em->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && em->checkDeadFlag() != true &&
            em->m_HpBarType != 1) {
            num++;
        }
    }
    return num;
}

static void taskCountDead() {
    Sce()->sleep(1);
    Room()->m_EmNum = getEmNum() + g_RoomSave.getFree(FREE_DEAD_NUM);
    while (1) {
        g_RoomSave.getFree(FREE_DEAD_NUM) = Room()->m_EmNum - getEmNum();
        Sce()->sleep(1);
    }
}

static void taskOpening() {
    Sce()->sleep(1);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING) {
        Sce()->exit();
    }
    while (!g_SceAt.isHit(AT_OPENING, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(3);
    }
    Event.playStartWait(0x3B);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

static void taskBattle() {
    Sce()->sleep(1);
    Snd.SetBgmState(BGM_STATE_1);
    cEmWrap em0(0);
    g_EmSet.setEm(0);
    em0.setDropItem(OBJ_ID_ITEM_LIFE_3D0);
    em0.StartAction();
    Room()->m_EmNum++;
    cEmWrap em1(1);
    g_EmSet.setEm(1);
    em1.setDropItem(OBJ_ID_ITEM_3C1);
    em1.StartAction();
    Room()->m_EmNum++;
    cEmWrap em2(2);
    g_EmSet.setEm(2);
    em2.setDropItem(OBJ_ID_ITEM_3C1);
    em2.StartAction();
    Room()->m_EmNum++;
    cEmWrap em3(3);
    g_EmSet.setEm(3);
    em3.setDropItem(OBJ_ID_ITEM_3C1);
    em3.StartAction();
    Room()->m_EmNum++;
    cEmWrap em4(4);
    g_EmSet.setEm(4);
    em4.setDropItem(OBJ_ID_ITEM_3C1);
    em4.StartAction();
    Room()->m_EmNum++;
    setExitDoor(false, false);
    while (!(em0.isDead() == true && em1.isDead() == true && em2.isDead() == true && em3.isDead() == true && em4.isDead() == true)) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(3);
    }
    Event.playStartWait(0x3C);
    Snd.SetBgmState(BGM_STATE_0);
    displayScrollLayer(LAYER_3, true);
    Sce()->taskExec(taskCloseCabin, -1);
    setCabinDoor(true, true);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BATTLE;
    cVec pos(3.6f, 11.67f, 100.3f);
    cVec ang(0.0f, -3.106686f, 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    taskCannonGame();
    Sce()->exit();
}

static void taskKeyEm() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CANNON_GAME)) {
        while (!bitTest(Room()->m_Flag, cR301::BIT_END)) {
            Sce()->sleep(1);
        }
    }
    Sce()->taskExec(taskGetKey, -1);
    cEmWrap em(EM_KEY);
    g_EmSet.setEm(EM_KEY);
    em.StartAction();
    Room()->m_EmNum++;
    em.SetKeepLength(25.0f);
    cGameObj *obj = (cGameObj *)g_EmManage.GetEm(em.m_No);
    if (obj) {
        g_CollSolidManage.SetPriority(obj, (cCollisionSolidManageUnit::ePRIORITY)4);
    }
    while (em.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->exit();
}

static void taskCannonGame() {
    while (!bitTest(Room()->m_Flag, cR301::BIT_READY)) {
        Sce()->sleep(1);
    }
    pl00 *pl = (pl00 *)Getplayer();
    pl->DiscardWeapon();
    pl->DiscardThrowObj();
    cEmWrap em(EM_CANNON_GAME);
    g_EmSet.setEm(EM_CANNON_GAME);
    Room()->m_EmNum++;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    em.setSuspend(false);
    Sce()->setCam("A00");
    Sce()->sleep(25);
    em.StartAction();
    Sce()->sleep(55);
    bitOn(Room()->m_Flag, cR301::BIT_SCENE_END);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->taskExec(taskMastBreak, -1);
    while (!bitTest(Room()->m_Flag, cR301::BIT_END)) {
        if (bitTest(Room()->m_Flag, cR301::BIT_PL_DAMAGE)) {
            em.StartAction();
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CANNON_GAME;
    g_RoomSave.setEmDeadFlag(EM_CANNON_GAME);
    g_EmManage.ReleaseEmAll();
    cVec pos(-6.7f, 5.0f, 32.2f);
    cVec ang(0.0f, PI, 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    Sce()->taskExec(taskKeyEm, -1);
    Sce()->exit();
}

static void taskMastBreak() {
    while (!bitTest(Room()->m_Flag, cR301::BIT_BREAK)) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A01");
    Sce()->sleep(135);
    bitOn(Room()->m_Flag, cR301::BIT_BREAK_END);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->exit();
}

static void taskGetKey() {
    Sce()->sleep(1);
    while (CoreSave.getKeyNum() == 0) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    Sce()->sleep(10);
    setCabinDoor(true, true);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_KEY;
    Sce()->taskExec(taskCabin, -1);
    Sce()->exit();
}

/* the battle in the cabin */
static void taskCabin() {
    Sce()->sleep(1);
    while (1) {
        if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_KEY) && g_SceAt.isHit(AT_CABIN, SCE_HIT_IN)) {
            break;
        }
        Sce()->sleep(1);
    }
    cEmWrap em0(EM_CABIN_0);
    cEmWrap em1(EM_CABIN_1);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    g_EmSet.setEm(em0.m_No);
    em0.StartAction();
    em0.setMutekiTimer(45.0f);
    Room()->m_EmNum++;
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    em1.setMutekiTimer(45.0f);
    Room()->m_EmNum++;
    Sce()->setCam("A03");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    setCabinDoor(false, true);
    while (!(em0.isDead() == true && em1.isDead() == true)) {
        Sce()->sleep(1);
    }
    Sce()->sleep(15);
    while (1) {
        bool found = false;
        for (EM_NODE *node = g_EmManage.m_List.m_pTop; node; node = node->m_pNext) {
            if (node->m_pEm && node->m_pEm->m_HpBarType) {
                found = true;
            }
        }
        if (!found) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->sleep(15);
    setExitDoor(true, true);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_NEXT));
    Sce()->exit();
}

/* what the boxes and barrels hold */
static void setDropItems() {
    {
        int items[ITEM_BOX_NUM] = {0x9C0, 0x9C1, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};
        const char *names[ITEM_BOX_NUM] = {"box00", "box01", "box02", "box03", "box04", "box05"};
        for (int i = 0; i < ITEM_BOX_NUM; i++) {
            int no = (int)(Rnd() % 100 + Rnd() % 50) % ITEM_BOX_NUM;
            int old = items[i];
            items[i] = items[no];
            items[no] = old;
        }
        for (int i = 0; i < ITEM_BOX_NUM; i++) {
            cOmBase *box = objbaseArray.SearchOM(names[i]);
            if (box) {
                box->m_DropItem = items[i];
            }
        }
    }
    {
        int items[ITEM_BOX_NUM] = {0x9C0, 0x9C0, 0x9C1, 0x9C1, 0xFFFF, 0xFFFF};
        const char *names[ITEM_BOX_NUM] = {"taru08", "taru09", "taru10", "taru11", "taru12", "taru13"};
        for (int i = 0; i < ITEM_BOX_NUM; i++) {
            int no = (int)(Rnd() % 100 + Rnd() % 50) % ITEM_BOX_NUM;
            int old = items[i];
            items[i] = items[no];
            items[no] = old;
        }
        for (int i = 0; i < ITEM_BOX_NUM; i++) {
            cOmBase *barrel = objbaseArray.SearchOM(names[i]);
            if (barrel) {
                barrel->m_DropItem = items[i];
            }
        }
    }
    cOmBase *obj = objbaseArray.SearchOM("tre00");
    if (obj) {
        obj->m_DropItem = OBJ_ID_ITEM_KEY;
    }
    obj = objbaseArray.SearchOM("tre01");
    if (obj) {
        obj->m_DropItem = 0x90A;
    }
}

static void setExitDoor(int isOpen, int isMove) {
    cOmDoor2 *doorL = (cOmDoor2 *)objbaseArray.SearchOM("doorA");
    cOmDoor2 *doorR = (cOmDoor2 *)objbaseArray.SearchOM("doorB");
    if (doorL && doorR) {
        if (isOpen) {
            if (isMove) {
                doorL->setOpen();
                doorR->setOpen();
                Snd.SeCall(SE_BLK_2, 0x84, *doorL, 0, 0, 0, 0);
            } else {
                doorL->setOpenFix();
                doorR->setOpenFix();
            }
        } else {
            if (isMove) {
                doorL->setClose();
                doorR->setClose();
                Snd.SeCall(SE_BLK_2, 0x82, *doorL, 0, 0, 0, 0);
                Sce()->taskExec(taskExitDoorSound, -1);
            } else {
                doorL->setCloseFix();
                doorR->setCloseFix();
            }
        }
    }
}

/* the sound at the end of the way */
static void taskExitDoorSound() {
    Sce()->sleep(20);
    cOmDoor2 *door = (cOmDoor2 *)objbaseArray.SearchOM("doorA");
    if (door) {
        Snd.SeCall(SE_BLK_2, 0x83, *door, 0, 0, 0, 0);
    }
    Sce()->exit();
}

static void setCabinDoor(int isOpen, int isMove) {
    cOmDoor2 *doorL = (cOmDoor2 *)objbaseArray.SearchOM("doorC");
    cOmDoor2 *doorR = (cOmDoor2 *)objbaseArray.SearchOM("doorD");
    if (doorL && doorR) {
        if (isOpen) {
            if (isMove) {
                doorL->setOpen();
                doorR->setOpen();
                Snd.SeCall(SE_BLK_2, 0x84, *doorL, 0, 0, 0, 0);
            } else {
                doorL->setOpenFix();
                doorR->setOpenFix();
            }
        } else {
            if (isMove) {
                doorL->setClose();
                doorR->setClose();
                Snd.SeCall(SE_BLK_2, 0x82, *doorL, 0, 0, 0, 0);
                Sce()->taskExec(taskCabinDoorSound, -1);
            } else {
                doorL->setCloseFix();
                doorR->setCloseFix();
            }
        }
    }
}

/* the sound at the end of the way */
static void taskCabinDoorSound() {
    Sce()->sleep(20);
    cOmDoor2 *door = (cOmDoor2 *)objbaseArray.SearchOM("doorC");
    if (door) {
        Snd.SeCall(SE_BLK_2, 0x83, *door, 0, 0, 0, 0);
    }
    Sce()->exit();
}

/* the lever starts the game with the cannons */
static void moveLever() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LEVER)) {
        cOm4f *lever = (cOm4f *)objbaseArray.SearchOM("lever1");
        if (lever && lever->isOpen()) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LEVER_SAVE;
            SaveManager()->setCheckPoint(false, 0, 0);
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LEVER;
            if (Room()->m_Mode == cR301::MODE_START_WAIT) {
                Room()->m_Mode = cR301::MODE_START;
            }
            lever->setLock(true);
        }
    }
    Room()->Main();
}

static void taskCloseCabin() {
    Sce()->sleep(1);
    while (!g_SceAt.isHit(AT_CLOSE_CABIN, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    Sce()->sleep(10);
    setCabinDoor(false, true);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* GUESS: the name; the thing that turns about its foot goes away at once */
static void removeOl16() {
    for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
        cObj *obj = *p;
        if (obj->m_Id == OBJ_ID_OL16) {
            obj->m_Rno0 = 2; /* R0_die */
        }
    }
}

static void taskMessage() {
    Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
    Sce()->exit();
}
