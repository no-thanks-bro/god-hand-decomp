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
#include "cObjBaseArray.h"
#include "cOmDoor.h"
#include "cOmDoor2.h"
#include "cOmItem.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "capVu0.h"
#include "dbObj.h"
#include "espSys.h"
#include "ev61.h"
#include "pl00.h"
#include "r6xx.h"
#include "types.h"
#include "vec.h"

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_GATE_CLOSE = 144,
    SE_WHEEL = 148
};

/* The room in which three people are tied to a wheel that turns. Whoever is not saved in time is gone; the ones that are
   left give the player a present. Behind the room a gate shuts, and the object cOm50 comes again and again. */
class cR601 {
public:
    enum { HUMAN_NUM = 3 };

    void Initialize();

    cOmBase *m_pWheel;           /* 0x00 */
    f32 m_Time;                  /* 0x04 until the fight is over by itself */
    f32 m_HumanTime[HUMAN_NUM];  /* 0x08 until each of the three is gone */
    eSndId m_WheelSe;            /* 0x14 */
};

/* the flags of the room */
enum {
    ROOM_FLAG_EVENT = 0x80000000, /* the scene with the three people is over */
    ROOM_FLAG_GATE = 0x40000000   /* the gate behind the player is shut */
};
/* the bits of Sys.m_RoomWorkFlag */
enum {
    BIT_BATTLE = 31, /* the first scene was shown */
    BIT_HUMAN_0 = 30, /* that one is gone; the next two bits are for the others */
    BIT_HUMAN_1 = 29,
    BIT_HUMAN_2 = 28,
    BIT_BOSS = 27 /* the last two enemies fight */
};
/* the same ones for ckEventFlag */
enum {
    EVENT_FLAG_HUMAN = 31 - BIT_HUMAN_0, /* one for each of the three */
    EVENT_FLAG_BOSS = 31 - BIT_BOSS
};

enum {
    AT_BATTLE = 0,
    AT_DOOR_0 = 1,
    AT_DOOR_1 = 2,
    AT_EM_GOAL = 3,
    AT_GATE = 6
};

/* setGate */
enum {
    GATE_OPEN,
    GATE_CLOSE,
    GATE_OPEN_FIX, /* ..._FIX: at once */
    GATE_CLOSE_FIX
};

/* setDoor */
enum {
    DOOR_MODE_OPEN,
    DOOR_MODE_CLOSE_FIX,
    DOOR_MODE_OPEN_FIX /* does nothing here */
};

static cR601 *pRoom;
inline cR601 *&Room() { return pRoom; }

/* GUESS: the names; the flags of the room that are not saved, counted from the highest one */
inline u8 ckEventFlag(int no) {
    if (no < 64) {
        return bitCkTop(&Sys.m_RoomWorkFlag, no);
    }
    return false;
}

inline void onEventFlag(int no) {
    if (no < 64) {
        bitOnTop(&Sys.m_RoomWorkFlag, no);
    }
}

static void taskOm50();
static void taskGate();
static void taskEm();
static void initBattle();
static void taskBattle();
static void startEscape(cEmWrap *pEm);
static void taskWheel();
static void setDoor(int mode, int no);
static void setGate(int mode);

void R601End();

