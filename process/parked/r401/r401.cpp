/* r401, whole file: all 3 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "cCollisionUnit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cGameObj.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"

/* stand-ins: begin */
class cCockScroll { public: void OnScroll(u16 no, u16 a); u8 f[0x110]; };
class cCockBossBar { public: void roomInit(); u8 f[0xD0]; };
class cCockMiddleBoss { public: void roomInit(); u8 field_0x000[0x90]; u32 m_Flag; u8 f[0x2FC]; };
class cCockLastBossBar { public: void roomInit(); u8 f[0xD0]; };
class cCockpit {
public:
    u8 field_0x0000[0x1CB0];
    cCockScroll m_Scroll;
    cCockBossBar m_BossBar;
    cCockMiddleBoss m_MiddleBoss;
    cCockLastBossBar m_LastBossBar;
};
extern cCockpit *Cockpit;
class cEmSetParam { public: int setEm(u8 no); void stopEmSet1Time(); u8 f[0x3C]; };
extern cEmSetParam g_EmSet;
class cPlBase : public cGameObj { public: void setHp(s16 hp) { if (hp >= m_Hp) { m_HpMax = m_Hp; } else { m_HpMax = hp; } } };
cPlBase *Getplayer();
enum eScehitType { SCE_HIT_0 };
class cSceAtManager { public: int isHit(u32 no, eScehitType type); u8 f[0x40]; };
extern cSceAtManager g_SceAt;
inline void setPosAng(cGameObj *obj, const cVec &pos, f32 angY) {
    obj->setPos(pos);
    obj->setRot(cVec(0.0f, angY, 0.0f));
}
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
    Cockpit->m_MiddleBoss.roomInit();
    Cockpit->m_MiddleBoss.m_Flag &= ~0x80000000;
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
        setPosAng(Getplayer(), cVec(-0.25f, 0.0f, -13.05f), -3.06f);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        em2.setDead();
        em2.release();
        g_EmSet.setEm(boss.m_No);
        g_EmSet.setEm(em1.m_No);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    Cockpit->m_MiddleBoss.m_Flag |= 0x80000000;
    Snd.SetBgmState(BGM_STATE_1);
    while (boss.isDead() != 1) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Event.playStartWait(0x37);
    Sce()->beginRoomJump(0x21, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}
