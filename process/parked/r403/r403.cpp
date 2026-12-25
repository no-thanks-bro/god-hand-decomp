/* r403, whole file: all 3 functions match (try.py --image r403). Waits only for headers: what stands between the two marks are stand-ins, put the
   #includes of the owners' headers in their place (process/leads/rooms.md, last section, says what these must give), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cGameObj.h"

/* stand-ins: begin */
/* cCockpit.h */
class cCockBossBar { public: void roomInit(); u8 f[0xB8]; int m_B8; u8 g[0x14]; };
class cCockMiddleBoss { public: void roomInit(); u8 f[0x90]; u32 m_Flag; u8 g[0x2FC]; };
class cCockpit { public:
    u8 field_0x0000[0x1DC0];
    cCockBossBar m_BossBar;
    cCockMiddleBoss m_MiddleBoss;
};
extern cCockpit *Cockpit;
/* cEmSetParam.h */
class cEmSetParam {
public:
    int setEm(u8 no);
    void stopEmSet1Time();
    u8 field_0x00[0x3C];
};
extern cEmSetParam g_EmSet;
/* cSceAtManager.h */
class cSceAtUnit;
enum eScehitType { SCE_HIT_0 };
class cSceAtManager {
public:
    int SetEnable(cSceAtUnit *unit);
    int SetDisable(cSceAtUnit *unit);
    int isHit(u32 no, eScehitType type);
    cSceAtUnit *getJumpPointAt(u32 no);
    u8 field_0x00[0x7C];
};
extern cSceAtManager g_SceAt;
/* setScrollFlagScrollLayer.h */
void displayScrollLayer(u32 layer, bool on);
void setAlphaScrollLayer(u32 layer, f32 alpha);
cGameObj *Getplayer();
inline void setPosAng(cGameObj *obj, const cVec &pos, f32 angY) {
    obj->setPos(pos);
    obj->setRot(cVec(0.0f, angY, 0.0f));
}
/* stand-ins: end */

class cR403 {
public:
    static void checkBattle();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR403 *pRoom;

void R403Init() {
    pRoom = new cR403;
    Cockpit->m_MiddleBoss.roomInit();
    Cockpit->m_MiddleBoss.m_Flag &= 0x7FFFFFFF;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->taskExec(cR403::checkBattle, -1);
    }
}

void R403Move() {
}

void cR403::checkBattle() {
    displayScrollLayer(3, false);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        while (g_SceAt.isHit(0, SCE_HIT_0) != 1) {
            Sce()->sleep(1);
        }
        while (!Sce()->isEventStartOk()) {
            Sce()->sleep(1);
        }
        Event.playStartWait(0x4a);
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
        setPosAng(Getplayer(), cVec(-0.92f, 0.0f, 1.99f), 3.1f);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(1));
    Cockpit->m_MiddleBoss.m_Flag |= 0x80000000;
    Snd.SetBgmState(BGM_STATE_1);
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    em0.setDropItem((eObjId)0x3c4);
    em1.setDropItem((eObjId)0x3c3);
    em2.setDropItem((eObjId)0x3c2);
    em0.setGoto(*Getplayer()->getPos(), (EM00_GOTO_TYPE)3, 0, 999999.9f);
    em1.setGoto(*Getplayer()->getPos(), (EM00_GOTO_TYPE)3, 0, 999999.9f);
    displayScrollLayer(3, true);
    f32 alpha = 0.1f;
    do {
        alpha += 0.04f;
        setAlphaScrollLayer(3, alpha);
        Sce()->sleep(1);
    } while (alpha < 1.0f);
    setAlphaScrollLayer(3, 1.0f);
    while (!(em0.isDead() == 1 && em1.isDead() == 1 && em2.isDead() == 1 && Sce()->isEventStartOk() == 1)) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Snd.SetBgmState(BGM_STATE_0);
    Event.playStartWait(0x4b);
    f32 rest = 1.0f;
    do {
        rest -= 0.02f;
        setAlphaScrollLayer(3, rest);
        Sce()->sleep(1);
    } while (rest > 0.1f);
    displayScrollLayer(3, false);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(1));
    Sce()->exit();
}
