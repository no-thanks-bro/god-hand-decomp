#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cMessage.h"
#include "cObjBaseArray.h"
#include "cOm1f.h"
#include "cOmDoor.h"
#include "cOmDoor2.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "types.h"
#include "vec.h"

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_LAMP = 184,
    SE_DOOR = 185,
    SE_SWITCH = 187
};

/* A hall with presses that follow the player. Three switches with a lamp each open the gate; the first two that are
   pushed bring enemies. */
class cR404 {
public:
    u32 m_LampNum;    /* 0x0 how many switches the player pushed since he came in */
    cOm1f *m_pPress0; /* 0x4 the first two move */
    cOm1f *m_pPress1; /* 0x8 */
    cOm1f *m_pPress2; /* 0xC */
    cOm1f *m_pPress3; /* 0x10 */
    cOm1f *m_pPress4; /* 0x14 */
};

/* the numbers of the bits in the flags of the room */
enum {
    ROOM_BIT_DOOR = 31,       /* the player opened the double door */
    ROOM_BIT_LAMP_0 = 30,     /* the switches were pushed */
    ROOM_BIT_LAMP_1 = 29,
    ROOM_BIT_LAMP_2 = 28,
    ROOM_BIT_CHECK_POINT = 27 /* the check point was reached */
};
enum {
    ROOM_FLAG_DOOR = 1 << ROOM_BIT_DOOR,
    ROOM_FLAG_LAMP_0 = 1 << ROOM_BIT_LAMP_0,
    ROOM_FLAG_LAMP_1 = 1 << ROOM_BIT_LAMP_1,
    ROOM_FLAG_LAMP_2 = 1 << ROOM_BIT_LAMP_2,
    ROOM_FLAG_CHECK_POINT = 1 << ROOM_BIT_CHECK_POINT
};

enum {
    AT_DOOR = 3,
    AT_CHECK_POINT = 4,
    AT_LAMP_0 = 5,
    AT_LAMP_1 = 6,
    AT_LAMP_2 = 7
};

static cR404 *pRoom;
inline cR404 *&Room() { return pRoom; }

static void taskCheckPoint();
static void taskDoor();
static void setDoor(int isOpen, bool isFix);
static void setNextEm();
static void taskLamp0();
static void taskLamp1();
static void taskLamp2();
static void checkGate();
static void setGate(int isOpen, int isFix);

