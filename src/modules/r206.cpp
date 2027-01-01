#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCollisionScroll.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOm4f.h"
#include "cOm5e.h"
#include "cOm5f.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "fpu.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery that the player runs into */
enum {
    COLL_LAYER_GATE = 1
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_LEVER = 186
};

/* Two statues must stand on two switches to open the gate. New enemies come from time to time until the player reaches
   the end of the room; a lever opens a door there. */
class cR206 {
public:
    cOmBase *m_pSwitch[2]; /* 0x0 */
    cOm5e *m_pStatue[2];   /* 0x8 */
};

/* the numbers of the bits in the flags of the room */
enum {
    ROOM_BIT_EM_END = 31, /* no more enemies come */
    ROOM_BIT_GATE = 30    /* the gate is open */
};
enum {
    ROOM_FLAG_EM_END = 1 << ROOM_BIT_EM_END,
    ROOM_FLAG_GATE = 1 << ROOM_BIT_GATE
};

/* the bits of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_EM_COME = 31 /* the player is where new enemies come */
};

/* the free words of the room */
enum {
    FREE_EM_NUM = 0,  /* how many enemies came */
    FREE_GOTO_NUM = 1 /* how many of the two at the end run to the player */
};

enum {
    EM_ADD_NUM = 4,
    EM_ADD_TOP = 7,
    EM_MAX = 8,
    GOTO_NUM = 2,
    STATUE_NUM = 2
};

enum {
    AT_EM_ON = 3,
    AT_EM_OFF = 4,
    AT_EM_END = 5
};

static cVec SwitchPos1(-28.3f, 0.1f, 34.8f);
static cVec SwitchPos0(-9.2f, 0.1f, 27.96f);

static cR206 *pRoom;
inline cR206 *&Room() { return pRoom; }

static void taskAddEm();
static void taskGoto();
static void taskGate();
static void taskLever();
static void taskSetEm();
static void taskOpenGate();
static void setEmEnd();
static int getEmNum();
static int isStatueAt(u32 no, cVec pos, f32 radius);
static void taskEmOn();
static void taskEmOff();
static void taskEmEnd();
static void setCheckPointAt(cVec pos, cVec ang);

void R206Init() {
    cOmBase *pGate;

    Room() = new cR206;
    g_SceAt.AtDataSet_exec(AT_EM_ON, -1, (void *)taskEmOn, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_EM_OFF, -1, (void *)taskEmOff, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_EM_END, -1, (void *)taskEmEnd, 0, AREA_TRG_NONE);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EM_END)) {
        Sce()->taskExec(taskAddEm, -1);
        g_SceAt.SetEnable(AT_EM_ON);
        g_SceAt.SetEnable(AT_EM_OFF);
        g_SceAt.SetEnable(AT_EM_END);
    } else {
        g_SceAt.SetDisable(AT_EM_ON);
        g_SceAt.SetDisable(AT_EM_OFF);
        g_SceAt.SetDisable(AT_EM_END);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE)) {
        pGate = objbaseArray.SearchOM("gate_01");
        if (pGate) {
            bitOn(pGate->m_OmFlag, cOmBase::OM_FLAG_CALC_ALWAYS);
        }
        Sce()->taskExec(taskGate, -1);
    } else {
        pGate = objbaseArray.SearchOM("gate_01");
        if (pGate) {
            pGate->setScrSollEnable(false);
            bitOn(pGate->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
            ReleaseObj(pGate);
        }
    }
    cOm5f *pDoor = (cOm5f *)objbaseArray.SearchOM("door_1");
    cOm4f *pLever = (cOm4f *)objbaseArray.SearchOM("lever_1");
    if (pLever && pDoor) {
        pLever->setCloseFix();
        pLever->connectDoor(pDoor);
    }
    cOmBase *pSwitch0 = objbaseArray.SearchOM("sw_1");
    Room()->m_pSwitch[0] = pSwitch0;
    cOmBase *pSwitch1 = objbaseArray.SearchOM("sw_2");
    Room()->m_pSwitch[1] = pSwitch1;
    cOm5e *pStatue0 = (cOm5e *)objbaseArray.SearchOM("st_1");
    Room()->m_pStatue[0] = pStatue0;
    cOm5e *pStatue1 = (cOm5e *)objbaseArray.SearchOM("st_2");
    Room()->m_pStatue[1] = pStatue1;
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE) {
        if (Room()->m_pSwitch[0]) {
            Room()->m_pSwitch[0]->m_pPos->y = -0.2f;
        }
        if (Room()->m_pSwitch[1]) {
            Room()->m_pSwitch[1]->m_pPos->y = -0.2f;
        }
        if (Room()->m_pStatue[0]) {
            Room()->m_pStatue[0]->setPos(SwitchPos1);
            Room()->m_pStatue[0]->setStop();
        }
        if (Room()->m_pStatue[1]) {
            Room()->m_pStatue[1]->setPos(SwitchPos0);
            Room()->m_pStatue[1]->setStop();
        }
        g_CollScr.SetLayerCollEnable(COLL_LAYER_GATE, false);
    }
    Sce()->taskExec(taskLever, -1);
}

