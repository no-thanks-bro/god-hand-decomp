#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_GOTO_0 = 0, /* the enemies that come in pairs go there */
    AT_GOTO_1 = 1,
    AT_LAST_GOTO_0 = 2, /* the last two */
    AT_LAST_GOTO_1 = 3
};

/* the ways out of the room */
enum {
    JUMP_EXIT = 1
};

/* layers of the scenery */
enum {
    LAYER_BATTLE = 1
};

/* the texts of the room */
enum {
    MESS_COSTUME = 0x1000,
    MESS_LOST_BALLS = 0x1001
};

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

/* numbers of the bits of Sys.m_RoomWorkFlag: the pair is in the battle; before that it cannot be hurt */
enum {
    WORK_FLAG_VOICE = 26,  /* two are dead: the leaders speak */
    WORK_FLAG_PAIR_4 = 28, /* the enemies 0 and 1 */
    WORK_FLAG_PAIR_3 = 29, /* 4 and 5 */
    WORK_FLAG_PAIR_2 = 30, /* 6 and 7 */
    WORK_FLAG_PAIR_1 = 31  /* 2 and 3 */
};

static cR103 *pRoom;
inline cR103 *&Room() { return pRoom; }
inline bool ckWorkFlag(int no) { return bitCk(&Sys.m_RoomWorkFlag, no); }

static void taskVoice();
static void taskOpening();
static void taskBattle();

void R103Init() {
    Room() = new cR103;
    getCockpit()->m_MiddleBoss.roomInit();
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING)) {
        Sce()->taskExec(taskOpening, -1);
    } else if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CLEAR)) {
        Sce()->taskExec(taskBattle, -1);
    }
}

void R103Move() {
}

/* the enemies who wait cannot be hurt */
static void taskGuard() {
    while (1) {
        if (!ckWorkFlag(WORK_FLAG_PAIR_1)) {
            cEmWrap em0(2);
            cEmWrap em1(3);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (!ckWorkFlag(WORK_FLAG_PAIR_2)) {
            cEmWrap em0(6);
            cEmWrap em1(7);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (!ckWorkFlag(WORK_FLAG_PAIR_3)) {
            cEmWrap em0(4);
            cEmWrap em1(5);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (ckWorkFlag(WORK_FLAG_PAIR_4)) {
            break;
        }
        cEmWrap em0(0);
        cEmWrap em1(1);
        em0.setMutekiTimer(20.0f);
        em1.setMutekiTimer(20.0f);
        em0.setLockOff(true);
        em1.setLockOff(true);
        g_Sce->sleep(1);
    }
    g_Sce->exit();
}

static void taskVoice() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    Sce()->sleep(30);
    if (g_EmManage.GetEm(em0.m_No)) {
        cEm00 *pEm = g_EmManage.GetEm(em0.m_No);
        Snd.SeCall(SE_BLK_ROOM, 57, *pEm, 0, 0, 0, 0);
    }
    Sce()->sleep(90);
    if (g_EmManage.GetEm(em1.m_No)) {
        cEm00 *pEm = g_EmManage.GetEm(em1.m_No);
        Snd.SeCall(SE_BLK_ROOM, 58, *pEm, 0, 0, 0, 0);
    }
    Sce()->exit();
}

static void taskOpening() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Getplayer()->setPosAng(cVec(20.0f, 0.03f, -92.37f), -1.6f);
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_SCENE)) {
        Event.playStartWait(0x1A);
    }
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