void R404Init() {
    Room() = new cR404;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR)) {
        g_SceAt.AtDataSet_exec(AT_DOOR, -1, (void *)taskDoor, 0, AREA_TRG_NONE);
        setDoor(0, true);
    } else {
        setDoor(1, true);
    }
    Room()->m_LampNum = 0;
    if (!bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_LAMP_0) || !bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_LAMP_1) ||
        !bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_LAMP_2)) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LAMP_0)) {
            g_SceAt.AtDataSet_exec(AT_LAMP_0, -1, (void *)taskLamp0, 0, AREA_TRG_NONE);
            cObj *pLamp = scrArray.SearchScroll("lamp0");
            if (pLamp) {
                pLamp->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            }
        } else {
            cObj *pLamp = scrArray.SearchScroll("lamp0");
            if (pLamp) {
                pLamp->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            }
        }
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LAMP_1)) {
            g_SceAt.AtDataSet_exec(AT_LAMP_1, -1, (void *)taskLamp1, 0, AREA_TRG_NONE);
            cObj *pLamp = scrArray.SearchScroll("lamp1");
            if (pLamp) {
                pLamp->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            }
        } else {
            cObj *pLamp = scrArray.SearchScroll("lamp1");
            if (pLamp) {
                pLamp->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            }
        }
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LAMP_2)) {
            g_SceAt.AtDataSet_exec(AT_LAMP_2, -1, (void *)taskLamp2, 0, AREA_TRG_NONE);
            cObj *pLamp = scrArray.SearchScroll("lamp2");
            if (pLamp) {
                pLamp->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            }
        } else {
            cObj *pLamp = scrArray.SearchScroll("lamp2");
            if (pLamp) {
                pLamp->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            }
        }
        setGate(0, 1);
    } else {
        setGate(1, 1);
        cOmBase *pGate = objbaseArray.SearchOM("evdor0");
        if (pGate) {
            pGate->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CHECK_POINT)) {
        g_SceAt.AtDataSet_exec(AT_CHECK_POINT, -1, (void *)taskCheckPoint, 0, AREA_TRG_NONE);
    }
    cOm1f *pPress = (cOm1f *)objbaseArray.SearchOM("presm0");
    Room()->m_pPress0 = pPress;
    pPress = (cOm1f *)objbaseArray.SearchOM("presm1");
    Room()->m_pPress1 = pPress;
    pPress = (cOm1f *)objbaseArray.SearchOM("presm2");
    Room()->m_pPress2 = pPress;
    pPress = (cOm1f *)objbaseArray.SearchOM("presm3");
    Room()->m_pPress3 = pPress;
    pPress = (cOm1f *)objbaseArray.SearchOM("presm4");
    Room()->m_pPress4 = pPress;
    if (Room()->m_pPress0) {
        cVec pos(*Room()->m_pPress0->getPos());
        pos.z = -0.3f;
        Room()->m_pPress0->setPos(pos);
        Room()->m_pPress0->setHomePos(pos);
        Room()->m_pPress0->changeSetType(cOm1f::SET_TYPE_MOVE);
        Room()->m_pPress0->setMoveRange(11.3f, 35.65f, -4.8f, -0.3f);
    }
    if (Room()->m_pPress1) {
        cVec pos(*Room()->m_pPress1->getPos());
        pos.z = -11.7f;
        Room()->m_pPress1->setPos(pos);
        Room()->m_pPress1->setHomePos(pos);
        Room()->m_pPress1->changeSetType(cOm1f::SET_TYPE_MOVE);
        Room()->m_pPress1->setMoveRange(11.3f, 35.65f, -11.7f, -7.2f);
    }
    if (Room()->m_pPress2) {
        Room()->m_pPress2->changeSetType(cOm1f::SET_TYPE_STAY);
    }
    if (Room()->m_pPress3) {
        Room()->m_pPress3->changeSetType(cOm1f::SET_TYPE_STAY);
    }
    if (Room()->m_pPress4) {
        Room()->m_pPress4->changeSetType(cOm1f::SET_TYPE_STAY);
    }
    if (Room()->m_pPress0) {
        Room()->m_pPress0->setStart();
    }
    if (Room()->m_pPress1) {
        Room()->m_pPress1->setStart();
    }
    if (Room()->m_pPress2) {
        Room()->m_pPress2->setStart();
    }
    if (Room()->m_pPress3) {
        Room()->m_pPress3->setStart();
    }
    if (Room()->m_pPress4) {
        Room()->m_pPress4->setStart();
    }
}

void R404Move() {
}

/* the player will begin at a fixed place, not where he stands now */
static void taskCheckPoint() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CHECK_POINT;
    cVec posOld(*Getplayer()->getPos());
    cVec angOld(*Getplayer()->getRot());
    cVec pos(11.43f, 12.0f, -13.92f);
    cVec ang(0.0f, 0.28f, 0.0f);
    Getplayer()->setPos(pos);
    Getplayer()->setRot(ang);
    SaveManager()->setCheckPoint(false, 0, 0);
    Getplayer()->setPos(posOld);
    Getplayer()->setRot(angOld);
    g_SceAt.SetDisable(AT_CHECK_POINT);
    Sce()->exit();
}

