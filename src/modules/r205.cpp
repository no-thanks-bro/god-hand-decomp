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
#include "cEvent.h"
#include "memory.h"
#include "cObjBaseArray.h"
#include "cOm4f.h"
#include "cOmb5.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "objId.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery that the player runs into */
enum {
    COLL_LAYER_OPEN = 1, /* the side room is open */
    COLL_LAYER_CLOSED = 2
};

/* the ways out of the room */
enum {
    JUMP_DOOR = 1
};

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000,
    MESS_UNLOCKED = 0x1001,
    MESS_KEY_ENEMY = 0x1002 /* what he says when he lies there */
};

/* a door that needs two keys, and a lever that lets four enemies out of a side room */
class cR205 {
public:
    cSceAtUnit m_KeyMess; /* 0x00 on the enemy who has a key */
};

enum {
    ROOM_FLAG_UNLOCKED = 0x80000000, /* the keys are in the door */
    ROOM_FLAG_LEVER = 0x40000000     /* the side room is open */
};

enum {
    FREE_KEY_NUM = 0 /* number of the free word that holds the keys in the door */
};

enum {
    KEY_NUM = 2
};

/* the bits of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_DOOR_OPEN = 27
};

enum {
    AT_ACTIVE_0 = 0,
    AT_ACTIVE_1 = 3,
    AT_ENEMY_0 = 4,
    AT_ENEMY_1 = 5
};

static cR205 *pRoom;
inline cR205 *&Room() { return pRoom; }

static void taskLockedDoor();
static void taskScene();
static void taskEnemy();
static void taskActive0();
static void taskActive1();
static void taskLever();
static void setKeyItem();
static void taskOpenDoor();
static void taskKeyEnemy();
static int isEmLeft();

void R205Init() {
    Room() = new cR205;
    g_DataManager.loadWait(OBJ_ID_OMB6, RoomHeap, true);
    g_SceAt.AtDataSet_exec(AT_ENEMY_0, -1, (void *)taskEnemy, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_ACTIVE_0, -1, (void *)taskActive0, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_ACTIVE_1, -1, (void *)taskActive1, 0, AREA_TRG_NONE);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_UNLOCKED)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)taskLockedDoor, 0, AREA_TRG_NONE);
    } else {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)taskScene, 0, AREA_TRG_NONE);
    }
    Sce()->taskExec(taskLever, -1);
    setKeyItem();
    SaveManager()->setCheckPoint(false, 0, 0);
}

void R205Move() {
}

static void taskLockedDoor() {
    if (CoreSave.getKeyNum() < KEY_NUM) {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED, (const char *)0, false, 0, 1);
    g_RoomSave.getFree(FREE_KEY_NUM) += CoreSave.getKeyNum();
    CoreSave.setKeyNum(0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_UNLOCKED;
    g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)taskScene, 0, AREA_TRG_NONE);
    Sce()->exit();
}

/* the way out: a scene is played in another room */
static void taskScene() {
    Event.playStartWait(0x1E);
    Event.setReserveEvent(0x03, 0x203, cVec(0.06f, 0.02f, 14.46f), RAD(179.0f));
    Event.setReserveEventSaveEnable2();
    Event.beginReserveEventJump(0x110, 0);
    Sce()->exit();
}

/* two enemies come to the player */
static void taskEnemy() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap *pEms[] = {&em0, &em1};
    for (u32 i = 0; i < sizeof(pEms) / sizeof(pEms[0]); i++) {
        if (!pEms[i]->CkActive()) {
            g_EmManage.GetEm(pEms[i]->m_No)->setGoto(*Getplayer()->getPos(), EM00_GOTO_0, 0, 30.0f);
        }
    }
    g_SceAt.SetDisable(AT_ENEMY_0);
    g_SceAt.SetDisable(AT_ENEMY_1);
    Sce()->exit();
}

static void taskActive0() {
    cOmb5 *pOm0 = (cOmb5 *)objbaseArray.SearchOM("ar_01");
    cOmb5 *pOm1 = (cOmb5 *)objbaseArray.SearchOM("ar_03");
    cOmb5 *pOm2 = (cOmb5 *)objbaseArray.SearchOM("ar_05");
    if (pOm0) {
        pOm0->setActive(true);
    }
    if (pOm1) {
        pOm1->setActive(true);
    }
    if (pOm2) {
        pOm2->setActive(true);
    }
    g_SceAt.SetDisable(AT_ACTIVE_0);
    Sce()->exit();
}

static void taskActive1() {
    cOmb5 *pOm0 = (cOmb5 *)objbaseArray.SearchOM("ar_01");
    cOmb5 *pOm1 = (cOmb5 *)objbaseArray.SearchOM("ar_03");
    cOmb5 *pOm2 = (cOmb5 *)objbaseArray.SearchOM("ar_05");
    if (pOm0) {
        pOm0->setActive(false);
    }
    if (pOm1) {
        pOm1->setActive(false);
    }
    if (pOm2) {
        pOm2->setActive(false);
    }
    g_SceAt.SetDisable(AT_ACTIVE_1);
    Sce()->exit();
}

