#include <new>

#include "cArea.h"
#include "cCollisionScroll.h"
#include "cDataManager.h"
#include "cEm30.h"
#include "cEmManage.h"
#include "cEmWrap.h"
#include "memory.h"
#include "cModel.h"
#include "cObjBaseArray.h"
#include "cOl21.h"
#include "cOl22.h"
#include "cOm4f.h"
#include "cOm5a.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "pl00.h"
#include "rnd.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_SCARY_PET = 0x1000,
    MESS_PET_OF_SHANNON = 0x1001
};

/* a bridge that an enemy lets down with a lever, and platforms that float; the player jumps on them with the action button */
class cR608 {
public:
    enum {
        FLOAT_NUM = 3
    };

    cOm4f *m_pLever;            /* 0x00 */
    cOl22 *m_pBridge;           /* 0x04 */
    cOl21 *m_pFloat[FLOAT_NUM]; /* 0x08 */
    cArea::Point m_Corner[cArea::CORNER_NUM]; /* 0x14 the place for the jump, seen from its platform */
};

enum {
    ROOM_FLAG_DOOR = 0x80000000,  /* the player went through the door */
    ROOM_FLAG_BRIDGE = 0x40000000 /* he went over the bridge */
};

/* the numbers of the places */
enum {
    AT_BRIDGE_END = 1,
    AT_FLOAT_MOVE = 2, /* two for each platform: it moves from one to the other */
    AT_JUMP = 8,       /* one for each jump; the first three move with the platforms */
    AT_DOOR = 11,
    AT_BRIDGE = 14,
    AT_LEVER = 15,
    AT_MESS_1 = 16,
    AT_MESS_0 = 17,

    JUMP_NUM = 6
};

static cR608 *pRoom;
inline cR608 *&Room() { return pRoom; }

static void taskGuard();
static void taskSave();
static void initBridge();
static void taskBridge();
static void initFloat();
static void taskJumpArea();
static void taskJump(u32 no);
static void taskDoor();
static void taskMess1();
static void taskMess0();

void R608End();

void R608Init() {
    Room() = new cR608;
    g_DataManager.loadWait(OBJ_ID_OMAF, RoomHeap, true);
    Sce()->taskExec(taskSave, -1);
    initBridge();
    initFloat();
    Sce()->taskExec(taskGuard, -1);
    g_SceAt.AtDataSet_exec(AT_MESS_1, -1, (void *)taskMess1, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_MESS_0, -1, (void *)taskMess0, 0, AREA_TRG_NONE);
    Sce()->SetRoomExitFunc((void *)R608End, 0);
}

void R608Move() {
}

void R608End() {
}

/* the enemies behind the bridge cannot be hurt before the player is there; the last one attacks when the others are dead */
static void taskGuard() {
    cEmWrap em[4] = {2, 3, 4, 5};
    while (!em[0].isDead() || !em[1].isDead() || !em[2].isDead() || !em[3].isDead()) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BRIDGE)) {
            for (u32 i = 0; i < ARRAY_NUM(em); i++) {
                em[i].setMutekiTimer(2.0f);
                em[i].setLockOff(true);
            }
        } else {
            for (u32 i = 0; i < ARRAY_NUM(em); i++) {
                em[i].setLockOff(false);
            }
        }
        if (!em[3].CkActive() && em[0].isDead() && em[1].isDead() && em[2].isDead()) {
            em[3].setGoto(em[3].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

static void taskSave() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR)) {
        while (!g_SceAt.isHit(AT_DOOR, SCE_HIT_IN)) {
            Sce()->sleep(1);
        }
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOOR;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BRIDGE)) {
        while (!g_SceAt.isHit(AT_BRIDGE, SCE_HIT_IN)) {
            Sce()->sleep(1);
        }
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BRIDGE;
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    g_SceAt.SetDisable(AT_BRIDGE);
    Sce()->exit();
}

