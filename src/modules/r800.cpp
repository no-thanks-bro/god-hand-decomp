#include <new>
#include <stl_algobase.h>

#include "cEvent.h"
#include "cObj.h"
#include "cOmSub.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "classFADE.h"
#include "objId.h"
#include "pl00.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_GONDOLA = 7
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_GONDOLA = 0x10E
};

/* the gondola: the player leaves the stage in it */
class cR800 {
public:
    static void startEvent8B();
    static void execGondola();
};

enum {
    ROOM_FLAG_OPENING = 0x80000000 /* the opening scene was shown */
};

static cR800 *pRoom;
inline cR800 *&Room() { return pRoom; }

void R800Init() {
    Room() = new cR800;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Sce()->taskExec(cR800::startEvent8B, -1);
    }
    g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_GONDOLA), -1, (void *)cR800::execGondola, 0, AREA_TRG_NONE);
}

void R800Move() {
}

void cR800::startEvent8B() {
    Getplayer()->setPosAng(cVec(0.49f, 0.02f, 31.26f), 3.0f);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Event.playStartWait(0x8B);
    Sce()->exit();
}

void cR800::execGondola() {
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, SE_GONDOLA, -1, -1, 0, 0);
    Sce()->setCam("A00");
    ((pl00 *)Getplayer())->setEventWait();
    pl00 *pl = (pl00 *)Getplayer();
    Getplayer()->setSuspend(false);
    if (pl->m_pWeapon || pl->m_pThrowObj) {
        pl->DiscardWeapon();
        pl->DiscardThrowObj();
    }
    cObj *gondola = scrArray.SearchScroll("_8a");
    cObj *part0 = scrArray.SearchScroll("_8b");
    cObj *part1 = scrArray.SearchScroll("_8d");
    cObj *part2 = scrArray.SearchScroll("_8e");
    cObj *part3 = scrArray.SearchScroll("_8f");
    cObj *part4 = scrArray.SearchScroll("_8g");
    if (gondola && part0 && part1 && part2 && part3 && part4) {
        cVec move(0.0f, 6.0f, 0.0f);
        cOmSub sub;
        sub.initMove1_pos(gondola, -1, 90, move, 0.2f, 0.2f);
        sub.setVibration(6, 6, 1.0f, 0.3f, 1.0f);
        sub.addChild(Getplayer());
        sub.addChild(part0);
        sub.addChild(part1);
        sub.addChild(part2);
        sub.addChild(part3);
        sub.addChild(part4);
        for (u32 i = 0; i < 60; i++) {
            sub.move();
            Sce()->sleep(1);
        }
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
        for (u32 i = 0; i < 30; i++) {
            sub.move();
            Sce()->sleep(1);
        }
    }
    Sce()->endSoftEvent();
    Sce()->beginRoomJump(ROOM_RESULT, ZeroVec, 0.0f, 0, 0, 1);
    Sce()->exit();
}