/* the battle: the enemies come two at a time */
static void taskBattle() {
    Snd.SetBgmState(BGM_STATE_2);
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    Sce()->taskExec(taskGuard, -1);
    Sce()->sleep(30);
    cEmWrap em0(0);
    cEmWrap em1(1);
    {
        cVec pos0;
        cVec pos1;
        g_SceAt.getCenterPos(AT_GOTO_0, pos0);
        g_SceAt.getCenterPos(AT_GOTO_1, pos1);
        u32 time = 0;
        cEmWrap em2(2);
        cEmWrap em3(3);
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_PAIR_1);
        em2.setGoto(pos0, EM00_GOTO_2, 0, 150.0f);
        em3.setGoto(pos1, EM00_GOTO_2, 0, 150.0f);
        em2.setLockOff(false);
        em3.setLockOff(false);
        Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
        u32 i = 0;
        while (i < 1801) {
            if (em2.isDead() == true || em3.isDead() == true) {
                break;
            }
            i++;
            time++;
            Sce()->sleep(1);
        }
        cEmWrap em6(6);
        cEmWrap em7(7);
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_PAIR_2);
        em6.setGoto(pos0, EM00_GOTO_2, 0, 150.0f);
        em7.setGoto(pos1, EM00_GOTO_2, 0, 150.0f);
        em6.setLockOff(false);
        em7.setLockOff(false);
        Snd.SeCall(SE_BLK_ROOM, 51, -1, -1, 0, 0);
        while (1) {
            u32 num = 0;
            if (em2.isDead() == true) {
                num++;
            }
            if (em3.isDead() == true) {
                num++;
            }
            if (em6.isDead() == true) {
                num++;
            }
            if (em7.isDead() == true) {
                num++;
            }
            if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_VOICE) && num >= 2) {
                bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_VOICE);
                Sce()->taskExec(taskVoice, -1);
            }
            if (num == 4) {
                break;
            }
            time++;
            Sce()->sleep(1);
        }
        cEmWrap em4(4);
        cEmWrap em5(5);
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_PAIR_3);
        em4.setGoto(pos0, EM00_GOTO_2, 0, 150.0f);
        em5.setGoto(pos1, EM00_GOTO_2, 0, 150.0f);
        em4.setLockOff(false);
        em5.setLockOff(false);
        Snd.SeCall(SE_BLK_ROOM, 52, -1, -1, 0, 0);
        while (1) {
            if (em2.isDead() == true && em3.isDead() == true && em6.isDead() == true && em7.isDead() == true && em4.isDead() == true && em5.isDead() == true) {
                break;
            }
            time++;
            Sce()->sleep(1);
        }
        if ((time < 2851 && CoreSave.getGameLevel() >= GAME_LEVEL_3) || CoreSave.getGameLevel() >= GAME_LEVEL_MAX) {
            cEmWrap em8(8);
            cEmWrap em9(9);
            Sce()->waitEventStartOk();
            Sce()->startSoftEvent(SOFT_EVENT_0);
            Sce()->setCam("A00");
            em0.setSuspend(false);
            em1.setSuspend(false);
            Snd.SeCall(SE_BLK_ROOM, 55, -1, -1, 0, 0);
            em0.StartAction();
            Sce()->sleep(3);
            em1.StartAction();
            Sce()->waitCam();
            em0.setSuspend(true);
            em1.setSuspend(true);
            cOmBase *pDoor = objbaseArray.SearchOM("om26");
            if (!Sce()->isOmBreak(pDoor)) {
                pDoor->setBreak();
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_BREAK, -1, -1, 0, 0);
            }
            bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_EFFECT_STOP);
            bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_EFFECT_MOVE);
            Sce()->setCam("A01");
            g_EmSet.setEm(em8.m_No);
            em8.setSuspend(false);
            Snd.SeCall(SE_BLK_ROOM, 53, -1, -1, 0, 0);
            Sce()->waitCam();
            em8.setSuspend(true);
            pDoor = objbaseArray.SearchOM("om25");
            if (!Sce()->isOmBreak(pDoor)) {
                pDoor->setBreak();
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_BREAK, -1, -1, 0, 0);
            }
            Sce()->setCam("A02");
            g_EmSet.setEm(em9.m_No);
            em9.setSuspend(false);
            Snd.SeCall(SE_BLK_ROOM, 54, -1, -1, 0, 0);
            Sce()->waitCam();
            em9.setSuspend(true);
            Sce()->endSoftEvent();
            while (1) {
                if (em8.isDead() == true && em9.isDead() == true) {
                    break;
                }
                Sce()->sleep(1);
            }
        }
        Snd.SetBgmState(BGM_STATE_1);
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_PAIR_4);
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Sce()->setCam("A03");
        em0.setDropItem(OBJ_ID_ITEM_3D1);
        em1.setDropItem(OBJ_ID_ITEM_GOLD_1000_3D7);
        em0.setSuspend(false);
        em1.setSuspend(false);
        em0.setMutekiTimer(60.0f);
        em1.setMutekiTimer(60.0f);
        g_SceAt.getCenterPos(AT_LAST_GOTO_0, pos0);
        g_SceAt.getCenterPos(AT_LAST_GOTO_1, pos1);
        em0.setGoto(pos0, EM00_GOTO_3, 0, 150.0f);
        em1.setGoto(pos1, EM00_GOTO_3, 0, 150.0f);
        em0.setLockOff(false);
        em1.setLockOff(false);
        Snd.SeCall(SE_BLK_ROOM, 56, -1, -1, 0, 0);
        Sce()->waitCam();
    }
    Sce()->endSoftEvent();
    getCockpit()->m_MiddleBoss.m_Flag |= cCockMiddleBoss::FLAG_SHOW;
    while (1) {
        if (em0.isDead() == true && em1.isDead() == true) {
            break;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    Sce()->sleep(30);
    Snd.SetBgmState(BGM_STATE_0);
    {
        cVec pos(em0.getPos());
        Room()->m_Mess[0].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
        Room()->m_Mess[0].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        Room()->m_Mess[0].m_Mess.m_MessNo = MESS_COSTUME;
        g_SceAt.addUnitData(&Room()->m_Mess[0], SCE_PRIORITY_1, 0, -1);
    }
    {
        cVec pos(em1.getPos());
        Room()->m_Mess[1].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
        Room()->m_Mess[1].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        Room()->m_Mess[1].m_Mess.m_MessNo = MESS_LOST_BALLS;
        g_SceAt.addUnitData(&Room()->m_Mess[1], SCE_PRIORITY_1, 0, -1);
    }
    f32 alpha = 1.0f;
    do {
        alpha -= 0.02f;
        setAlphaScrollLayer(LAYER_BATTLE, alpha);
        Sce()->sleep(1);
    } while (alpha > 0.1f);
    displayScrollLayer(LAYER_BATTLE, false);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_EXIT));
    Sce()->exit();
}
