#include <new>
#include <stl_algobase.h>

#include "cCollisionScroll.h"
#include "cEm00.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOm4f.h"
#include "cOmBase.h"
#include "cOmDoor2.h"
#include "cOmSub.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "objId.h"
#include "rnd.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the layers of a gondola */
enum {
    LAYER_GONDOLA_DOWN = 1,
    LAYER_GONDOLA_UP = 2
};

/* the areas of the room */
enum {
    AT_EXIT = 0
};

/* the ways out of the room */
enum {
    JUMP_EXIT = 1
};

/* two gondolas with enemies, each let down by a lever; after eight dead enemies five more come through a gate */
class cR405 {
public:
    static void startEvent4c();
    static void checkGateOpen();
    void initGate();
    static void checkGondola0Exec();
    static void checkGondola1Exec();
    void initGondola();
    void moveGondola(u32 no, u32 *ems, u32 num, bool atOnce); /* ems: numbers of the enemies who stand on it */
    int chekcEmNum(); /* the enemies that live */
    static void ctrlEmSet();

    int m_EmNum;          /* 0x000 how many there were at the beginning */
    cOmBase *m_pGondola0; /* 0x004 */
    cOmBase *m_pGondola1; /* 0x008 */
    cOm4f *m_pLever0;     /* 0x00C */
    cOm4f *m_pLever1;     /* 0x010 */
    bool m_IsGondola;     /* 0x014 all four are there */
    cOmSub m_Sub;         /* 0x020 the movement of a gondola */
    cOmDoor2 *m_pGate;    /* 0x180 */
};

enum {
    ROOM_FLAG_GONDOLA0 = 0x80000000, /* it is down */
    ROOM_FLAG_GONDOLA1 = 0x40000000,
    ROOM_FLAG_GATE = 0x20000000,     /* the gate is open */
    ROOM_FLAG_EVENT = 0x10000000     /* the scene 0x4C was shown */
};

/* number of a word at the beginning of the room's data. GUESS: the name */
enum {
    ROOM_HEAD_EM_SET = 8 /* where the enemies stand, from the start of the data */
};

/* numbers for g_RoomSave.getFree */
enum {
    FREE_DEAD_NUM = 0
};

static cR405 *pRoom;
inline cR405 *&Room() { return pRoom; }

void R405PreInit() {
}

void R405Init() {
    Room() = new cR405;
    Room()->initGondola();
    Room()->initGate();
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT)) {
        g_SceAt.AtDataSet_exec(AT_EXIT, -1, (void *)cR405::startEvent4c, 0, AREA_TRG_NONE);
    }
    Sce()->taskExec(cR405::ctrlEmSet, -1);
}

void R405Move() {
}

void cR405::startEvent4c() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EVENT;
    g_EmSet.rewriteDataSet((void *)(Sys.m_pRoomHead[ROOM_HEAD_EM_SET] + (u32)Sys.m_pRoomHead));
    Event.playStartWait(0x4C);
    g_SceAt.AtDataReset(AT_EXIT);
    Sce()->beginRoomJump(JUMP_EXIT, 0, 0, 0);
    Sce()->exit();
}

void cR405::checkGateOpen() {
    Sce()->sleep(1);
    while (g_RoomSave.getFree(FREE_DEAD_NUM) < 8 || Sce()->isEventStartOk() != 1) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE;
    u32 ems[] = {8, 9, 10, 11, 13};
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    Snd.SeCall(SE_BLK_ROOM, 51, -1, -1, 0, 0);
    for (u32 i = 0; i < sizeof(ems) / sizeof(ems[0]); i++) {
        cEmWrap em(ems[i]);
        g_EmSet.setEm(em.m_No);
        Room()->m_EmNum++;
    }
    Sce()->sleep(5);
    Room()->m_pGate->setOpen();
    Sce()->sleep(20);
    for (u32 i = 0; i < sizeof(ems) / sizeof(ems[0]); i++) {
        cEmWrap em(ems[i]);
        em.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        Sce()->sleep((irand() & 7) + 2);
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Room()->m_pGate->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    Sce()->exit();
}

void cR405::initGate() {
    m_pGate = (cOmDoor2 *)objbaseArray.SearchOM("shut1");
    if (m_pGate) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE)) {
            Sce()->taskExec(checkGateOpen, -1);
        } else {
            m_pGate->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    }
}

void cR405::checkGondola0Exec() {
    while (!Room()->m_pLever0->isOpen()) {
        Sce()->sleep(1);
    }
    Room()->m_pLever0->setLock(true);
    u32 ems[] = {0, 1, 2};
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GONDOLA0;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    for (u32 i = 0; i < sizeof(ems) / sizeof(ems[0]); i++) {
        cEmWrap em(ems[i]);
        em.setSuspend(false);
    }
    Room()->moveGondola(0, ems, sizeof(ems) / sizeof(ems[0]), false);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->sleep(60);
    for (u32 i = 0; i < sizeof(ems) / sizeof(ems[0]); i++) {
        cEmWrap em(ems[i]);
        em.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        Sce()->sleep((irand() & 7) + 2);
    }
    Sce()->exit();
}