static void initBridge() {
    cOm4f *pLever = (cOm4f *)objbaseArray.SearchOM("Lever");
    Room()->m_pLever = pLever;
    if (Room()->m_pLever) {
        Room()->m_pLever->setOpenCloseRot(-RAD(70.0f), 0.0f);
        Room()->m_pLever->setEventMode(false);
        cOl22 *pBridge = (cOl22 *)objbaseArray.SearchOM("bridge");
        Room()->m_pBridge = pBridge;
        if (Room()->m_pBridge) {
            cOmBase *pChair = objbaseArray.SearchOM("isu001");
            if (pChair) {
                pChair->m_OmFlag |= 1 << cOmBase::OM_FLAG_NO_DAMAGE;
                if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BRIDGE)) {
                    Room()->m_pLever->setCloseFix();
                    Room()->m_pBridge->setCloseFix();
                    g_CollScr.SetCollEnable("STOP_001", true);
                    g_CollScr.SetCollEnable("Bridge_W", false);
                    g_CollScr.SetCollEnable("Bridge_F", false);
                    Sce()->taskExec(taskBridge, -1);
                } else {
                    Room()->m_pLever->setLock(true);
                    Room()->m_pLever->setOpenFix();
                    Room()->m_pBridge->setOpenFix();
                    g_CollScr.SetCollEnable("STOP_001", false);
                    g_CollScr.SetCollEnable("Bridge_W", true);
                    g_CollScr.SetCollEnable("Bridge_F", true);
                    cEmWrap em0(0);
                    cEmWrap em1(1);
                    g_EmManage.GetEm(em0.m_No)->setR608EventEnd();
                    em1.release();
                }
            }
        }
    }
}