void R601Init() {
    Room() = new cR601;
    Room()->Initialize();
    g_DataManager.loadWait(OBJ_ID_OM50, RoomHeap, true);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE) {
        for (int i = 0; i < cR601::HUMAN_NUM; i++) {
            cEmWrap em(i + 2);
            em.release();
        }
        setGate(GATE_CLOSE_FIX);
        g_CollScr.SetCollEnable("EX_WAL01", true);
        Sce()->taskExec(taskOm50, -1);
        cEmWrap ems[] = {15, 16, 17, 18};
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            g_EmSet.setEm(ems[i].getNo());
        }
    } else {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT)) {
            initBattle();
            Sce()->setTaskNoStop(Sce()->taskExec(taskWheel, -1));
            Sce()->taskExec(taskEm, -1);
            g_SceAt.AtDataSet_exec(AT_BATTLE, -1, (void *)taskBattle, 0, AREA_TRG_NONE);
            setGate(GATE_CLOSE_FIX);
            g_CollScr.SetCollEnable("EX_WAL01", true);
        } else {
            for (int i = 0; i < cR601::HUMAN_NUM; i++) {
                cEmWrap em(i + 2);
                em.release();
            }
            setGate(GATE_OPEN_FIX);
            g_CollScr.SetCollEnable("EX_WAL01", false);
            cEmWrap ems[] = {15, 16, 17, 18};
            for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
                g_EmSet.setEm(ems[i].getNo());
            }
        }
        Sce()->taskExec(taskGate, -1);
    }
    Sce()->SetRoomExitFunc((void *)R601End, 0);
}

void R601Move() {
}

void R601End() {
}

void cR601::Initialize() {
}

/* makes a new cOm50 again and again */
static void taskOm50() {
    Sce()->sleep(30);
    while (1) {
        cObjBase *pObj = (cObjBase *)CreateObj(OBJ_ID_OM50, OBJ_ID_NONE);
        if (pObj) {
            pObj->Initialize();
        }
        f32 time = 280.0f;
        while (1) {
            time -= g_EmManage.GetSpeedRate();
            if (time <= 0.0f) {
                break;
            }
            Sce()->sleep(1);
        }
    }
}

