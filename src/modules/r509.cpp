#include <new>
#include <stl_algobase.h>

#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOm5a.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_EM_0 = 7,
    AT_EM_1 = 8,
    AT_CHECK_POINT = 10,
    AT_SCENE = 12
};

/* enemies who come when the player reaches certain places */
class cR509 {
public:
    cR509();
    void Move();
    static void Trig7_8Task();
    static void Trig10Task();
};

enum {
    ROOM_FLAG_SAVED = 0x80000000 /* the player has reached the check point */
};

static cR509 *pRoom;
inline cR509 *&Room() { return pRoom; }

void R509Init() {
    Room() = new cR509;
}

void R509Move() {
    if (Room()) {
        Room()->Move();
    }
}

cR509::cR509() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SAVED)) {
        Sce()->taskExec(Trig10Task, -1);
    } else {
        cOm5a *pDoor = (cOm5a *)objbaseArray.SearchOM("Door001");
        if (pDoor) {
            pDoor->setOpenFix();
        }
    }
    Sce()->taskExec(Trig7_8Task, -1);
}

void cR509::Move() {
}

void cR509::Trig7_8Task() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SAVED)) {
        while (g_SceAt.isHit(AT_SCENE, SCE_HIT_IN) != true) {
            Sce()->sleep(1);
        }
        Sce()->waitEventStartOk();
        Sce()->startSoftEvent(SOFT_EVENT_0);
        cEmWrap em0(11);
        cEmWrap em1(14);
        em0.setSuspend(false);
        em1.setSuspend(false);
        Sce()->setCam("A01");
        Sce()->waitCam();
        Sce()->endSoftEvent();
    }
    while (g_SceAt.isHit(AT_EM_0, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    {
        cEmWrap em0(12);
        cEmWrap em1(13);
        em0.setGoto(cVec(-9.6f, 4.86f, 56.5f), EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
        em1.setGoto(cVec(-9.6f, 4.86f, 54.5f), EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    }
    while (g_SceAt.isHit(AT_EM_1, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    cEmWrap em(17);
    em.setGoto(cVec(-25.3f, 4.86f, 55.5f), EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

void cR509::Trig10Task() {
    while (g_SceAt.isHit(AT_CHECK_POINT, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_SAVED;
    cVec pos(2.11f, 4.88f, 65.6f);
    cVec ang(0.0f, 0.0f, 0.0f);
    SaveManager()->setCheckPoint(true, &pos, &ang);
    Sce()->exit();
}