void R206Move() {
}

/* lets a new enemy come when there are few */
static void taskAddEm() {
    int timer = 1;
    while ((u32)g_RoomSave.getFree(FREE_EM_NUM) < EM_ADD_NUM) {
        if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_EM_END)) {
            break;
        }
        if (bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_EM_COME) && getEmNum() < EM_MAX) {
            if (timer-- < 0) {
                timer = 360;
                Sce()->taskExec(taskSetEm, -1);
            }
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* two enemies run to the player, one after the other */
static void taskGoto() {
    cEmWrap em0(6);
    cEmWrap em1(23);
    cEmWrap *pEms[] = {&em0, &em1};
    int timer = 0;
    while ((u32)g_RoomSave.getFree(FREE_GOTO_NUM) < GOTO_NUM) {
        if (timer-- < 0) {
            if (!pEms[g_RoomSave.getFree(FREE_GOTO_NUM)]->CkActive()) {
                pEms[g_RoomSave.getFree(FREE_GOTO_NUM)]->setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            }
            g_RoomSave.getFree(FREE_GOTO_NUM)++;
            timer = 900;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* waits until a statue stands on each switch */
static void taskGate() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap *pEms[] = {&em0, &em1, &em2};
    cVec pos1 = SwitchPos1;
    cVec pos0 = SwitchPos0;
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE) {
        Sce()->exit();
        return;
    }
    g_CollScr.SetLayerCollEnable(COLL_LAYER_GATE, true);
    while (1) {
        bool isOn[2];
        isOn[0] = false;
        isOn[1] = false;
        if (isStatueAt(0, pos1, 2.0f) || isStatueAt(1, pos1, 2.0f)) {
            isOn[0] = true;
            if (Room()->m_pSwitch[1]) {
                Room()->m_pSwitch[1]->m_pPos->y = -0.2f;
            }
        } else {
            if (Room()->m_pSwitch[1]) {
                Room()->m_pSwitch[1]->m_pPos->y = 0.0f;
            }
        }
        if (isStatueAt(0, pos0, 2.0f) || isStatueAt(1, pos0, 2.0f)) {
            isOn[1] = true;
            if (Room()->m_pSwitch[0]) {
                Room()->m_pSwitch[0]->m_pPos->y = -0.2f;
            }
        } else {
            if (Room()->m_pSwitch[0]) {
                Room()->m_pSwitch[0]->m_pPos->y = 0.0f;
            }
        }
        if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_GATE)) {
            break;
        }
        if (isOn[0] && isOn[1]) {
            break;
        }
        Sce()->sleep(1);
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A01");
    for (u32 i = 0; i < sizeof(pEms) / sizeof(pEms[0]); i++) {
        pEms[i]->setSuspend(false);
        pEms[i]->setAlphaMode(false);
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_SLIDE, -1, -1, 0, 0);
    Sce()->taskExec((void *)taskOpenGate, 0, -1);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_CollScr.SetLayerCollEnable(COLL_LAYER_GATE, false);
    if (Room()->m_pStatue[0]) {
        Room()->m_pStatue[0]->setStop();
    }
    if (Room()->m_pStatue[1]) {
        Room()->m_pStatue[1]->setStop();
    }
    setCheckPointAt(cVec(-18.1f, 0.31f, 73.2f), cVec(0.0f, RAD(178.0f), 0.0f));
    Sce()->exit();
}

/* the camera shows the door that the lever opened */
static void taskLever() {
    cOm5f *pDoor = (cOm5f *)objbaseArray.SearchOM("door_1");
    cOm4f *pLever = (cOm4f *)objbaseArray.SearchOM("lever_1");
    if (pLever && pDoor) {
        pLever->setCloseFix();
        pLever->connectDoor(pDoor);
    }
    if (!pLever || !pDoor) {
        Sce()->exit();
    }
    while (!pLever->isOpen()) {
        Sce()->sleep(1);
    }
    pLever->setLock(true);
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, SE_LEVER, -1, -1, 0, 0);
    Sce()->setCam("A02");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    pDoor->m_ModelFlag = cModel::MODEL_NO_CLIP_OUT;
    Sce()->exit();
}

