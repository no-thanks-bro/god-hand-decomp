#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "include_asm.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* a battle against enemies who come two at a time */
class cR103 {
public:
    enum {
        MESS_NUM = 2
    };

    cSceAtUnit m_Mess[MESS_NUM]; /* 0x00 put where the last two enemies died */
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR103 *pRoom;
inline cR103 *&Room() { return pRoom; }

static void taskVoice();
static void taskOpening();
extern "C" void func_00000670(void);

void R103Init() {
    Room() = new cR103;
    getCockpit()->m_MiddleBoss.roomInit();
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Sce()->taskExec(taskOpening, -1);
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->taskExec(func_00000670, -1);
    }
}

void R103Move() {
}

INCLUDE_ASM(func_00000258);

static void taskVoice() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    Sce()->sleep(30);
    if (g_EmManage.GetEm(em0.m_No)) {
        cEm00 *em = g_EmManage.GetEm(em0.m_No);
        Snd.SeCall(SE_BLK_2, 57, *em, 0, 0, 0, 0);
    }
    Sce()->sleep(90);
    if (g_EmManage.GetEm(em1.m_No)) {
        cEm00 *em = g_EmManage.GetEm(em1.m_No);
        Snd.SeCall(SE_BLK_2, 58, *em, 0, 0, 0, 0);
    }
    Sce()->exit();
}

static void taskOpening() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Getplayer()->setPosAng(cVec(20.0f, 0.03f, -92.37f), -1.6f);
    if (!bitCk(Sys.m_Flag58c, 0x35)) {
        Event.playStartWait(0x1A);
    }
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(func_00000670, -1);
    Sce()->exit();
}

INCLUDE_ASM(func_00000670);
