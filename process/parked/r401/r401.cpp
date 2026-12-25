/* r401, whole file: all 3 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "cCockpit.h"
#include "cCollisionUnit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "types.h"

/* stand-ins: begin */
class cEmSetParam { public: int setEm(u8 no); void stopEmSet1Time(); u8 f[0x3C]; };
extern cEmSetParam g_EmSet;
enum eScehitType { SCE_HIT_0 };
class cSceAtManager { public: int isHit(u32 no, eScehitType type); u8 f[0x40]; };
extern cSceAtManager g_SceAt;
/* stand-ins: end */

class cR401 {
public:
    static void checkBattle();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR401 *pRoom;

void R401Init() {
    pRoom = new cR401;
    getCockpit()->m_MiddleBoss.roomInit();
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->taskExec(cR401::checkBattle, -1);
    }
}

void R401Move() {
}

void cR401::checkBattle() {
    cEmWrap em2(2);
    cEmWrap boss(0);
    cEmWrap em1(1);

    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        while (g_SceAt.isHit(0, SCE_HIT_0) != 1) {
            em2.setMutekiTimer(2.0f);
            Sce()->sleep(1);
        }
        while (!Sce()->isEventStartOk()) {
            Sce()->sleep(1);
        }
        Event.playStartWait(0x36);
        Getplayer()->setPosAng(cVec(-0.25f, 0.0f, -13.05f), -3.06f);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        em2.setDead();
        em2.release();
        g_EmSet.setEm(boss.m_No);
        g_EmSet.setEm(em1.m_No);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    getCockpit()->m_MiddleBoss.m_Flag |= cCockMiddleBoss::FLAG_SHOW;
    Snd.SetBgmState(BGM_STATE_1);
    while (boss.isDead() != 1) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Event.playStartWait(0x37);
    Sce()->beginRoomJump(0x21, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}
