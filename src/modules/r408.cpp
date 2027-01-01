#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEma2.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cHeatSys.h"
#include "cObjBaseArray.h"
#include "cOmDoor2.h"
#include "cOmSub.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_EVENT = 0,
    AT_BRIDGE = 2,
    AT_SWITCH = 3
};

/* a woman runs from four enemies who come one after the other; the bridge goes down behind her */
class cR408 {
public:
    static void roomExitFunc();
    static void checkEvent();
    static void checkEventEmSet();
};

enum {
    ROOM_FLAG_SAVED = 0x80000000, /* the woman has reached the bridge */
    ROOM_FLAG_BRIDGE = 0x40000000 /* the bridge goes down */
};

/* number of a bit of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_WOMAN_DEAD = 31 /* the enemies know that she is dead */
};

enum {
    EM_WOMAN = 0,
    EM_NUM = 4
};

static cR408 *pRoom;
inline cR408 *&Room() { return pRoom; }

static int EmNo[EM_NUM] = {1, 2, 3, 4};

void R408Init() {
    Room() = new cR408;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SAVED)) {
        Sce()->taskExec(cR408::checkEvent, -1);
    }
    Sce()->SetRoomExitFunc((void *)cR408::roomExitFunc, 0);
}

void R408Move() {
}

void cR408::roomExitFunc() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SAVED)) {
        cEmWrap woman(EM_WOMAN);
        if (!woman.isDead()) {
            CoreSave.addKillNpcNum();
        }
    }
}

void cR408::checkEvent() {
    g_CollScr.SetCollEnable("crenpas", false);
    g_CollScr.SetCollEnable("hg_la3", true);
    while (g_SceAt.isHit(AT_EVENT, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    cOmDoor2 *pDoor = (cOmDoor2 *)objbaseArray.SearchOM("dor1");
    pDoor->setOpenType(cOmDoor2::OPEN_DOWN);
    cEmWrap woman(EM_WOMAN);
    cVec pos;
    g_SceAt.getCenterPos(AT_SWITCH, pos);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    g_EmSet.setEm(woman.m_No);
    if (pDoor) {
        pDoor->setOpen();
    }
    Sce()->sleep(15);
    if (g_EmManage.GetEm(woman.m_No)) {
        ((cEma2 *)g_EmManage.GetEm(woman.m_No))->gotoSwitch(pos);
    }
    Sce()->sleep(40);
    {
        cEmWrap em(1);
        g_EmSet.setEm(em.m_No);
        em.setGoto(woman.getPos(), EM00_GOTO_15, 0, EM00_GOTO_NO_LIMIT);
    }
    Sce()->sleep(40);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->taskExec(cR408::checkEventEmSet, -1);
    cEm00 *pEnemy = 0;
    while (1) {
        if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_WOMAN_DEAD) && woman.isDead() == true) {
            bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_WOMAN_DEAD);
            for (u32 i = 0; i < EM_NUM; i++) {
                cEmWrap em(EmNo[i]);
                if (g_EmManage.GetEm(em.m_No) && !em.isDead() && em.GetVital() > 0) {
                    cVec center;
                    g_SceAt.getCenterPos(AT_SWITCH, center);
                    em.setGoto(center, EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
                }
            }
        }
        if (!woman.isDead()) {
            if (g_SceAt.AtHitCheckNo(woman.getPos(), AT_BRIDGE) == 1) {
                break;
            }
        } else {
            for (u32 i = 0; i < EM_NUM; i++) {
                cEmWrap em(EmNo[i]);
                if (g_EmManage.GetEm(em.m_No) && !em.isDead() && em.GetVital() > 0 && g_SceAt.AtHitCheckNo(em.getPos(), AT_BRIDGE) == 1) {
                    em.setMutekiTimer(5.0f);
                    pEnemy = g_EmManage.GetEm(em.m_No);
                    break;
                }
            }
            if (pEnemy) {
                break;
            }
        }
        Sce()->sleep(1);
    }
    if (!woman.isDead()) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_SAVED;
    }
    g_CollScr.SetCollEnable("crenpas", true);
    g_CollScr.SetCollEnable("hg_la3", false);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BRIDGE;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    if (!woman.isDead()) {
        woman.setSuspend(false);
        Sce()->setCam("A01");
        Sce()->sleep(75);
    }
    if (pEnemy) {
        pEnemy->setSuspend(false);
    }
    Sce()->setCam("A02");
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    cObj *pBridge = scrArray.SearchScroll("brdge");
    cOmSub sub;
    sub.initMove1_pos(pBridge, -1, 60, cVec(0.0f, -3.0f, 0.0f), 0.2f, 0.2f);
    sub.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
    while (sub.move() == 1) {
        Sce()->sleep(1);
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    if (pEnemy) {
        pEnemy->setGoto(*Getplayer()->getPos(), EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    }
    if (!woman.isDead()) {
        while (1) {
            if (g_EmManage.GetEm(woman.m_No) && ((cEma2 *)g_EmManage.GetEm(woman.m_No))->ckKiss() == 1) {
                break;
            }
            Sce()->sleep(1);
        }
        Sce()->sleep(30);
        if (g_HeatSys.m_HeatGage < g_HeatSys.m_HeatGageMax) {
            g_HeatSys.AddHeatGage(120.0f, 1);
            Sce()->sleep(60);
        } else {
            int gold = 1000;
            if (CoreSave.getClearNum()) {
                gold = 2000;
            }
            CoreSave.addGold(gold, false);
            getCockpit()->m_GetPoint.setData(*Getplayer()->m_pPos, gold, Getplayer()->m_OtNo);
        }
    }
    Sce()->exit();
}

void cR408::checkEventEmSet() {
    cEmWrap woman(EM_WOMAN);
    u32 i = 0;
    while (1) {
        cEmWrap em(EmNo[i]);
        if (em.isDead() == true || (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BRIDGE)) {
            if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BRIDGE)) {
                Sce()->sleep(80);
            } else {
                Sce()->sleep(10);
            }
            i++;
            if (i >= EM_NUM) {
                break;
            }
            cEmWrap next(EmNo[i]);
            g_EmSet.setEm(next.m_No);
            if (!woman.isDead()) {
                next.setGoto(woman.getPos(), EM00_GOTO_15, 0, EM00_GOTO_NO_LIMIT);
            } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BRIDGE)) {
                cVec center;
                g_SceAt.getCenterPos(AT_SWITCH, center);
                next.setGoto(center, EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
            } else {
                next.setGoto(*Getplayer()->getPos(), EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
            }
        }
        Sce()->sleep(1);
    }
    cOmDoor2 *pDoor = (cOmDoor2 *)objbaseArray.SearchOM("dor1");
    if (pDoor) {
        pDoor->setClose();
    }
    Sce()->exit();
}
