#include <new>

#include "capVu0.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "classFADE.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "espSys.h"
#include "objId.h"
#include "types.h"
#include "vec.h"

/* three groups of enemies come one after the other, then their leader */
class cR702 {
};

enum {
    FREE_GROUP = 0 /* number of the free word that holds the group that fights */
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_EXIT = 256, /* goes on at the exit */
    SE_EXIT_OPEN = 262
};

/* the steps of taskBattle */
enum {
    STEP_FADE_OUT,
    STEP_FADE_OUT_WAIT,
    STEP_CAMERA,
    STEP_CAMERA_WAIT,
    STEP_SET_GROUP,
    STEP_SET_GROUP_WAIT,
    STEP_START_GROUP,
    STEP_GROUP,
    STEP_SET_BOSS,
    STEP_BOSS
};

enum {
    AT_EXIT = 3
};

enum {
    GROUP_NUM = 3,
    GROUP_0_EM_NUM = 3,
    GROUP_1_EM_NUM = 3,
    GROUP_2_EM_NUM = 5,
    EM_BOSS = 11
};

static cR702 *pRoom;
/* not used */
static cVec Ang(0.0f, 0.0f, 0.0f);
static cVec Pos(4.53f, 4.91f, 10.48f);

static void taskStart();
static void taskBattle();
static void setGroup();
static void startGroup();
static bool isGroupDead();
static void taskExit();

void R702Init() {
    pRoom = new cR702;
    g_RoomSave.getFree(FREE_GROUP) = 0;
    Sce()->taskExec(taskStart, -1);
    g_SceAt.AtDataSet_exec(AT_EXIT, -1, (void *)taskExit, 0, AREA_TRG_NONE);
    g_SceAt.SetDisable(1);
    g_SceAt.SetDisable(2);
    g_SceAt.SetDisable(AT_EXIT);
}

void R702Move() {
}

/* the battle begins when the player has gone away from the middle */
static void taskStart() {
    cVec center = ZeroVec;
    while (!(capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, center) >= 85.0f)) {
        Sce()->sleep(1);
    }
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

static void taskBattle() {
    u8 step = STEP_FADE_OUT;
    bool isEnd = false;
    cVec center; /* not used */
    g_SceAt.getCenterPos(0, center);
    cEmWrap boss(EM_BOSS);
    while (1) {
        switch (step) {
        case STEP_FADE_OUT:
            Sce()->waitEventStartOk();
            Sce()->startSoftEvent(SOFT_EVENT_0);
            Sce()->setOmSuspend(false);
            Getplayer()->setSuspend(false);
            Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 10);
            step++;
            break;
        case STEP_FADE_OUT_WAIT:
            if (Fade.isEnd()) {
                Getplayer()->setSuspend(true);
                Sce()->setOmSuspend(true);
                step++;
            }
            break;
        case STEP_CAMERA:
            Sce()->setCam("A01");
            SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 10);
            step++;
            break;
        case STEP_CAMERA_WAIT:
            if (Fade.m_Status == 0) {
                step++;
            }
            break;
        case STEP_SET_GROUP:
            setGroup();
            Sce()->waitCam();
            Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 10);
            Sce()->sleep(10);
            KillEffect(eEffDataType_Room, eEffId_1, eEspEraseMode_Both);
            Getplayer()->setSuspend(false);
            step++;
            break;
        case STEP_SET_GROUP_WAIT:
            if (Fade.isEnd()) {
                Sce()->endSoftEvent();
                step++;
            }
            break;
        case STEP_START_GROUP:
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 10);
            startGroup();
            step++;
            break;
        case STEP_GROUP:
            if (isGroupDead()) {
                if ((u32)g_RoomSave.getFree(FREE_GROUP) < GROUP_NUM - 1) {
                    g_RoomSave.getFree(FREE_GROUP)++;
                    step = STEP_FADE_OUT;
                    Sce()->sleep(30);
                } else {
                    int se = Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_CALL, -1, -1, 0, 0);
                    while (!Snd.SeEndCk((eSndId)se)) {
                        Sce()->sleep(1);
                    }
                    Sce()->sleep(15);
                    step++;
                }
            }
            break;
        case STEP_SET_BOSS:
            Sce()->waitEventStartOk();
            Sce()->startSoftEvent(SOFT_EVENT_0);
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_1, -1, -1, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_2, -1, -1, 0, 0);
            g_EmSet.setEm(boss.m_No);
            boss.setSuspend(false);
            Sce()->setCam("A00");
            Sce()->waitCam();
            Sce()->endSoftEvent();
            step++;
            break;
        case STEP_BOSS:
            if (boss.isDead()) {
                isEnd = true;
            }
            break;
        }
        if (isEnd) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A01");
    Snd.SeCall(SE_BLK_ROOM, SE_EXIT_OPEN, -1, -1, 0, 0);
    SetEffect(eEffDataType_Room, eEffId_2, 0, 0, -1, EFF_OWNER_SAME);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_SceAt.SetEnable(AT_EXIT);
    Snd.SeCall(SE_BLK_ROOM, SE_EXIT, cVec(0.0f, 0.0f, 0.0f), 0, 0);
    Sce()->exit();
}

