/* r400, whole file: all 4 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "bit.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "Sys.h"
#include "types.h"

/* stand-ins: begin */
class cEmSetParam { public: int setEm(u8 no); void stopEmSet1Time(); u8 f[0x3C]; };
extern cEmSetParam g_EmSet;
void KeyStop();
void Set_bg_mode(u32 a, u8 r, u8 g, u8 b);
void displayScrollLayer(u32 layer, bool on);
/* stand-ins: end */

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
    if (!bitCk(Sys.m_Flag58c, 0x35) && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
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
        bitOff(drum0->m_OmFlag, 6);
    }
    if (drum1) {
        bitOff(drum1->m_OmFlag, 6);
    }
    Event.playStartWait(0x40);
    if (drum0) {
        bitOn(drum0->m_OmFlag, 6);
    }
    if (drum1) {
        bitOn(drum1->m_OmFlag, 6);
    }
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->exit();
}
