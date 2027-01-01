#include <new>
#include <stl_algobase.h>

#include "cCollisionScroll.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cOmSub.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "rnd.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery that the player runs into */
enum {
    COLL_LAYER_DOOR_1ST = 1,
    COLL_LAYER_DOOR_2ND = 2
};

/* two battles, one in each part of the room; behind each of them a door with two wings opens */
class cR802 {
public:
    int getEmNum();
    static void checkBattle1stArea();
    static void startBattle2ndArea();
    static void checkBattle2ndArea();
    void initAfter2ndArea();
};

enum {
    ROOM_FLAG_CLEAR_1ST = 0x80000000,
    ROOM_FLAG_CLEAR_2ND = 0x40000000,
    ROOM_FLAG_BEGIN_2ND = 0x20000000
};

enum {
    AT_2ND_AREA = 2
};

static cR802 *pRoom;
inline cR802 *&Room() { return pRoom; }

void R802Init() {
    Room() = new cR802;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR_1ST)) {
        Sce()->taskExec(cR802::checkBattle1stArea, -1);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BEGIN_2ND)) {
        g_SceAt.AtDataSet_exec(AT_2ND_AREA, -1, (void *)cR802::startBattle2ndArea, 0, AREA_TRG_NONE);
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR_2ND)) {
        Sce()->taskExec(cR802::checkBattle2ndArea, -1);
    } else {
        Room()->initAfter2ndArea();
    }
}

void R802Move() {
}

int cR802::getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

void cR802::checkBattle1stArea() {
    {
        cEmWrap em0(3);
        cEmWrap em1(4);
        while (em0.isDead() != 1 && em1.isDead() != 1) {
            Sce()->sleep(1);
        }
        em0.m_No = 5;
        cEmWrap em2(6);
        cEmWrap em3(7);
        if (!em0.CkActive() && !em0.isDead() && !em2.CkActive() && !em2.isDead() && !em3.CkActive() && !em3.isDead()) {
            Sce()->startSoftEvent(SOFT_EVENT_0);
            Sce()->setCam("A00");
            Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
            em0.setSuspend(false);
            em2.setSuspend(false);
            em3.setSuspend(false);
            em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            em2.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            em3.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            Sce()->waitCam();
            Sce()->endSoftEvent();
        }
    }
    while (Room()->getEmNum() || Sce()->isEventStartOk() != 1) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR_1ST;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A05");
    Snd.SeCall(SE_BLK_ROOM, 54, -1, -1, 0, 0);
    cObj *pDoorR = scrArray.SearchScroll("_23r");
    cObj *pDoorR1 = scrArray.SearchScroll("_23r1");
    cObj *pDoorL = scrArray.SearchScroll("_23l");
    cObj *pDoorL1 = scrArray.SearchScroll("_23l1");
    if (pDoorR && pDoorL && pDoorR1 && pDoorL1) {
        cVec angR(0.0f, -PI / 2.0f, 0.0f);
        cVec angL(0.0f, PI / 2.0f, 0.0f);
        cOmSub subR;
        cOmSub subL;
        cOmSub subR1;
        cOmSub subL1;
        subR.initMove1_ang(pDoorR, -1, 45, angR, 0.2f, 0.0f, 0);
        subL.initMove1_ang(pDoorL, -1, 45, angL, 0.2f, 0.0f, 0);
        subR1.initMove1_ang(pDoorR1, -1, 45, angR, 0.2f, 0.0f, 0);
        subL1.initMove1_ang(pDoorL1, -1, 45, angL, 0.2f, 0.0f, 0);
        subR.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        subL.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        subR1.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        subL1.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        while (1) {
            int moveR = subR.move();
            int moveL = subL.move();
            int moveR1 = subR1.move();
            int moveL1 = subL1.move();
            if (!moveR && !moveL && !moveR1 && !moveL1) {
                break;
            }
            Sce()->sleep(1);
        }
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_CollScr.SetLayerCollEnable(COLL_LAYER_DOOR_1ST, false);
    Sce()->exit();
}

void cR802::startBattle2ndArea() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BEGIN_2ND;
    g_SceAt.SetDisable(AT_2ND_AREA);
    int emNo[] = {8, 9, 10, 11, 12, 13, 14, 15};
    for (u32 i = 0; i < sizeof(emNo) / sizeof(emNo[0]); i++) {
        cEmWrap em(emNo[i]);
        g_EmSet.setEm(em.m_No);
    }
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(checkBattle2ndArea, -1);
    Sce()->exit();
}

