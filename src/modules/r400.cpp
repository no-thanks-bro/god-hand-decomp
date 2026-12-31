#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cEmSetParam.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "Sys.h"
#include "types.h"

class cR400 {
public:
    static void startEvent40();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000 /* the opening scene was shown */
};

static cR400 *pRoom;
inline cR400 *&Room() { return pRoom; }

void R400PreInit() {
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE) && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        g_EmSet.stopEmSet1Time();
    }
}

void R400Init() {
    Room() = new cR400;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Sce()->taskExec(cR400::startEvent40, -1);
    }
}

void R400Move() {
}

void cR400::startEvent40() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    cOmBase *drum0 = objbaseArray.SearchOM("FxDrm0");
    cOmBase *drum1 = objbaseArray.SearchOM("FxDrm1");
    if (drum0) {
        bitOff(drum0->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    }
    if (drum1) {
        bitOff(drum1->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    }
    Event.playStartWait(0x40);
    if (drum0) {
        bitOn(drum0->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    }
    if (drum1) {
        bitOn(drum1->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    }
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->exit();
}