/* the enemy 1 runs to the lever, then the bridge comes down */
static void taskBridge() {
    while (!g_SceAt.isHit(AT_LEVER, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    cEmWrap em0(0);
    cEmWrap em1(1);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    em0.setSuspend(false);
    em1.setSuspend(false);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    Sce()->setCam("A01");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    while (!g_SceAt.AtHitCheckNo(em1.getPos(), AT_BRIDGE_END)) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    em1.setSuspend(false);
    em0.setSuspend(false);
    Snd.SeCall(SE_BLK_ROOM, 52, -1, -1, 0, 0);
    Sce()->setCam("A00");
    ((cEm30 *)g_EmManage.GetEm(em1.m_No))->setEvent();
    Sce()->sleep(84);
    em0.StartAction();
    if (Room()->m_pLever) {
        Room()->m_pLever->setOpen();
        cOm4f *pLever = Room()->m_pLever;
        pLever->setLock(true);
        while (!Room()->m_pLever->isOpen()) {
            Sce()->sleep(1);
        }
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    if (Room()->m_pBridge) {
        Room()->m_pBridge->setOpen();
        while (!Room()->m_pBridge->isOpen()) {
            Sce()->sleep(1);
        }
    }
    g_CollScr.SetCollEnable("STOP_001", false);
    g_CollScr.SetCollEnable("Bridge_W", true);
    g_CollScr.SetCollEnable("Bridge_F", true);
    Sce()->exit();
}

static void initFloat() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR) {
        cOm5a *pDoor = (cOm5a *)objbaseArray.SearchOM("door");
        if (pDoor) {
            pDoor->setOpenFix();
            pDoor->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    } else {
        Sce()->taskExec(taskDoor, -1);
    }
    const char *name[cR608::FLOAT_NUM] = {"Float01", "Float02", "Float03"};
    cVec from;
    cVec to;
    for (int i = 0; i < cR608::FLOAT_NUM; i++) {
        cOl21 *pObj = (cOl21 *)objbaseArray.SearchOM(name[i]);
        Room()->m_pFloat[i] = pObj;
        if (Room()->m_pFloat[i]) {
            cSceAtUnit *pUnit = g_SceAt.getUnit(AT_JUMP + i);
            for (int j = 0; j < cArea::CORNER_NUM; j++) {
                Room()->m_Corner[j].x = pUnit->m_Area.m_Corner[j].x - Room()->m_pFloat[i]->getPos()->x;
                Room()->m_Corner[j].z = pUnit->m_Area.m_Corner[j].z - Room()->m_pFloat[i]->getPos()->z;
            }
            g_SceAt.getCenterPos(AT_FLOAT_MOVE + i * 2, from);
            g_SceAt.getCenterPos(AT_FLOAT_MOVE + 1 + i * 2, to);
            Room()->m_pFloat[i]->initMove(from, to, 240.0f + fRand1_1() * 30.0f);
        }
    }
    for (int i = 0; i < JUMP_NUM; i++) {
        g_SceAt.AtDataSet_exec(AT_JUMP + i, -1, (void *)taskJump, (void *)i, AREA_TRG_NONE);
    }
    Sce()->taskExec(taskJumpArea, -1);
}

/* the places for the jump move with the platforms */
static void taskJumpArea() {
    while (1) {
        for (int i = 0; i < cR608::FLOAT_NUM; i++) {
            cSceAtUnit *pUnit = g_SceAt.getUnit(AT_JUMP + i);
            if (Room()->m_pFloat[i]) {
                cVec pos = *Room()->m_pFloat[i]->getPos();
                for (int j = 0; j < cArea::CORNER_NUM; j++) {
                    pUnit->m_Area.m_Corner[j].x = pos.x + Room()->m_Corner[j].x;
                    pUnit->m_Area.m_Corner[j].z = pos.z + Room()->m_Corner[j].z;
                }
            }
        }
        for (int i = 0; i < JUMP_NUM; i++) {
            if (((pl00 *)Getplayer())->ckAtkActBtnEnable()) {
                g_SceAt.SetEnable(AT_JUMP + i);
            } else {
                g_SceAt.SetDisable(AT_JUMP + i);
            }
        }
        Sce()->sleep(1);
    }
}

static void taskJump(u32 no) {
    /* where a jump from a fixed place begins */
    struct JUMP_DATA {
        cVec pos;
        f32 angY;
    };
    static JUMP_DATA data[JUMP_NUM] = {
        {cVec(0.0f, 0.0f, 0.0f), -2.85f},
        {cVec(0.0f, 0.0f, 0.0f), -2.85f},
        {cVec(0.0f, 0.0f, 0.0f), -2.85f},
        {cVec(-58.04f, -26.4f, 48.54f), -2.65f},
        {cVec(9.49f, -24.2f, 68.65f), -1.53f},
        {cVec(-1.21f, -24.28f, 69.03f), 1.59f}
    };

    if (no >= 4) {
        Getplayer()->setPos(data[no].pos);
        ((pl00 *)Getplayer())->setJump(data[no].angY);
    } else {
        ((pl00 *)Getplayer())->setJump(Getplayer()->getRot()->y);
    }
    if (no < cR608::FLOAT_NUM) {
        if (Room()->m_pFloat[no]) {
            Room()->m_pFloat[no]->setCollisionActive(false, 10.0f);
        }
    }
    Sce()->exit();
}

static void taskDoor() {
    cOm5a *pDoor = (cOm5a *)objbaseArray.SearchOM("door"); /* not used */
    while (!((cOm5a *)objbaseArray.SearchOM("door"))->isOpen()) {
        Sce()->sleep(1);
    }
    ((cOm5a *)objbaseArray.SearchOM("door"))->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    Sce()->exit();
}

static void taskMess1() {
    Sce()->execUpCut(MESS_PET_OF_SHANNON, (const char *)0, false, 0, 1);
    Sce()->exit();
}

static void taskMess0() {
    Sce()->execUpCut(MESS_SCARY_PET, (const char *)0, false, 0, 1);
    Sce()->exit();
}
