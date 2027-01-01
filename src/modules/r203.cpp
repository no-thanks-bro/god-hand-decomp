#include <new>
#include <stl_algobase.h>

#include "cCockpit.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOl0c.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery */
enum {
    LAYER_AFTER = 1,
    LAYER_BEFORE = 2 /* the battle is not won yet */
};

/* the ways out of the room */
enum {
    JUMP_EXIT = 1
};

/* the free words of the room */
enum { FREE_BATTLE = 0 }; /* the enemies were there once */

/* the wind in the flag: it comes in gusts */
class cR203 {
public:
    f32 m_WindWait;  /* 0x0 seconds until the next gust */
    f32 m_WindTime;  /* 0x4 of the gust, 0 to 1 */
    f32 m_WindSpeed; /* 0x8 */
    f32 m_WindPower; /* 0xC */
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR203 *pRoom;
inline cR203 *&Room() { return pRoom; }

static void startEvent2A();
static void startEvent2B();
static void checkBattle();

namespace {
void MoveFlag();
}

void R203PreInit() {
}

void R203Init() {
    Room() = new cR203;
    getCockpit()->m_MiddleBoss.roomInit();
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    displayScrollLayer(LAYER_AFTER, false);
    displayScrollLayer(LAYER_BEFORE, true);
    Snd.SetBgmState(BGM_STATE_1);
    Sce()->taskExec(startEvent2A, -1);
    Room()->m_WindWait = 1.0f;
    Room()->m_WindTime = 0.0f;
}

void R203Move() {
    MoveFlag();
}

static void startEvent2A() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING) {
        Sce()->taskExec(checkBattle, -1);
        Sce()->exit();
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Event.playStartWait(0x2A);
    Getplayer()->setPosAng(cVec(-1.03f, 0.02f, 5.71f), -3.0f);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(checkBattle, -1);
    Sce()->exit();
}

static void startEvent2B() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Event.playStartWait(0x2B);
    }
    Snd.SetBgmState(BGM_STATE_0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    displayScrollLayer(LAYER_AFTER, true);
    displayScrollLayer(LAYER_BEFORE, false);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    Sce()->exit();
}

static void checkBattle() {
    if (g_RoomSave.getFree(FREE_BATTLE) != 0) {
        Sce()->exit();
        return;
    }
    g_RoomSave.getFree(FREE_BATTLE) = 1;
    Sce()->sleep(1);
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    em0.setDropItem(OBJ_ID_ITEM_GOLD_200);
    em1.setDropItem(OBJ_ID_ITEM_GOLD_500);
    em2.setDropItem(OBJ_ID_ITEM_GOLD_1000);
    while (em2.isDead() != true) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    Sce()->taskExec(startEvent2B, -1);
    Sce()->exit();
}

namespace {
void MoveFlag() {
    cOl0c *pFlag = (cOl0c *)objbaseArray.SearchOM("flag_01");
    if (pFlag) {
        if (Room()->m_WindWait <= 0.0f) {
            cVec move;
            cVec dir;
            VecRotVec(move, cVec(-3.0f + Room()->m_WindTime * 6.0f, 2.5f, -0.2f) * 1.0f, pFlag->m_Rot, 0);
            VecRotVec(dir, cVec(0.0f, 0.0f, 1.0f), pFlag->m_Rot, 0);
            cVec pos = *pFlag->m_pPos + move;
            f32 wind = Room()->m_WindPower * capVu0Cos(Room()->m_WindTime * (2.0f * PI) - PI);
            f32 power = wind < 0.0f ? 0.0f : wind;
            pFlag->m_Cloth.AddWind(pos, 1.7f, dir, power);
            Room()->m_WindTime += Room()->m_WindSpeed;
            if (Room()->m_WindTime >= 1.0f) {
                Room()->m_WindWait = frand(1.0f, 6.0f);
            }
        } else {
            Room()->m_WindWait -= 1.0f / 30.0f;
            if (Room()->m_WindWait <= 0.0f) {
                Room()->m_WindTime = 0.0f;
                Room()->m_WindSpeed = frand(0.003f, 0.01f);
                Room()->m_WindPower = frand(0.1f, 0.32f);
            }
        }
    }
}
}
