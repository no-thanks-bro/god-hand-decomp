#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "Sys.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_OPENING = 0
};

/* a battle with a boss, a scene before it and a scene after it */
class cR504 {
public:
    cR504();
    void Move();
    static void BossControlTask();
    int NumberEm();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000 /* the opening scene was shown */
};

static cR504 *pRoom;
inline cR504 *&Room() { return pRoom; }

void R504Init() {
    Room() = new cR504;
    getCockpit()->m_BossBar.roomInit();
}

void R504Move() {
    if (Room()) {
        Room()->Move();
    }
}

cR504::cR504() {
    Sce()->taskExec(BossControlTask, -1);
}

void cR504::Move() {
}

void cR504::BossControlTask() {
    cR504 *pRoom = Room();
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        while (g_SceAt.isHit(AT_OPENING, SCE_HIT_IN) != true) {
            Sce()->sleep(1);
        }
        Sce()->waitEventStartOk();
        if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE)) {
            Event.playStartWait(0x21);
        }
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    }
    cVec pos(0.02f, 1.59f, -9.03f);
    cVec ang(0.0f, RAD(169.0f), 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    Snd.SetBgmState(BGM_STATE_1);
    {
        cEmWrap em(1);
        em.release();
        cEmWrap boss(0);
        g_EmSet.setEm(boss.m_No);
        int num;
        while ((num = pRoom->NumberEm()) > 0) {
            Sce()->debugPrint("EmCtrl:wait em(%d)", num);
            Sce()->sleep(1);
        }
    }
    Sce()->waitEventStartOk();
    Sce()->sleep(30);
    Event.playStartWait(0x22);
    Sce()->beginRoomJump(ROOM_RESULT, cVec(*(const cVec *)V0001), 0.0f, 0, 0, 1);
    Sce()->exit();
}

int cR504::NumberEm() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}
