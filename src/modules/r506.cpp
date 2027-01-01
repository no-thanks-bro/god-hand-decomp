#include <new>

#include "cCockpit.h"
#include "cCoreSave.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cMessage.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "objId.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_DOOR = 1
};

/* the ways out of the room */
enum {
    JUMP_DOOR = 1
};

/* the texts of the room */
enum {
    MESS_ENCORE = 0x1003,
    MESS_MAN_BOOBS = 0x1004,
    MESS_GUITARISTS = 0x1005
};

/* two enemies who leave the key of the door, and their brother; a message stands where each of them died */
class cR506 {
public:
    cR506();

    static void DropTask(cR506 *pRoom);
    static void CheckTask();
    static void BrotherTask(cR506 *pRoom);
    static void BrotherEventTask(cR506 *pRoom);
    void SetRavelBrosMessage(const cVec &emPos);

    cSceAtUnit m_Mess0;       /* 0x000 */
    cSceAtUnit m_Mess1;       /* 0x09C */
    cSceAtUnit m_MessBrother; /* 0x138 */
};

enum {
    ROOM_FLAG_DOOR_OPEN = 0x80000000,    /* the key was used */
    ROOM_FLAG_OPENING = 0x40000000,      /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x20000000,        /* the first two enemies are dead */
    ROOM_FLAG_BROTHER = 0x10000000,      /* the brother has appeared */
    ROOM_FLAG_BROTHER_DEAD = 0x08000000  /* GUESS: this room only reads it */
};

static cR506 *pRoom;
inline cR506 *&Room() { return pRoom; }

void R506Init() {
    Room() = new cR506;
    getCockpit()->m_MiddleBoss.roomInit();
}

void R506Move() {
}

cR506::cR506() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BROTHER)) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
            Sce()->taskExec((void *)DropTask, this, -1);
        }
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BROTHER_DEAD)) {
        Sce()->taskExec((void *)BrotherEventTask, this, -1);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR_OPEN)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)CheckTask, this, AREA_TRG_NONE);
    }
}

void cR506::DropTask(cR506 *pRoom) {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Event.playStartWait(0x5C);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    SaveManager()->setCheckPoint(false, 0, 0);
    Snd.SetBgmState(BGM_STATE_1);
    cEmWrap em0(0);
    cEmWrap em1(1);
    em0.setDropItem(OBJ_ID_ITEM_LIFE_3C8);
    em1.setDropItem(OBJ_ID_ITEM_GOLD_1000_3D7);
    cVec keyPos;
    g_SceAt.getCenterPos(AT_DOOR, keyPos);
    while (!em0.isDead() || !em1.isDead()) {
        if (!em0.isDead()) {
            keyPos = em0.getPos();
        }
        if (!em1.isDead()) {
            keyPos = em1.getPos();
        }
        Sce()->sleep(1);
    }
    cGameObj *pKey = (cGameObj *)CreateObj(OBJ_ID_ITEM_KEY, OBJ_ID_NONE);
    if (pKey) {
        pKey->Initialize();
        pKey->setPos(keyPos);
    }
    Sce()->sleep(1);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    SaveManager()->setCheckPoint(false, 0, 0);
    {
        cVec pos = em0.getPos();
        pRoom->m_Mess0.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
        pRoom->m_Mess0.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        pRoom->m_Mess0.m_Mess.m_MessNo = MESS_ENCORE;
        g_SceAt.addUnitData(&pRoom->m_Mess0, SCE_PRIORITY_1, 0, -1);
        g_SceAt.AtDataSet_exec(&pRoom->m_Mess0, -1, (void *)BrotherTask, pRoom, AREA_TRG_NONE);
    }
    {
        cVec pos = em1.getPos();
        pRoom->m_Mess1.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
        pRoom->m_Mess1.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        pRoom->m_Mess1.m_Mess.m_MessNo = MESS_MAN_BOOBS;
        g_SceAt.addUnitData(&pRoom->m_Mess1, SCE_PRIORITY_1, 0, -1);
    }
    Snd.SetBgmState(BGM_STATE_0);
    Sce()->exit();
}

void cR506::CheckTask() {
    if (CoreSave.getKeyNum() > 0) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOOR_OPEN;
        CoreSave.setKeyNum(0);
        Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
        Sce()->execUpCut(cMessage::TEXT_UNLOCKED, (const char *)0, false, 0, 1);
        g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR));
    } else {
        Sce()->execUpCut(cMessage::TEXT_LOCKED, (const char *)0, false, 0, 1);
    }
    Sce()->exit();
}

void cR506::BrotherTask(cR506 *pRoom) {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BROTHER;
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->execUpCut(MESS_ENCORE, (const char *)0, false, 0, 1);
    Sce()->waitEventStartOk();
    Snd.BgmFadeOutAll(10.0f, BGM_PT_0, BGM_REQ_NONE);
    cEmWrap brother(2);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    g_EmSet.setEm(brother.m_No);
    brother.setSuspend(false);
    Sce()->sleep(241);
    Sce()->endSoftEvent();
    Snd.SetBgmState(BGM_STATE_1);
    g_SceAt.delUnitData(&pRoom->m_Mess0);
    g_SceAt.delUnitData(&pRoom->m_Mess1);
    brother.setDropItem(OBJ_ID_ITEM_GOLD_2000);
    while (!brother.isDead()) {
        Sce()->sleep(1);
    }
    pRoom->SetRavelBrosMessage(brother.getPos());
    Snd.SetBgmState(BGM_STATE_0);
    Sce()->exit();
}

void cR506::BrotherEventTask(cR506 *pRoom) {
    cEmWrap brother(3);
    g_EmSet.setEm(3);
    Snd.SetBgmState(BGM_STATE_1);
    while (!brother.isDead()) {
        Sce()->sleep(1);
    }
    pRoom->SetRavelBrosMessage(brother.getPos());
    Snd.SetBgmState(BGM_STATE_0);
    Sce()->exit();
}

void cR506::SetRavelBrosMessage(const cVec &emPos) {
    cVec pos = emPos;
    m_MessBrother.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
    m_MessBrother.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    m_MessBrother.m_Mess.m_MessNo = MESS_GUITARISTS;
    g_SceAt.addUnitData(&m_MessBrother, SCE_PRIORITY_1, 0, -1);
}