void cR405::checkGondola1Exec() {
    while (!Room()->m_pLever1->isOpen()) {
        Sce()->sleep(1);
    }
    Room()->m_pLever1->setLock(true);
    u32 ems[] = {3, 4, 5, 6, 7};
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GONDOLA1;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A01");
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    for (u32 i = 0; i < sizeof(ems) / sizeof(ems[0]); i++) {
        cEmWrap em(ems[i]);
        em.setSuspend(false);
    }
    Room()->moveGondola(1, ems, sizeof(ems) / sizeof(ems[0]), false);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->sleep(60);
    for (u32 i = 0; i < sizeof(ems) / sizeof(ems[0]); i++) {
        cEmWrap em(ems[i]);
        em.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        Sce()->sleep((irand() & 3) + 1);
    }
    Sce()->exit();
}

void cR405::initGondola() {
    m_IsGondola = false;
    m_pGondola0 = objbaseArray.SearchOM("crn2");
    m_pGondola1 = objbaseArray.SearchOM("crn3");
    m_pLever0 = (cOm4f *)objbaseArray.SearchOM("swch2");
    m_pLever1 = (cOm4f *)objbaseArray.SearchOM("swch3");
    if (m_pGondola0 && m_pGondola1 && m_pLever0 && m_pLever1) {
        m_IsGondola = true;
        m_pLever0->setOpenCloseRot(RAD(10.0f), -PI / 2.0f);
        m_pLever1->setOpenCloseRot(RAD(10.0f), -PI / 2.0f);
        m_pGondola0->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        m_pGondola1->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        m_pGondola0->setMeshDispFromLayer(LAYER_GONDOLA_DOWN, false);
        m_pGondola0->setMeshDispFromLayer(LAYER_GONDOLA_UP, true);
        m_pGondola1->setMeshDispFromLayer(LAYER_GONDOLA_DOWN, false);
        m_pGondola1->setMeshDispFromLayer(LAYER_GONDOLA_UP, true);
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GONDOLA0)) {
            Sce()->taskExec(checkGondola0Exec, -1);
            g_CollScr.SetCollEnable("brgha0", false);
        } else {
            m_pLever0->setOpenFix();
            m_pLever0->setLock(true);
            moveGondola(0, 0, 0, true);
        }
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GONDOLA1)) {
            Sce()->taskExec(checkGondola1Exec, -1);
            g_CollScr.SetCollEnable("brgha1", false);
        } else {
            m_pLever1->setOpenFix();
            m_pLever1->setLock(true);
            moveGondola(1, 0, 0, true);
        }
    }
}

void cR405::moveGondola(u32 no, u32 *ems, u32 num, bool atOnce) {
    cOmBase *pGondola;
    if (no == 0) {
        pGondola = Room()->m_pGondola0;
        g_CollScr.SetCollEnable("Brgw0", false);
        g_CollScr.SetCollEnable("brgha2", false);
        g_CollScr.SetCollEnable("brgwa0", false);
        g_CollScr.SetCollEnable("brgha0", true);
    } else {
        pGondola = Room()->m_pGondola1;
        g_CollScr.SetCollEnable("Brgw1", false);
        g_CollScr.SetCollEnable("brgha3", false);
        g_CollScr.SetCollEnable("brgwa1", false);
        g_CollScr.SetCollEnable("brgha1", true);
    }
    pGondola->setMeshDispFromLayer(LAYER_GONDOLA_DOWN, true);
    pGondola->setMeshDispFromLayer(LAYER_GONDOLA_UP, false);
    cVec move(0.0f, -26.0f - pGondola->getPos()->y, 0.0f);
    m_Sub.initMove1_pos(pGondola, -1, 90, move, 0.2f, 0.2f);
    m_Sub.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
    if (ems) {
        for (u32 i = 0; i < num; i++) {
            cEmWrap em(ems[i]);
            if (g_EmManage.GetEm(em.m_No)) {
                m_Sub.addChild(g_EmManage.GetEm(em.m_No));
            }
        }
    }
    if (atOnce == true) {
        m_Sub.setEndPos();
        return;
    }
    while (m_Sub.move() == 1) {
        Sce()->sleep(1);
    }
    if (ems) {
        for (u32 i = 0; i < num; i++) {
            cEmWrap em(ems[i]);
            if (g_EmManage.GetEm(em.m_No)) {
                m_Sub.removeChild(g_EmManage.GetEm(em.m_No));
            }
        }
    }
}

int cR405::chekcEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

void cR405::ctrlEmSet() {
    Sce()->sleep(1);
    Room()->m_EmNum = Room()->chekcEmNum() + g_RoomSave.getFree(FREE_DEAD_NUM);
    while (1) {
        int num = Room()->chekcEmNum();
        g_RoomSave.getFree(FREE_DEAD_NUM) = Room()->m_EmNum - num;
        Sce()->sleep(1);
    }
}