static void taskGate() {
    while (!g_SceAt.isHit(AT_GATE, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A03");
    setGate(GATE_CLOSE);
    Sce()->sleep(20);
    Snd.SeCall(SE_BLK_ROOM, SE_GATE_CLOSE, -1, -1, 0, 0);
    SetEffect(eEffDataType_Room, eEffId_4, 0, 0, -1, EFF_OWNER_SAME);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_CollScr.SetCollEnable("EX_WAL01", true);
    Sce()->taskExec(taskOm50, -1);
    cVec pos(-45.92f, -153.11f, 16.24f);
    cVec ang(0.0f, 0.97f, 0.0f);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE;
    SaveManager()->setCheckPoint(false, &pos, &ang);
    Sce()->exit();
}

/* the enemies come in four groups, at last the two strong ones */
static void taskEm() {
    while (!bitCk(&Sys.m_RoomWorkFlag, BIT_BATTLE)) {
        Sce()->sleep(1);
    }
    {
        cEmWrap ems[] = {5, 6, 7};
        for (int i = 0; i < 2; i++) {
            if (!ems[i].CkActive()) {
                ems[i].setGoto(ems[i].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            }
        }
        waitEmDead(ems, 2);
        if (!ems[2].CkActive()) {
            ems[2].setGoto(ems[2].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
        waitEmDead(ems, 3);
    }
    {
        cEmWrap ems[] = {8, 9, 10, 11};
        if (!g_SceAt.isHit(AT_DOOR_0, SCE_HIT_IN)) {
            Sce()->waitEventStartOk();
            Sce()->startSoftEvent(SOFT_EVENT_0);
            Sce()->setCam("A00");
            setDoor(DOOR_MODE_OPEN, 0);
            for (int i = 0; i < 2; i++) {
                if (!ems[i].CkActive()) {
                    ems[i].setSuspend(false);
                    ems[i].setGoto(cVec(-70.98f, -146.47f, 29.15f), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
                }
            }
            Sce()->waitCam();
            Sce()->endSoftEvent();
        } else {
            setDoor(DOOR_MODE_OPEN, 0);
            for (int i = 0; i < 2; i++) {
                if (!ems[i].CkActive()) {
                    ems[i].setSuspend(false);
                    ems[i].setGoto(cVec(-70.98f, -146.47f, 29.15f), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
                }
            }
        }
        waitEmDead(ems, 2);
        if (!ems[2].CkActive()) {
            ems[2].setGoto(ems[2].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
        if (!ems[3].CkActive()) {
            ems[3].setGoto(ems[3].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
        waitEmDead(ems, 4);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A01");
    setDoor(DOOR_MODE_OPEN, 1);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    while (!g_SceAt.isHit(AT_DOOR_1, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_DOOR_1);
    Sce()->sleep(90);
    {
        cVec pos;
        g_SceAt.getCenterPos(AT_EM_GOAL, pos);
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_0) || !bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_1) || !bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_2)) {
            cEmWrap ems[] = {12, 13, 14};
            Sce()->waitEventStartOk();
            Sce()->startSoftEvent(SOFT_EVENT_0);
            for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
                ems[i].setSuspend(false);
                g_EmSet.setEm(ems[i].getNo());
                ems[i].setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            }
            Sce()->setCam("A02");
            Sce()->waitCam();
            Sce()->endSoftEvent();
            while (1) {
                int num = 0;
                for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
                    if (ems[i].isDead()) {
                        num++;
                    }
                }
                if (num >= 2) {
                    break;
                }
                Sce()->sleep(1);
            }
        }
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_0) || !bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_1) || !bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_2)) {
            cEmWrap ems[] = {19, 21, 20};
            Sce()->waitEventStartOk();
            Sce()->startSoftEvent(SOFT_EVENT_0);
            int emNum = CoreSave.getGameLevel() >= GAME_LEVEL_2 ? 3 : 2;
            for (int i = 0; i < emNum; i++) {
                g_EmSet.setEm(ems[i].getNo());
                ems[i].setSuspend(false);
                ems[i].setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            }
            Sce()->setCam("A02");
            Sce()->waitCam();
            Sce()->endSoftEvent();
            cEmWrap all[] = {12, 13, 14, 19, 21, 20};
            while (1) {
                int num = 0;
                for (u32 i = 0; i < ARRAY_NUM(all); i++) {
                    if (all[i].isDead()) {
                        num++;
                    }
                }
                if (num >= 4) {
                    break;
                }
                Sce()->sleep(1);
            }
        }
        cEmWrap ems[] = {0, 1};
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            ems[i].StartAction();
            ems[i].setGoto(ems[i].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
    }
    bitOn(Sys.m_RoomWorkFlag, BIT_BOSS);
    Sce()->exit();
}

static void initBattle() {
    bitOff(Sys.m_RoomWorkFlag, BIT_BATTLE);
    cOmBase *pWheel = objbaseArray.SearchOM("Handcart");
    Room()->m_pWheel = pWheel;
    setDoor(DOOR_MODE_CLOSE_FIX, 0);
    setDoor(DOOR_MODE_CLOSE_FIX, 1);
    Room()->m_HumanTime[0] = 7200.0f;
    Room()->m_HumanTime[1] = 10260.0f;
    Room()->m_HumanTime[2] = 14040.0f;
    bitOff(Sys.m_RoomWorkFlag, BIT_HUMAN_0);
    bitOff(Sys.m_RoomWorkFlag, BIT_HUMAN_1);
    bitOff(Sys.m_RoomWorkFlag, BIT_HUMAN_2);
    bitOff(Sys.m_RoomWorkFlag, BIT_BOSS);
}

static void taskBattle() {
    g_SceAt.SetDisable(AT_BATTLE);
    Sce()->waitEventStartOk();
    Snd.SeStop(Room()->m_WheelSe);
    Room()->m_WheelSe = SND_ID_0;
    if (Room()->m_pWheel) {
        bitOff(Room()->m_pWheel->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    }
    Event.playStartWait(0x60);
    if (Room()->m_pWheel) {
        bitOn(Room()->m_pWheel->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    }
    Sce()->sleep(10);
    bitOn(Sys.m_RoomWorkFlag, BIT_BATTLE);
    Room()->m_Time = 14400.0f;
    while (1) {
        int num = 0;
        f32 rate = g_EmManage.GetSpeedRate();
        cEmWrap ems[] = {0, 1};
        cEmWrap humans[] = {2, 3, 4};
        for (int i = 0; i < ARRAY_NUM(ems); i++) {
            if (ems[i].isDead()) {
                num++;
            }
            if (!ckEventFlag(EVENT_FLAG_BOSS)) {
                ems[i].setMutekiTimer(5.0f);
            }
        }
        Room()->m_Time -= rate;
        if (Room()->m_Time < 0.0f) {
            break;
        }
        if (num >= 2) {
            break;
        }
        if (ckEventFlag(EVENT_FLAG_HUMAN) && ckEventFlag(EVENT_FLAG_HUMAN + 1) && ckEventFlag(EVENT_FLAG_HUMAN + 2)) {
            break;
        }
        if (!ckEventFlag(EVENT_FLAG_BOSS)) {
            for (int i = 0; i < cR601::HUMAN_NUM; i++) {
                int no = EVENT_FLAG_HUMAN + i;
                Room()->m_HumanTime[i] -= rate;
                if (Room()->m_HumanTime[i] <= 0.0f && !ckEventFlag(no) && !humans[i].isDead()) {
                    humans[i].StartEscape();
                    onEventFlag(no);
                    startEscape(&humans[i]);
                }
            }
        }
        Sce()->sleep(1);
    }
    if (ckEventFlag(EVENT_FLAG_HUMAN) && ckEventFlag(EVENT_FLAG_HUMAN + 1) && ckEventFlag(EVENT_FLAG_HUMAN + 2)) {
        cEmWrap ems[] = {0, 1};
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            if (!ems[i].CkActive()) {
                ems[i].setGoto(ems[i].getPos(), EM00_GOTO_6, 0, EM00_GOTO_NO_LIMIT);
            }
        }
    }
    {
        cEmWrap ems[] = {0, 1, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 19, 21, 20};
        waitEmDead(ems, 15);
    }
    waitDevil();
    bool alive[cR601::HUMAN_NUM] = {true, true, true};
    for (int i = 0; i < cR601::HUMAN_NUM; i++) {
        if (ckEventFlag(EVENT_FLAG_HUMAN + i)) {
            alive[i] = false;
        }
    }
    if (alive[0] || alive[1] || alive[2]) {
        Sce()->waitEventStartOk();
        Snd.SeStop(Room()->m_WheelSe);
        Room()->m_WheelSe = SND_ID_0;
        if (Room()->m_pWheel) {
            bitOff(Room()->m_pWheel->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
        }
        SetEv61HumanAlive(alive[0], alive[1], alive[2]);
        Event.playStartWait(0x61);
        if (Room()->m_pWheel) {
            bitOn(Room()->m_pWheel->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
        }
        cEmWrap humans[] = {2, 3, 4};
        for (int i = 0; i < cR601::HUMAN_NUM; i++) {
            humans[i].release();
        }
        cVec itemPos[] = {
            cVec(-65.85f, -152.32f, -4.35f),
            cVec(-69.36f, -152.32f, -2.92f),
            cVec(-68.27f, -152.32f, -4.51f)
        };
        u32 itemId[] = {0xA67, OBJ_ID_ITEM_GOLD_2000, OBJ_ID_ITEM_3D1};
        for (int i = 0; i < cR601::HUMAN_NUM; i++) {
            if (alive[i]) {
                cOmItem *pItem = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
                if (pItem) {
                    pItem->Initialize();
                    pItem->setPos(itemPos[i]);
                    pItem->m_DropItem = itemId[i];
                }
            }
        }
        cVec pos(-71.91f, -152.68f, -8.72f);
        setPlayerPos(pos, 0.72f);
        ((pl00 *)Getplayer())->reset();
        ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    }
    cEmWrap ems[] = {15, 16, 17, 18};
    for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
        g_EmSet.setEm(ems[i].getNo());
    }
    Sce()->sleep(1);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EVENT;
    SaveManager()->setCheckPoint(false, 0, 0);
    g_CollScr.SetCollEnable("EX_WAL01", false);
    setGate(GATE_OPEN);
    Sce()->exit();
}

static void startEscape(cEmWrap *pEm) {
}

/* turns the wheel and the three people on it */
static void taskWheel() {
    f32 speed = 0.5f;
    cEmWrap human(2);
    if (!Room()->m_pWheel || human.isDead()) {
        Sce()->exit();
    }
    cVec ofs = *Room()->m_pWheel->getPos() - human.getPos();
    Room()->m_WheelSe = SND_ID_0;
    while (1) {
        cVec ang;
        f32 step = speed * g_EmManage.GetSpeedRate();
        if (!Room()->m_pWheel) {
            break;
        }
        if (Room()->m_WheelSe == SND_ID_0 && !bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT) && !bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SOFT_EVENT_PLAY)) {
            Room()->m_WheelSe = (eSndId)Snd.SeCall(SE_BLK_ROOM, SE_WHEEL, *Room()->m_pWheel, 0, 0, 0, 0);
        }
        if ((g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT)
            || (bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_0) && bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_1) && bitCk(&Sys.m_RoomWorkFlag, BIT_HUMAN_2))) {
            speed -= 0.01f;
            if (speed <= 0.0f) {
                Snd.SeStop(Room()->m_WheelSe);
                break;
            }
        }
        ang = *Room()->m_pWheel->getRot();
        ang.y += RAD(step);
        ang.y = Adjust_theta(ang.y);
        Room()->m_pWheel->setRot(ang);
        for (int i = 0; i < cR601::HUMAN_NUM; i++) {
            cEmWrap em(i + 2);
            cVec pos;
            cVec way(ofs);
            f32 angY = (f32)i * RAD(120.0f) - PI;
            if (!em.isDead()) {
                angY = Adjust_theta(angY + ang.y);
                VecRotY(way, way, angY);
                pos = *Room()->m_pWheel->getPos() + way;
                angY = Adjust_theta(angY + PI);
                em.setPos(pos, angY);
            }
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* no: 0 or 1, each door has two wings */
static void setDoor(int mode, int no) {
    cOmDoor *pDoorL;
    cOmDoor *pDoorR;
    if (no == 0) {
        pDoorL = (cOmDoor *)objbaseArray.SearchOM("door01");
        pDoorR = (cOmDoor *)objbaseArray.SearchOM("door02");
    } else {
        pDoorL = (cOmDoor *)objbaseArray.SearchOM("door03");
        pDoorR = (cOmDoor *)objbaseArray.SearchOM("door04");
    }
    if (pDoorL && pDoorR) {
        switch (mode) {
        case DOOR_MODE_OPEN:
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_TURN, -1, -1, 0, 0);
            pDoorL->setLock(false);
            pDoorR->setLock(false);
            pDoorL->setOpen(DOOR_OPEN_PLUS, false);
            pDoorR->setOpen(DOOR_OPEN_MINUS, false);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
            break;
        case DOOR_MODE_CLOSE_FIX:
            pDoorL->setClose(true);
            pDoorR->setClose(true);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
            break;
        case DOOR_MODE_OPEN_FIX:
            break;
        }
    }
}

static void setGate(int mode) {
    cOmDoor2 *pGate = (cOmDoor2 *)objbaseArray.SearchOM("gate01");
    if (pGate) {
        switch (mode) {
        case GATE_OPEN:
            pGate->setOpen();
            break;
        case GATE_OPEN_FIX:
            pGate->setOpenFix();
            break;
        case GATE_CLOSE:
            pGate->setClose();
            break;
        case GATE_CLOSE_FIX:
            pGate->setCloseFix();
            break;
        }
    }
}