/* the switch of the double door */
static void taskDoor() {
    Sce()->execUpCut(cMessage::TEXT_ASK_SWITCH, (const char *)0, false, 0, 1);
    if (getMessage()->m_Answer == cMessage::ANSWER_YES) {
        Snd.SeCall(SE_BLK_ROOM, SE_SWITCH, -1, -1, 0, 0);
    } else {
        Sce()->exit();
    }
    Sce()->sleep(1);
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOOR;
    g_SceAt.SetDisable(AT_DOOR);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    Snd.SeCall(SE_BLK_ROOM, SE_DOOR, -1, -1, 0, 0);
    Sce()->sleep(15);
    setDoor(1, false);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* isFix: at once */
static void setDoor(int isOpen, bool isFix) {
    cOmDoor *pDoorL = (cOmDoor *)objbaseArray.SearchOM("fndor0");
    cOmDoor *pDoorR = (cOmDoor *)objbaseArray.SearchOM("fndor1");
    if (pDoorL && pDoorR) {
        if (isOpen == 1) {
            pDoorL->setLock(false);
            pDoorR->setLock(false);
            pDoorL->setOpen(DOOR_OPEN_MINUS, isFix);
            pDoorR->setOpen(DOOR_OPEN_PLUS, isFix);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
        } else {
            pDoorL->setClose(isFix);
            pDoorR->setClose(isFix);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
        }
    }
}

/* three enemies come for the first switch and three for the second one */
static void setNextEm() {
    switch (Room()->m_LampNum) {
    case 0: {
        cEmWrap em0(5);
        cEmWrap em1(6);
        cEmWrap em2(7);
        g_EmSet.setEm(em0.m_No);
        g_EmSet.setEm(em1.m_No);
        g_EmSet.setEm(em2.m_No);
        em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        em2.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        break;
    }
    case 1: {
        cEmWrap em0(8);
        cEmWrap em1(9);
        cEmWrap em2(10);
        g_EmSet.setEm(em0.m_No);
        g_EmSet.setEm(em1.m_No);
        g_EmSet.setEm(em2.m_No);
        em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        em2.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        break;
    }
    case 2:
        break;
    }
    Room()->m_LampNum++;
}

static void taskLamp0() {
    Sce()->execUpCut(cMessage::TEXT_ASK_SWITCH, (const char *)0, false, 0, 1);
    if (getMessage()->m_Answer != cMessage::ANSWER_YES) {
        Sce()->exit();
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LAMP_0;
    g_SceAt.SetDisable(AT_LAMP_0);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    Snd.SeCall(SE_BLK_ROOM, SE_LAMP, -1, -1, 0, 0);
    Sce()->sleep(15);
    cObj *pLamp = scrArray.SearchScroll("lamp0");
    if (pLamp) {
        pLamp->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    setNextEm();
    checkGate();
    Sce()->exit();
}

static void taskLamp1() {
    Sce()->execUpCut(cMessage::TEXT_ASK_SWITCH, (const char *)0, false, 0, 1);
    if (getMessage()->m_Answer != cMessage::ANSWER_YES) {
        Sce()->exit();
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LAMP_1;
    g_SceAt.SetDisable(AT_LAMP_1);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    Snd.SeCall(SE_BLK_ROOM, SE_LAMP, -1, -1, 0, 0);
    Sce()->sleep(15);
    cObj *pLamp = scrArray.SearchScroll("lamp1");
    if (pLamp) {
        pLamp->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    setNextEm();
    checkGate();
    Sce()->exit();
}

static void taskLamp2() {
    Sce()->execUpCut(cMessage::TEXT_ASK_SWITCH, (const char *)0, false, 0, 1);
    if (getMessage()->m_Answer != cMessage::ANSWER_YES) {
        Sce()->exit();
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LAMP_2;
    g_SceAt.SetDisable(AT_LAMP_2);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    Snd.SeCall(SE_BLK_ROOM, SE_LAMP, -1, -1, 0, 0);
    Sce()->sleep(15);
    cObj *pLamp = scrArray.SearchScroll("lamp2");
    if (pLamp) {
        pLamp->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    setNextEm();
    checkGate();
    Sce()->exit();
}

/* the gate opens when all three switches were pushed */
static void checkGate() {
    if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_LAMP_0) && bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_LAMP_1) &&
        bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_LAMP_2)) {
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Sce()->setCam("A01");
        Sce()->sleep(15);
        setGate(1, 0);
        Sce()->waitCam();
        Sce()->endSoftEvent();
        cOmBase *pGate = objbaseArray.SearchOM("evdor0");
        if (pGate) {
            pGate->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
        Sce()->exit();
    }
}

static void setGate(int isOpen, int isFix) {
    cOmDoor2 *pGate = (cOmDoor2 *)objbaseArray.SearchOM("evdor0");
    if (pGate) {
        if (isOpen == 1) {
            if (isFix == 1) {
                pGate->setOpenFix();
            } else {
                pGate->setOpen();
            }
        } else {
            if (isFix == 1) {
                pGate->setCloseFix();
            } else {
                pGate->setClose();
            }
        }
    }
}