/* the lever opens the side room and four enemies come out of it, one of them with a key */
static void taskLever() {
    cEmWrap em0(8);
    cEmWrap em1(9);
    cEmWrap em2(11);
    cEmWrap keyEm(10);
    cEmWrap *pEms[] = {&em0, &em1, &em2, &keyEm};
    u32 i;
    cOm4f *pLever = (cOm4f *)objbaseArray.SearchOM("lv_01");
    cOmBase *pDoor = objbaseArray.SearchOM("dr_01");
    g_CollScr.SetLayerCollEnable(COLL_LAYER_CLOSED, true);
    g_CollScr.SetLayerCollEnable(COLL_LAYER_OPEN, false);
    if (!pLever) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LEVER;
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LEVER)) {
        while (!pLever->isOpen()) {
            Sce()->sleep(1);
        }
        pLever->setLock(true);
        for (i = 0; i < sizeof(pEms) / sizeof(pEms[0]); i++) {
            cEmWrap *pEm = pEms[i];
            g_EmSet.setEm(pEm->m_No);
        }
        cVec pos = ZeroVec;
        Room()->m_KeyMess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_KeyMess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        Room()->m_KeyMess.m_Mess.m_MessNo = MESS_KEY_ENEMY;
        g_SceAt.addUnitData(&Room()->m_KeyMess, SCE_PRIORITY_1, g_EmManage.GetEm(keyEm.m_No), -1);
        Sce()->taskExec(taskKeyEnemy, -1);
        Sce()->startSoftEvent(SOFT_EVENT_0);
        for (i = 0; i < sizeof(pEms) / sizeof(pEms[0]); i++) {
            pEms[i]->setSuspend(false);
            if (i != 3) {
                pEms[i]->setAlphaMode(false);
            }
        }
        Sce()->setCam("A00");
        Sce()->taskExec((void *)taskOpenDoor, 0, -1);
        Sce()->sleep(75);
        Sce()->setCam("A01");
        Sce()->waitCam();
        Sce()->endSoftEvent();
    } else {
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_DOOR_OPEN);
        if (pDoor) {
            bitOn(pDoor->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
            ReleaseObj(pDoor);
        }
        if (pLever) {
            pLever->setOpenFix();
            pLever->setLock(true);
        }
    }
    while (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_DOOR_OPEN)) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LEVER;
    g_CollScr.SetLayerCollEnable(COLL_LAYER_CLOSED, false);
    g_CollScr.SetLayerCollEnable(COLL_LAYER_OPEN, true);
    Sce()->exit();
}

/* the first two enemies leave a key each */
static void setKeyItem() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    em0.setDropItem(OBJ_ID_ITEM_KEY);
    em1.setDropItem(OBJ_ID_ITEM_KEY);
}

/* the door of the side room slides away */
static void taskOpenDoor() {
    cOmBase *pDoor = objbaseArray.SearchOM("dr_01");
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_SLIDE, -1, -1, 0, 0);
    if (pDoor) {
        pDoor->setScrSollEnable(false);
        f32 speed = 0.1f;
        f32 way = speed;
        pDoor->m_pPos->z += speed;
        do {
            Sce()->sleep(1);
            if (!(way < 10.0f)) {
                break;
            }
            way += speed;
            pDoor->m_pPos->z += speed;
        } while (1);
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_DOOR_OPEN);
        bitOn(pDoor->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
        ReleaseObj(pDoor);
    }
    Sce()->exit();
}

/* the enemy with the key runs away when all others are dead; the message goes with him */
static void taskKeyEnemy() {
    cEmWrap keyEm(10);
    Room()->m_KeyMess.SetDisable(0);
    while (1) {
        if (keyEm.isDead()) {
            Sce()->exit();
            return;
        }
        if (!isEmLeft()) {
            break;
        }
        Sce()->sleep(1);
    }
    keyEm.setDropItem((eObjId)(OBJ_ID_ITEM_GOD_REEL + COMMAND_CHAIN_YANKER));
    keyEm.StartEscape();
    Room()->m_KeyMess.SetEnable(0);
    while (keyEm.GetVital()) {
        Sce()->sleep(1);
    }
    Room()->m_KeyMess.SetDisable(0);
    Sce()->exit();
}

static int isEmLeft() {
    cEmWrap em0(4);
    cEmWrap em1(5);
    cEmWrap em2(8);
    cEmWrap em3(9);
    cEmWrap em4(11);
    cEmWrap *pEms[] = {&em0, &em1, &em2, &em3, &em4};
    for (u32 i = 0; i < sizeof(pEms) / sizeof(pEms[0]); i++) {
        if (!pEms[i]->isDead()) {
            return 1;
        }
    }
    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && pEm->m_HpBarType == 1) {
            return 1;
        }
    }
    return 0;
}
