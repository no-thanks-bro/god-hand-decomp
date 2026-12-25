/* r400, whole file: all 4 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "bit.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "Sys.h"

/* stand-ins: begin */
class cEmSetParam { public: int setEm(u8 no); void stopEmSet1Time(); u8 f[0x3C]; };
extern cEmSetParam g_EmSet;
class cOmBase : public cGameObj { public: u8 field_0x5b0[8]; int field_0x5b8; };
inline u64 nameToU64(const char *name) {
    u64 id = 0;
    for (int i = 0; i < 8 && name[i]; i++) {
        id |= (u64)name[i] << (i * 8);
    }
    return id;
}
class cObjBaseArray { public:
    cOmBase *SearchOM(unsigned long name);
    cOmBase *SearchOM(const char *name) { return SearchOM(nameToU64(name)); }
    u8 f[0x40]; };
extern cObjBaseArray objbaseArray;
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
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
        drum0->field_0x5b8 &= ~0x40;
    }
    if (drum1) {
        drum1->field_0x5b8 &= ~0x40;
    }
    Event.playStartWait(0x40);
    if (drum0) {
        drum0->field_0x5b8 |= 0x40;
    }
    if (drum1) {
        drum1->field_0x5b8 |= 0x40;
    }
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->exit();
}