/* the next enemy comes and runs to the player */
static void taskSetEm() {
    cEmWrap em(g_RoomSave.getFree(FREE_EM_NUM) + EM_ADD_TOP);
    if ((u32)g_RoomSave.getFree(FREE_EM_NUM) >= EM_ADD_NUM) {
        Sce()->exit();
        return;
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    em.setSuspend(false);
    g_EmSet.setEm(em.m_No);
    em.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    if ((u32)g_RoomSave.getFree(FREE_EM_NUM) % 2 == 0) {
        Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    } else {
        Snd.SeCall(SE_BLK_ROOM, 51, -1, -1, 0, 0);
    }
    g_RoomSave.getFree(FREE_EM_NUM)++;
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* the two halves of the gate go apart */
static void taskOpenGate() {
    cOmBase *pGate = objbaseArray.SearchOM("gate_01");
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_SLIDE, -1, -1, 0, 0);
    if (pGate) {
        pGate->setScrSollEnable(false);
        if (pGate->getParts(0) && pGate->getParts(1)) {
            bitOn(pGate->getParts(0)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
            bitOn(pGate->getParts(1)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
            bitOn(pGate->m_OmFlag, cOmBase::OM_FLAG_CALC_ALWAYS);
            f32 start = pGate->getParts(1)->m_pPos->x;
            f32 speed = 0.1f;
            f32 limit = 5.0f;
            while (1) {
                if (pGate->getParts(1)->m_pPos->x - start > limit) {
                    break;
                }
                pGate->getParts(0)->m_pPos->x -= speed;
                pGate->getParts(1)->m_pPos->x += speed;
                Sce()->sleep(1);
            }
        }
        bitOn(pGate->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
        ReleaseObj(pGate);
    }
    Sce()->exit();
}

/* the enemies at the end of the room */
static void setEmEnd() {
    cEmWrap em0(6);
    cEmWrap em1(23);
    cEmWrap em2(24);
    cEmWrap em3(25);
    cEmWrap *pEms[] = {&em0, &em1, &em2, &em3};
    for (u32 i = 0; i < sizeof(pEms) / sizeof(pEms[0]); i++) {
        g_EmSet.setEm(pEms[i]->m_No);
    }
}

static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

static int isStatueAt(u32 no, cVec pos, f32 radius) {
    if (no >= STATUE_NUM) {
        return 0;
    }
    cOm5e *pStatue = Room()->m_pStatue[no];
    if (pStatue->m_IsAir) {
        return 0;
    }
    cVec statuePos = pStatue->getWorldTranslation();
    f32 limit = radius + 1.0f;
    f32 dx = pos.x - statuePos.x;
    f32 dz = pos.z - statuePos.z;
    if (fpuSqrt(dx * dx + dz * dz) <= limit) {
        return 1;
    }
    return 0;
}

static void taskEmOn() {
    bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_EM_COME);
    Sce()->exit();
}

static void taskEmOff() {
    bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_EM_COME);
    Sce()->exit();
}

static void taskEmEnd() {
    bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_EM_COME);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EM_END;
    setEmEnd();
    g_SceAt.SetDisable(AT_EM_END);
    Sce()->taskExec(taskGoto, -1);
    Sce()->exit();
}

/* a check point where the player goes on at another place than he stands now */
static void setCheckPointAt(cVec pos, cVec ang) {
    cVec posOld = *Getplayer()->m_pPos;
    cVec angOld = Getplayer()->m_Rot;
    *Getplayer()->m_pPos = pos;
    Getplayer()->m_Rot = ang;
    SaveManager()->setCheckPoint(false, 0, 0);
    *Getplayer()->m_pPos = posOld;
    Getplayer()->m_Rot = angOld;
}
