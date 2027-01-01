#include <new>
#include <stl_algobase.h>

#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmWrap.h"
#include "cObj.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "rnd.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_GOTO = 0, /* where the three from the door go first */
    AT_MESS = 1
};

/* the texts of the room */
enum {
    MESS_TRAPPED = 0x1000
};

/* The enemies come in groups: the number of the dead ones is kept in the save of the room.
   After two the next two go to the player, after four three more come through a door. */
class cR402 {
public:
    static void checkEmSetG1();
    static void checkEmSetG0();
    int chekcEmNum(); /* the enemies that live */
    static void ctrlEmSet();

    int m_EmNum; /* 0x0 how many there were at the beginning */
};

/* numbers for g_RoomSave.getFree */
enum {
    FREE_DEAD_NUM = 0
};

static cR402 *pRoom;
inline cR402 *&Room() { return pRoom; }

static void taskMess();

void R402Init() {
    Room() = new cR402;
    Sce()->taskExec(cR402::ctrlEmSet, -1);
    Sce()->taskExec(cR402::checkEmSetG0, -1);
    Sce()->taskExec(cR402::checkEmSetG1, -1);
    cObj *pScr = scrArray.SearchScroll("Z_Evcap0");
    if (pScr) {
        pScr->m_OtOffset = -4;
    }
    g_SceAt.AtDataSet_exec(AT_MESS, -1, (void *)taskMess, 0, AREA_TRG_NONE);
}

void R402Move() {
}

static void taskMess() {
    Sce()->execUpCut(MESS_TRAPPED, (const char *)0, false, 0, 1);
    Sce()->exit();
}

void cR402::checkEmSetG1() {
    while (g_RoomSave.getFree(FREE_DEAD_NUM) < 2) {
        Sce()->sleep(1);
    }
    cEmWrap em0(4);
    cEmWrap em1(5);
    em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

void cR402::checkEmSetG0() {
    while (g_RoomSave.getFree(FREE_DEAD_NUM) < 4 || Sce()->isEventStartOk() != true) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    cEmWrap em0(6);
    cEmWrap em1(7);
    cEmWrap em2(8);
    em0.setSuspend(false);
    em1.setSuspend(false);
    em2.setSuspend(false);
    em0.setAlphaMode(false);
    em1.setAlphaMode(false);
    em2.setAlphaMode(false);
    Sce()->sleep(10);
    cVec pos;
    g_SceAt.getCenterPos(AT_GOTO, pos);
    Sce()->sleep((irand() & 7) + 2);
    em0.setGoto(pos, EM00_GOTO_1, 0, EM00_GOTO_NO_LIMIT);
    Sce()->sleep((irand() & 7) + 2);
    em1.setGoto(pos, EM00_GOTO_1, 0, EM00_GOTO_NO_LIMIT);
    Sce()->sleep((irand() & 7) + 2);
    em2.setGoto(pos, EM00_GOTO_1, 0, EM00_GOTO_NO_LIMIT);
    Sce()->sleep(10);
    Sce()->waitCam();
    em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em2.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->endSoftEvent();
    Sce()->exit();
}

int cR402::chekcEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

void cR402::ctrlEmSet() {
    Sce()->sleep(1);
    Room()->m_EmNum = Room()->chekcEmNum() + g_RoomSave.getFree(FREE_DEAD_NUM);
    while (1) {
        g_RoomSave.getFree(FREE_DEAD_NUM) = Room()->m_EmNum - Room()->chekcEmNum();
        Sce()->sleep(1);
    }
}
