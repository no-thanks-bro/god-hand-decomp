#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "memory.h"
#include "classFADE.h"
#include "cObjBaseArray.h"
#include "cOl1c.h"
#include "cOmeb.h"
#include "cOmSub.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "pl00.h"
#include "rnd.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_EXIT = 1
};

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_GATE = 16,
    SE_GATE_END = 17
};

/* The first enemies; when they are dead, two more open the gate from outside. The gate leads to the next room. */
class cR105 {
public:
    cR105() {}

    cOmSub m_Gate;   /* 0x000 */
    f32 m_WindTime;  /* 0x160 the wind in the flags, a gust that runs from one to the next */
    f32 m_WindWidth; /* 0x164 half the length of the gust */
    f32 m_WindSpeed; /* 0x168 */
};

enum {
    ROOM_FLAG_LEAVE = 0x80000000, /* the scene of the next room was started */
    ROOM_FLAG_PAPER = 0x40000000, /* the player has the paper */
    ROOM_FLAG_EVENT = 0x20000000, /* the scene at the area AT_MESS was shown */
    ROOM_FLAG_GATE = 0x10000000   /* the gate was opened */
};

enum {
    AT_START = 0,
    AT_EM_KEEP = 2, /* the two at the gate stay around here */
    AT_GATE = 3,
    AT_MESS = 4
};

static cR105 *pRoom;
inline cR105 *&Room() { return pRoom; }

static void taskStart();
static void taskGate();
static void taskMess();
static void taskLeave();
static void taskMoveGate(int isClose);
static void initGate();
static void createSign();

namespace {
void MoveFlag();
}

void R105PreInit() {
}

void R105Init() {
    Room() = new cR105;
    Sce()->taskExec(taskStart, -1);
    Sce()->taskExec(taskGate, -1);
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_CONTINUE)) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_PAPER)) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_PAPER;
            ((pl00 *)Getplayer())->setPaper();
        }
    } else {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_PAPER;
    }
    g_SceAt.AtDataSet_exec(AT_MESS, -1, (void *)taskMess, 0, AREA_TRG_NONE);
    initGate();
    Room()->m_WindTime = 0.0f;
    Room()->m_WindWidth = 0.5f;
    Room()->m_WindSpeed = 0.01f;
    if (CoreSave.getClearNum() == 0 && !CoreSave.isHard()) {
        createSign();
    }
}

void R105Move() {
    MoveFlag();
}

/* a sign with a text for the first game */
static void createSign() {
    getCockpit()->m_Tutorial.roomInit();
    g_DataManager.loadWait(OBJ_ID_OMEB, RoomHeap, true);
    cOmeb *pSign = (cOmeb *)CreateObj(OBJ_ID_OMEB, OBJ_ID_NONE);
    if (pSign) {
        pSign->Initialize();
        pSign->setPos(cVec(-9.5f, -1.3100001f, 59.35f));
        pSign->m_TutorialNo = 4;
    }
}

static void taskMess() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT)) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EVENT;
        Event.playStartWait(0x1F);
    } else {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
    }
    Sce()->exit();
}

/* a task when the gate opens, called when it closes */
static void taskMoveGate(int isClose) {
    if (!isClose) {
        Room()->m_Gate.setReverse(false);
    } else {
        Room()->m_Gate.setReverse(true);
    }
    Snd.SeCall(SE_BLK_ROOM, SE_GATE, -1, -1, 0, 0);
    while (Room()->m_Gate.move() == 1) {
        Sce()->sleep(1);
    }
    if (isClose == 1) {
        Snd.SeCall(SE_BLK_ROOM, SE_GATE_END, -1, -1, 0, 0);
        return;
    }
    Sce()->exit();
}

static void initGate() {
    cOmBase *pGate = objbaseArray.SearchOM("om021");
    if (pGate) {
        Room()->m_Gate.initMove1_pos(pGate, -1, 60, cVec(0.0f, 6.0f, 0.0f), 0.2f, 0.2f);
        Room()->m_Gate.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
        Room()->m_Gate.setReverse(true);
        bitOn(pGate->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
        g_CollScr.SetCollEnable("aaa178", false);
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_EXIT), -1, (void *)taskLeave, 0, AREA_TRG_NONE);
        g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    }
}

/* the player goes up with the gate; the first time a scene of the next room follows */
static void taskLeave() {
    Room()->m_Gate.setReverse(false);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A01");
    pl00 *player = (pl00 *)Getplayer();
    Getplayer()->setSuspend(false);
    if (player->m_pWeapon || player->m_pThrowObj) {
        player->DiscardWeapon();
        player->DiscardThrowObj();
        Sce()->sleep(20);
    }
    ((pl00 *)Getplayer())->setEventWait();
    Room()->m_Gate.addChild(Getplayer());
    Sce()->taskExec((void *)taskMoveGate, 0, -1);
    Sce()->sleep(30);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
    Sce()->sleep(35);
    Sce()->endSoftEvent();
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LEAVE)) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LEAVE;
        Event.setReserveEvent(0x04, 0x102, cVec(16.08f, 0.13f, 24.2f), -3.14f);
        Event.setReserveEventSaveEnable2();
        Event.beginReserveEventJump(2, 0);
    } else {
        g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_EXIT));
        g_SceAt.AtExecute(g_SceAt.getJumpPointAt(JUMP_EXIT));
        Snd.SeCall(SE_BLK_ROOM, SE_GATE_END, -1, -1, 0, 0);
    }
    Sce()->exit();
}