void cR802::checkBattle2ndArea() {
    g_CollScr.SetLayerCollEnable(COLL_LAYER_DOOR_1ST, true);
    Sce()->sleep(30);
    int emNo[] = {8, 9, 10, 13, 11, 14, 12, 15};
    u32 i;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    for (i = 0; i < sizeof(emNo) / sizeof(emNo[0]); i++) {
        cEmWrap em(emNo[i]);
        em.setSuspend(false);
    }
    Snd.SeCall(SE_BLK_ROOM, 52, -1, -1, 0, 0);
    Sce()->setCam("A01");
    Sce()->waitCam();
    Sce()->setCam("A02");
    Sce()->waitCam();
    Sce()->setCam("A03");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    for (i = 0; i < sizeof(emNo) / sizeof(emNo[0]); i++) {
        Sce()->sleep(irand() % 8 + 1);
        cEmWrap em(emNo[i]);
        em.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    }
    while (Room()->getEmNum() || Sce()->isEventStartOk() != 1) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR_2ND;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A04");
    Snd.SeCall(SE_BLK_ROOM, 54, -1, -1, 0, 0);
    cObj *pDoorR = scrArray.SearchScroll("_24r");
    cObj *pDoorR1 = scrArray.SearchScroll("_24r1");
    cObj *pDoorL = scrArray.SearchScroll("_24l");
    cObj *pDoorL1 = scrArray.SearchScroll("_24l1");
    if (pDoorR && pDoorL && pDoorR1 && pDoorL1) {
        cVec angR(0.0f, -PI / 2.0f, 0.0f);
        cVec angL(0.0f, PI / 2.0f, 0.0f);
        cOmSub subR;
        cOmSub subL;
        cOmSub subR1;
        cOmSub subL1;
        subR.initMove1_ang(pDoorR, -1, 45, angR, 0.2f, 0.0f, 0);
        subL.initMove1_ang(pDoorL, -1, 45, angL, 0.2f, 0.0f, 0);
        subR1.initMove1_ang(pDoorR1, -1, 45, angR, 0.2f, 0.0f, 0);
        subL1.initMove1_ang(pDoorL1, -1, 45, angL, 0.2f, 0.0f, 0);
        subR.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        subL.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        subR1.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        subL1.setVibration(6, 6, 1.0f, 0.5f, 1.0f);
        while (1) {
            int moveR = subR.move();
            int moveL = subL.move();
            int moveR1 = subR1.move();
            int moveL1 = subL1.move();
            if (!moveR && !moveL && !moveR1 && !moveL1) {
                break;
            }
            Sce()->sleep(1);
        }
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_CollScr.SetLayerCollEnable(COLL_LAYER_DOOR_2ND, false);
    Event.playStartWait(0x31);
    Sce()->exit();
}

/* both battles are won: the second door stands open */
void cR802::initAfter2ndArea() {
    cObj *pDoorR = scrArray.SearchScroll("_24r");
    cObj *pDoorL = scrArray.SearchScroll("_24l");
    cObj *pDoorR1 = scrArray.SearchScroll("_24r1");
    cObj *pDoorL1 = scrArray.SearchScroll("_24l1");
    if (pDoorR && pDoorL) {
        cVec angR(0.0f, -PI / 2.0f, 0.0f);
        cVec angL(0.0f, PI / 2.0f, 0.0f);
        cOmSub subR;
        cOmSub subL;
        cOmSub subR1;
        cOmSub subL1;
        subR.initMove1_ang(pDoorR, -1, 45, angR, 0.2f, 0.0f, 0);
        subL.initMove1_ang(pDoorL, -1, 45, angL, 0.2f, 0.0f, 0);
        subR1.initMove1_ang(pDoorR1, -1, 45, angR, 0.2f, 0.0f, 0);
        subL1.initMove1_ang(pDoorL1, -1, 45, angL, 0.2f, 0.0f, 0);
        subR.setReverse(true);
        subL.setReverse(true);
        subR1.setReverse(true);
        subL1.setReverse(true);
    }
    g_CollScr.SetLayerCollEnable(COLL_LAYER_DOOR_2ND, false);
}
