#include <new>
#include <stl_algobase.h>

#include "cCollisionScroll.h"
#include "cObjBaseArray.h"
#include "cOl1b.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"

/* the areas of the room */
enum {
    AT_EXIT = 0
};

/* two parts of a bridge: when the first one moves, the second one goes down too */
class cR508 {
public:
    cR508();
    void Move();
    void initBridge();
    static void checkBridge();
    static void ShipCheckTask();

    cOl1b *m_pBridge;  /* 0x0 */
    cOl1b *m_pBridge2; /* 0x4 */
};

enum {
    ROOM_FLAG_BRIDGE = 0x80000000 /* the bridge is down */
};

static cR508 *pRoom;
inline cR508 *&Room() { return pRoom; }

void R508Init() {
    Room() = new cR508;
    Room()->initBridge();
}

void R508Move() {
    if (Room()) {
        Room()->Move();
    }
}

cR508::cR508() {
    Sce()->taskExec(ShipCheckTask, -1);
}

void cR508::Move() {
}

void cR508::initBridge() {
    m_pBridge = (cOl1b *)objbaseArray.SearchOM("DRWBRD01");
    m_pBridge2 = (cOl1b *)objbaseArray.SearchOM("DRWBRD2");
    if (m_pBridge && m_pBridge2) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BRIDGE)) {
            Sce()->taskExec(checkBridge, -1);
        } else {
            m_pBridge->setCloseFix();
            m_pBridge2->setCloseFix();
            g_CollScr.SetCollEnable("MOV_BRD1", false);
        }
    }
}

/* waits until the first bridge has moved, lets the second one down and opens the way when it lies */
void cR508::checkBridge() {
    do {
        if (Room()->m_pBridge->isActive() == true) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BRIDGE;
            break;
        }
        Sce()->sleep(1);
    } while (1);
    Room()->m_pBridge2->setClose();
    while (1) {
        if (!Room()->m_pBridge->isActive()) {
            g_CollScr.SetCollEnable("MOV_BRD1", false);
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

void cR508::ShipCheckTask() {
    while (!g_SceAt.isHit(AT_EXIT, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    g_SceAt.AtExecute((u16)0);
    Sce()->exit();
}