/* when one of the first two is dead, two others come in through the gate */
static void taskGate() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE)) {
        Sce()->sleep(1);
        cEmWrap em0(3);
        cEmWrap em1(5);
        while (1) {
            u32 num = 0;
            if (!em0.isDead()) {
                num++;
            }
            if (!em1.isDead()) {
                num++;
            }
            if (num < 2 && !g_SceAt.isHit(AT_GATE, SCE_HIT_IN) && Sce()->isEventStartOk() == 1) {
                break;
            }
            Sce()->sleep(1);
        }
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE;
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Sce()->setCam("A00");
        cEmWrap em2(7);
        cEmWrap em3(8);
        g_EmSet.setEm(em2.m_No);
        g_EmSet.setEm(em3.m_No);
        em2.setSuspend(false);
        em3.setSuspend(false);
        em2.setAlphaMode(false);
        em3.setAlphaMode(false);
        Room()->m_Gate.setReverse(false);
        Room()->m_Gate.addChild(g_EmManage.GetEm(em2.m_No));
        Room()->m_Gate.addChild(g_EmManage.GetEm(em3.m_No));
        cOmBase *pGate = objbaseArray.SearchOM("om021");
        if (pGate) {
            bitOff(pGate->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
        }
        taskMoveGate(1);
        Room()->m_Gate.removeChild(g_EmManage.GetEm(em2.m_No));
        Room()->m_Gate.removeChild(g_EmManage.GetEm(em3.m_No));
        Sce()->sleep(15);
        Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
        cVec pos;
        g_SceAt.getCenterPos(AT_EM_KEEP, pos);
        em2.StartAction();
        em2.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        em2.SetKeepPos(pos);
        em3.StartAction();
        em3.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        em3.SetKeepPos(pos);
        Sce()->waitCam();
        Sce()->endSoftEvent();
    } else {
        Room()->m_Gate.setReverse(false);
        cOmBase *pGate = objbaseArray.SearchOM("om021");
        if (pGate) {
            bitOff(pGate->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
        }
    }
    g_CollScr.SetCollEnable("aaa178", true);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    Sce()->exit();
}

/* the first two run to the player when he comes in */
static void taskStart() {
    Sce()->sleep(1);
    while (g_SceAt.isHit(AT_START, SCE_HIT_IN) != 1) {
        Sce()->sleep(1);
    }
    cEmWrap em0(3);
    cEmWrap em1(5);
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

namespace {
static const char *FlagName[] = {"om030", "om031", "om032", "om033", "om034", "om035"};
const int FLAG_NUM = sizeof(FlagName) / sizeof(FlagName[0]);

inline f32 getWind(f32 time, f32 width) {
    f32 wind;
    if (time < width) {
        wind = time;
    } else {
        wind = width * 2.0f - time;
    }
    return wind;
}

inline void addWind(cOl1c *pFlag, const cVec &pos, f32 range, const cVec &dir, f32 power) {
    pFlag->m_Cloth.AddWind(pos, range, dir, power);
}

inline bool ckRnd(int num) { return Rnd() < num; }
inline bool isGust() { return ckRnd(8); }

void MoveFlag() {
    const int &num = FLAG_NUM; /* FAKE: the reference; the game reads this constant from memory, used by its name it becomes a part of the instructions */
    for (int i = 0; i < FLAG_NUM; i++) {
        cOl1c *pFlag = (cOl1c *)objbaseArray.SearchOM(FlagName[i]);
        if (pFlag) {
            cVec move;
            cVec dir;
            VecRotVec(move, cVec(frand(-0.5f, 0.5f), frand(0.0f, 1.0f), 0.2f) * 1.0f, pFlag->m_Rot, 0);
            dir = cVec(0.0f, 0.0f, -1.0f);
            if (isGust()) {
                cVec pos = *pFlag->m_pPos + move;
                f32 power = frand(0.05f, 0.15f);
                addWind(pFlag, pos, 0.7f, dir, power);
            }
            f32 time = Room()->m_WindTime - i * 0.5f;
            f32 wind = getWind(time, Room()->m_WindWidth);
            if (wind < 0.0f) {
                wind = 0.0f;
            }
            f32 power = wind < Room()->m_WindWidth ? wind : Room()->m_WindWidth;
            addWind(pFlag, *pFlag->m_pPos, 3.0f, dir, power);
            f32 delay = num * 0.5f;
            Room()->m_WindTime += Room()->m_WindSpeed;
            if (Room()->m_WindWidth * 2.0f + delay < Room()->m_WindTime) {
                Room()->m_WindTime = 0.0f;
                Room()->m_WindWidth = frand(0.2f, 0.5f);
                Room()->m_WindSpeed = frand(0.0001f, 0.05f);
            }
        }
    }
}
}