static void setGroup() {
    u32 group = g_RoomSave.getFree(FREE_GROUP);
    if (group >= GROUP_NUM) {
        return;
    }
    cEmWrap em0(0), em1(1), em2(2), em3(3), em4(4), em5(5), em6(6), em7(7), em8(8), em9(9), em10(10);
    cEmWrap *pGroup0[GROUP_0_EM_NUM] = {&em0, &em1, &em2};
    cEmWrap *pGroup1[GROUP_1_EM_NUM] = {&em3, &em4, &em5};
    cEmWrap *pGroup2[GROUP_2_EM_NUM] = {&em6, &em7, &em8, &em9, &em10};
    u32 i;
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GROUP, -1, -1, 0, 0);
    switch (group) {
    case 0:
        for (i = 0; i < GROUP_0_EM_NUM; i++) {
            g_EmSet.setEm(pGroup0[i]->m_No);
            pGroup0[i]->setSuspend(false);
            pGroup0[i]->setAlphaMode(false);
            cEm00 *pEm = g_EmManage.GetEm(pGroup0[i]->m_No);
            if (pEm) {
                SetEffectPos(eEffDataType_Core, eEffId_0B, pEm, pEm->getWorldTranslation(), 1.5f, -1);
            }
        }
        break;
    case 1:
        for (i = 0; i < GROUP_1_EM_NUM; i++) {
            g_EmSet.setEm(pGroup1[i]->m_No);
            pGroup1[i]->setSuspend(false);
            pGroup1[i]->setAlphaMode(false);
            cEm00 *pEm = g_EmManage.GetEm(pGroup1[i]->m_No);
            if (pEm) {
                SetEffectPos(eEffDataType_Core, eEffId_0B, pEm, pEm->getWorldTranslation(), 1.5f, -1);
            }
        }
        break;
    case 2:
        for (i = 0; i < GROUP_2_EM_NUM; i++) {
            g_EmSet.setEm(pGroup2[i]->m_No);
            pGroup2[i]->setSuspend(false);
            pGroup2[i]->setAlphaMode(false);
            cEm00 *pEm = g_EmManage.GetEm(pGroup2[i]->m_No);
            if (pEm) {
                SetEffectPos(eEffDataType_Core, eEffId_0B, pEm, pEm->getWorldTranslation(), 1.5f, -1);
            }
        }
        break;
    }
}

static void startGroup() {
    u32 group = g_RoomSave.getFree(FREE_GROUP);
    if (group >= GROUP_NUM) {
        return;
    }
    cEmWrap em0(0), em1(1), em2(2), em3(3), em4(4), em5(5), em6(6), em7(7), em8(8), em9(9), em10(10);
    cEmWrap *pGroup0[GROUP_0_EM_NUM] = {&em0, &em1, &em2};
    cEmWrap *pGroup1[GROUP_1_EM_NUM] = {&em3, &em4, &em5};
    cEmWrap *pGroup2[GROUP_2_EM_NUM] = {&em6, &em7, &em8, &em9, &em10};
    switch (group) {
    case 0:
        for (u32 i = 0; i < GROUP_0_EM_NUM; i++) {
            pGroup0[i]->StartAction();
        }
        break;
    case 1:
        for (u32 i = 0; i < GROUP_1_EM_NUM; i++) {
            pGroup1[i]->StartAction();
        }
        break;
    case 2:
        for (u32 i = 0; i < GROUP_2_EM_NUM; i++) {
            pGroup2[i]->StartAction();
        }
        break;
    }
}

static bool isGroupDead() {
    u32 group = g_RoomSave.getFree(FREE_GROUP);
    if (group >= GROUP_NUM) {
        return true;
    }
    cEmWrap em0(0), em1(1), em2(2), em3(3), em4(4), em5(5), em6(6), em7(7), em8(8), em9(9), em10(10);
    cEmWrap *pGroup0[GROUP_0_EM_NUM] = {&em0, &em1, &em2};
    cEmWrap *pGroup1[GROUP_1_EM_NUM] = {&em3, &em4, &em5};
    cEmWrap *pGroup2[GROUP_2_EM_NUM] = {&em6, &em7, &em8, &em9, &em10};
    int num = 0;
    u32 i;
    switch (group) {
    case 0:
        for (i = 0; i < GROUP_0_EM_NUM; i++) {
            if (!pGroup0[i]->isDead()) {
                num++;
            }
        }
        break;
    case 1:
        for (i = 0; i < GROUP_1_EM_NUM; i++) {
            if (!pGroup1[i]->isDead()) {
                num++;
            }
        }
        break;
    case 2:
        for (i = 0; i < GROUP_2_EM_NUM; i++) {
            if (!pGroup2[i]->isDead()) {
                num++;
            }
        }
        break;
    }
    return num == 0;
}

static void taskExit() {
    Sce()->beginRoomJump(0x703, cVec(0.0f, 41.7014f, -64.2301f), 0.0f, 0, 2, 0);
    Sce()->exit();
}
