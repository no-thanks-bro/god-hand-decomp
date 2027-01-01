#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOl0e.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "classFADE.h"
#include "dbObj.h"
#include "espSys.h"
#include "pl00.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_SYMBOL = 0x1000
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_LIGHT = 255,
    SE_LIGHT_END = 256,
    SE_PYRAMID = 257
};

/* The outside of the pyramid with five pillars, three of them are fakes. Behind the first real one waits an enemy in a place of
   its own, the second one makes the light that takes the player into the pyramid. */
class cR700 {
};

/* the numbers of the bits in the flags of the room */
enum {
    ROOM_BIT_PILLAR_1 = 30, /* the first of the two pillars is broken */
    ROOM_BIT_LIGHT = 29,    /* the second one too: the light is there */
    ROOM_BIT_BOSS_DEAD = 28
};
enum {
    ROOM_FLAG_PILLAR_1 = 1 << ROOM_BIT_PILLAR_1,
    ROOM_FLAG_LIGHT = 1 << ROOM_BIT_LIGHT,
    ROOM_FLAG_BOSS_DEAD = 1 << ROOM_BIT_BOSS_DEAD
};

/* bits in Sys.m_RoomWorkFlag, only as long as the player is in the room */
enum {
    WORK_FLAG_NO_ADD_EM = 31, /* taskAddEm ends */
    WORK_FLAG_NO_PILLAR = 30, /* taskPillar ends */
    WORK_FLAG_BOSS_END = 29,  /* R700Move sets the enemies of the room again */
    WORK_FLAG_BOSS_AGAIN = 28 /* the player comes back into the battle with the boss */
};
enum {
    WORK_MASK_NO_ADD_EM = 1 << WORK_FLAG_NO_ADD_EM,
    WORK_MASK_NO_PILLAR = 1 << WORK_FLAG_NO_PILLAR,
    WORK_MASK_BOSS_END = 1 << WORK_FLAG_BOSS_END,
    WORK_MASK_BOSS_AGAIN = 1 << WORK_FLAG_BOSS_AGAIN
};

/* the free words of the room */
enum {
    FREE_PILLAR_1 = 0,    /* the numbers of the two real pillars */
    FREE_PILLAR_2 = 1,
    FREE_BROKEN_FLAG = 2, /* one bit for each pillar that is broken or a fake, from the highest one */
    FREE_PILLAR_NO = 3,   /* the pillar that broke last */
    FREE_ADD_NUM = 4,     /* how many new enemies came */
    FREE_ADD_FLAG = 5,    /* one bit for each number of an enemy that came, from the highest one */
    FREE_ADD_POS = 6,     /* where the last one came, a number in AddPos */
    FREE_ADD_ON = 7,      /* taskAddEm runs */
    FREE_PILLAR_ON = 8    /* taskPillar runs */
};

enum {
    AT_EM = 9,
    AT_LIGHT = 13,   /* in the light */
    AT_MESS = 14,    /* the same place without the light */
    AT_NUM = 15
};

/* the layers of the scenery */
enum {
    LAYER_FIELD = 1,
    LAYER_BOSS = 2,
    LAYER_FIELD_COLL = 3,  /* these two only hit */
    LAYER_FIELD_COLL_2 = 60,
    LAYER_LIGHT = 100
};

enum {
    PILLAR_NUM = 5,
    EM_BOSS = 0,
    ADD_EM_TOP = 11, /* the numbers of the new enemies */
    ADD_EM_END = 31,
    ADD_EM_NUM = 20,
    ADD_POS_NUM = 32
};

/* the steps of taskAddEm */
enum {
    ADD_STEP_WAIT, /* until there are less than two enemies */
    ADD_STEP_TIMER,
    ADD_STEP_SET
};

/* the steps of taskBoss: the battle, then its end */
enum {
    BOSS_START,
    BOSS_SCENE,
    BOSS_FADE_IN,
    BOSS_FADE_IN_WAIT,
    BOSS_BATTLE
};
enum {
    BOSS_END_FADE_OUT,
    BOSS_END_SCENE,
    BOSS_END_FADE_IN
};

/* the steps of taskLight */
enum {
    LIGHT_FADE_OUT_WAIT,
    LIGHT_CAMERA,
    LIGHT_RISE, /* from the pillar up into the sky */
    LIGHT_RISE_FADE_OUT,
    LIGHT_RISE_FADE_OUT_WAIT,
    LIGHT_FLY, /* to the pyramid */
    LIGHT_ARRIVE
};

/* a layer for each pillar, the place around it */
static u32 PillarLayer[] = {30, 40, 50, 20, 10, 0xFFFFFFFF};

static const char *PillarName[PILLAR_NUM] = {"k00", "k01", "k02", "k03", "k04"};

/* where the player stands in the battle at each pillar */
static cVec PillarPos[PILLAR_NUM] = {
    cVec(-28.1763f, 0.1419f, 82.3474f),
    cVec(24.1199f, 0.1438f, 71.202f),
    cVec(21.0138f, 0.0f, 41.7718f),
    cVec(25.5948f, 0.1387f, 199.5453f),
    cVec(-17.5061f, 0.1451f, 159.5478f)
};

/* where new enemies can come */
static cVec AddPos[ADD_POS_NUM] = {
    cVec(-7.4622f, -0.1021f, 35.6593f),
    cVec(19.8992f, 0.0805f, 31.5129f),
    cVec(9.9496f, 0.3491f, 42.7082f),
    cVec(30.2633f, 0.1552f, 43.9552f),
    cVec(-30.2633f, 0.0476f, 44.3668f),
    cVec(-43.5294f, 0.3571f, 60.1232f),
    cVec(-1.6583f, 0.1294f, 70.904f),
    cVec(24.0448f, 0.007f, 80.0261f),
    cVec(40.2129f, 0.0f, 71.7333f),
    cVec(42.2857f, 0.0f, 84.1725f),
    cVec(-28.605f, 0.0f, 72.9772f),
    cVec(-36.4818f, 0.1539f, 82.9775f),
    cVec(-11.6078f, 1.0908f, 89.9775f),
    cVec(-2.4874f, 0.3338f, 92.4654f),
    cVec(-5.3894f, 0.3438f, 108.2218f),
    cVec(-16.9972f, 0.3163f, 114.0268f),
    cVec(-44.3586f, -0.0071f, 109.4658f),
    cVec(-39.7983f, 0.0f, 139.7347f),
    cVec(-24.4594f, 0.0314f, 143.8811f),
    cVec(-28.1905f, 0.0f, 159.6376f),
    cVec(-12.8515f, 0.0f, 191.9797f),
    cVec(-29.8487f, 0.0f, 207.7362f),
    cVec(8.7059f, 0.0f, 207.7362f),
    cVec(38.5546f, 0.0f, 208.1508f),
    cVec(20.5622f, 0.0f, 168.9444f),
    cVec(43.3225f, 0.2087f, 187.7656f),
    cVec(35.5166f, 0.0f, 158.8786f),
    cVec(37.4681f, 0.0f, 137.7989f),
    cVec(43.3225f, 0.0f, 125.3072f),
    cVec(45.2739f, 0.0f, 104.6179f),
    cVec(-43.7995f, 0.0f, 119.712f),
    cVec(-2.083f, 0.0f, 129.5886f)
};

static cR700 *pRoom;
inline cR700 *&Room() { return pRoom; }

static void taskAddEm();
static void taskPillar();
static void taskBoss();
static void taskLight(); /* the scene in which the light comes down to the pyramid */
static void setBossScene(int no);
static void resetBossScene(int no);
static int addEm(const cVec &pos);
static int getEmNum();
static void taskEm();
static void startBoss(int no);
static void endBoss(int no);
static void startAddedEm();
static void taskMess();
static void taskEnterPyramid();

void R700Init() {
    Room() = new cR700;
    int i;
    cObj *pObj[4];
    const char *name[] = {"light1", "light2", "light3", "light4"};
    for (i = 0; i < ARRAY_NUM(name); i++) {
        pObj[i] = scrArray.SearchScroll(name[i]);
        if (pObj[i]) {
            pObj[i]->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        }
    }
    g_RoomSave.getFree(FREE_ADD_ON) = 0;
    g_RoomSave.getFree(FREE_PILLAR_ON) = 0;
    getCockpit()->m_MiddleBoss.roomInit();
    g_SceAt.AtDataSet_exec(AT_EM, -1, (void *)taskEm, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_LIGHT, -1, (void *)taskEnterPyramid, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_MESS, -1, (void *)taskMess, 0, AREA_TRG_NONE);
    displayScrollLayer(LAYER_LIGHT, false);
    displayScrollLayer(LAYER_FIELD, true);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD, true);
    displayScrollLayer(LAYER_BOSS, false);
    g_CollScr.SetLayerCollEnable(LAYER_BOSS, false);
    for (i = 0; i < AT_NUM; i++) {
        g_SceAt.SetEnable(i);
    }
    for (i = 0; i < PILLAR_NUM; i++) {
        displayScrollLayer(PillarLayer[i], false);
        g_CollScr.SetLayerCollEnable(PillarLayer[i], false);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LIGHT)) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_PILLAR_1)) {
            int no[2];
            g_RoomSave.getFree(FREE_BROKEN_FLAG) = 0;
            i = 0;
            while (1) {
                int same = 0;
                no[i] = irand() % PILLAR_NUM;
                for (int j = 0; j < i; j++) {
                    if (no[i] == no[j]) {
                        same = -1;
                    }
                }
                if (same == -1) {
                    continue;
                }
                switch (i) {
                case 0:
                    g_RoomSave.getFree(FREE_PILLAR_1) = no[0];
                    break;
                case 1:
                    g_RoomSave.getFree(FREE_PILLAR_2) = no[1];
                    break;
                }
                i++;
                if (i == 2) {
                    break;
                }
            }
        }
        u32 flag = g_RoomSave.getFree(FREE_BROKEN_FLAG);
        for (i = 0; i < PILLAR_NUM; i++) {
            if (i != g_RoomSave.getFree(FREE_PILLAR_1) && i != g_RoomSave.getFree(FREE_PILLAR_2)) {
                bitOnTop(&flag, i);
                cOl0e *pPillar = (cOl0e *)objbaseArray.SearchOM(PillarName[i]);
                if (pPillar) {
                    pPillar->setFake(true);
                }
            }
        }
        g_RoomSave.getFree(FREE_BROKEN_FLAG) = flag;
        g_SceAt.SetDisable(AT_LIGHT);
        g_SceAt.SetEnable(AT_MESS);
    } else {
        for (i = 0; i < PILLAR_NUM; i++) {
            cOl0e *pPillar = (cOl0e *)objbaseArray.SearchOM(PillarName[i]);
            if (pPillar) {
                pPillar->setFake(true);
            }
        }
        g_SceAt.SetEnable(AT_LIGHT);
        g_SceAt.SetDisable(AT_MESS);
        displayScrollLayer(LAYER_LIGHT, true);
        const char *name[] = {"_p00", "_p01", "_p02", "_p03"};
        cObj *pObj[4];
        for (i = 0; i < ARRAY_NUM(name); i++) {
            pObj[i] = scrArray.SearchScroll(name[i]);
            if (pObj[i]) {
                *pObj[i]->m_pPos = cVec(-7.0f, 45.0f, 49.35f);
            }
        }
        SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
    }
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_BOSS_AGAIN);
    if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_PILLAR_1) && !bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_BOSS_DEAD)) {
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_BOSS_AGAIN);
        Sce()->taskExec(taskBoss, -1);
    } else {
        Sce()->taskExec(taskAddEm, -1);
        Sce()->taskExec(taskPillar, -1);
    }
    cOmBase *pBox = objbaseArray.SearchOM("omda");
    if (pBox) {
        pBox->m_DropItem = 0x908;
    }
}

void R700Move() {
    if (bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_BOSS_END)) {
        g_EmSet.setEmAll();
        startAddedEm();
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BOSS_DEAD;
        SaveManager()->setCheckPoint(false, 0, 0);
        Sce()->taskExec(taskAddEm, -1);
        Sce()->taskExec(taskPillar, -1);
        bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_BOSS_END);
    }
}

/* some time after there are less than two enemies the next one comes at the place nearest to the player */
static void taskAddEm() {
    if (g_RoomSave.getFree(FREE_ADD_ON)) {
        Sce()->exit();
        return;
    }
    int step = ADD_STEP_WAIT;
    int timer = 0;
    g_RoomSave.getFree(FREE_ADD_ON) = 1;
    g_RoomSave.getFree(FREE_ADD_POS) = 0;
    while ((u32)g_RoomSave.getFree(FREE_ADD_NUM) < ADD_EM_NUM) {
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT) || bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_NO_ADD_EM)) {
            break;
        }
        bool isFew = getEmNum() < 2;
        if (!isFew) {
            step = ADD_STEP_WAIT;
        }
        switch (step) {
        case ADD_STEP_WAIT:
            if (isFew) {
                timer = 750;
                step = ADD_STEP_TIMER;
            }
            break;
        case ADD_STEP_TIMER:
            if (timer-- < 0) {
                timer = 0;
                step = ADD_STEP_SET;
            }
            break;
        case ADD_STEP_SET: {
            f32 min = 65535.0f;
            int no = -1;
            for (u32 i = 0; i < ADD_POS_NUM; i++) {
                f32 dist = capVu0MagnitudeSqXZ(&Getplayer()->m_pPos->x, &AddPos[i].x);
                if (dist < min && i != g_RoomSave.getFree(FREE_ADD_POS)) {
                    min = dist;
                    no = i;
                }
            }
            if (no != -1) {
                cVec pos(AddPos[no]);
                step = ADD_STEP_WAIT;
                addEm(pos);
                g_RoomSave.getFree(FREE_ADD_POS) = no;
            }
            break;
        }
        }
        Sce()->sleep(1);
    }
    g_RoomSave.getFree(FREE_ADD_ON) = 0;
    Sce()->exit();
}

/* waits until one of the two pillars is broken: the first one brings the boss, the second one the light */
static void taskPillar() {
    if (g_RoomSave.getFree(FREE_PILLAR_ON)) {
        Sce()->exit();
        return;
    }
    g_RoomSave.getFree(FREE_PILLAR_ON) = 1;
    u32 flag = g_RoomSave.getFree(FREE_BROKEN_FLAG);
    int no[2] = {g_RoomSave.getFree(FREE_PILLAR_1), g_RoomSave.getFree(FREE_PILLAR_2)};
    while (1) {
        flag = g_RoomSave.getFree(FREE_BROKEN_FLAG);
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT) || bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_NO_PILLAR)) {
            break;
        }
        for (int i = 0; i < ARRAY_NUM(no); i++) {
            if (Sce()->isOmBreak(PillarName[no[i]]) && !bitCkTop(&flag, no[i])) {
                bitOnTop(&flag, no[i]);
                g_RoomSave.getFree(FREE_PILLAR_NO) = no[i];
                if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_PILLAR_1)) {
                    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_PILLAR_1;
                    Sce()->sleep(45);
                    Sce()->taskExec(taskBoss, -1);
                    break;
                }
                Sce()->sleep(45);
                if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_BOSS_DEAD)) {
                    Sce()->taskExec(taskLight, -1);
                    break;
                }
                bitOffTop(&flag, no[i]);
                break;
            }
        }
        g_RoomSave.getFree(FREE_BROKEN_FLAG) = flag;
        Sce()->sleep(1);
    }
    g_RoomSave.getFree(FREE_PILLAR_ON) = 0;
    Sce()->exit();
}

/* the battle with the boss at the first pillar */
static void taskBoss() {
    u8 step = BOSS_START;
    bool isEnd = false;
    cEmWrap em(EM_BOSS);
    u8 no = g_RoomSave.getFree(FREE_PILLAR_NO);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BOSS_DEAD) {
        endBoss(no);
        Sce()->exit();
        return;
    }
    if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_BOSS_AGAIN)) {
        Sce()->waitEventStartOk();
        Event.playStartWait(0x7B);
    } else {
        cOmBase *pPillar = objbaseArray.SearchOM(PillarName[no]);
        if (pPillar) {
            ReleaseObj(pPillar);
        }
        step = BOSS_BATTLE;
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_NO_ADD_EM);
        bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_NO_PILLAR);
        setBossScene(no);
        startBoss(no);
    }
    while (1) {
        switch (step) {
        case BOSS_START:
            Sce()->startSoftEvent(SOFT_EVENT_0);
            Getplayer()->setSuspend(false);
            step++;
            break;
        case BOSS_SCENE: {
            cOmBase *pPillar = objbaseArray.SearchOM(PillarName[no]);
            if (pPillar) {
                ReleaseObj(pPillar);
            }
            bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_NO_ADD_EM);
            bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_NO_PILLAR);
            setBossScene(no);
            step++;
            break;
        }
        case BOSS_FADE_IN:
            startBoss(no);
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 30);
            step++;
            break;
        case BOSS_FADE_IN_WAIT:
            if (Fade.m_Status) {
                Sce()->endSoftEvent();
                step++;
            }
            break;
        case BOSS_BATTLE:
            if (em.isDead()) {
                Sce()->sleep(30);
                isEnd = true;
            }
            break;
        }
        if (isEnd) {
            break;
        }
        Sce()->sleep(1);
    }
    step = BOSS_END_FADE_OUT;
    isEnd = false;
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Getplayer()->setSuspend(false);
    Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
    while (1) {
        switch (step) {
        case BOSS_END_FADE_OUT:
            step = Fade.isEnd();
            break;
        case BOSS_END_SCENE:
            endBoss(no);
            step = BOSS_END_FADE_IN;
            break;
        case BOSS_END_FADE_IN:
            if (!bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_BOSS_END)) {
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 30);
                isEnd = true;
            }
            break;
        }
        if (isEnd) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->endSoftEvent();
    Sce()->exit();
}

static void taskLight() {
    const char *name[] = {"_p00", "_p01", "_p02", "_p03"};
    cObj *pObj[4];
    int num = ARRAY_NUM(name);
    u8 step = LIGHT_FADE_OUT_WAIT;
    u8 no = g_RoomSave.getFree(FREE_PILLAR_NO);
    cVec pos(PillarPos[no]);
    cVec oldPos;
    bool isEnd = false;
    cVec move;
    cVec way(ZeroVec);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
    while (1) {
        switch (step) {
        case LIGHT_FADE_OUT_WAIT:
            if (Fade.isEnd()) {
                cOmBase *pPillar = objbaseArray.SearchOM(PillarName[no]);
                if (pPillar) {
                    ReleaseObj(pPillar);
                }
                bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_NO_ADD_EM);
                bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_NO_PILLAR);
                for (int i = 0; i < num; i++) {
                    pObj[i] = scrArray.SearchScroll(name[i]);
                }
                move.set(0.0f, 0.25f, 0.0f);
                step++;
            }
            break;
        case LIGHT_CAMERA:
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            Sce()->setCam("A00");
            Snd.SeCall(SE_BLK_ROOM, SE_LIGHT, -1, -1, 0, 0);
            step++;
            break;
        case LIGHT_RISE:
            for (int i = 0; i < ARRAY_NUM(pObj); i++) {
                if (pObj[i]) {
                    *pObj[i]->m_pPos += move;
                }
            }
            way += move;
            if (Sce()->isCamEnd()) {
                step++;
            }
            break;
        case LIGHT_RISE_FADE_OUT:
            Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            step++;
            break;
        case LIGHT_RISE_FADE_OUT_WAIT:
            if (Fade.isEnd()) {
                for (int i = 0; i < ARRAY_NUM(pObj); i++) {
                    if (pObj[i]) {
                        pObj[i]->m_pPos->y = 45.0f;
                    }
                }
                move.set(0.0f, 0.0f, 0.5f);
                way = ZeroVec;
                step++;
                Sce()->setCam("A01");
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            } else {
                for (int i = 0; i < ARRAY_NUM(pObj); i++) {
                    if (pObj[i]) {
                        *pObj[i]->m_pPos += move;
                    }
                }
            }
            break;
        case LIGHT_FLY:
            for (int i = 0; i < ARRAY_NUM(pObj); i++) {
                if (pObj[i]) {
                    *pObj[i]->m_pPos += move;
                }
            }
            way += move;
            if (way.z >= 70.0f) {
                way = ZeroVec;
                step++;
            }
            break;
        case LIGHT_ARRIVE:
            for (int i = 0; i < ARRAY_NUM(pObj); i++) {
                if (pObj[i]) {
                    *pObj[i]->m_pPos = cVec(-7.0f, 45.0f, 49.35f);
                }
            }
            isEnd = true;
            SetEffect(eEffDataType_Room, eEffId_2, 0, 0, -1, EFF_OWNER_SAME);
            Sce()->sleep(90);
            Sce()->endSoftEvent();
            ((pl00 *)Getplayer())->clearMotionCam(0, 1);
            KillEffect(eEffDataType_Room, eEffId_2, eEspEraseMode_Both);
            SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
            displayScrollLayer(LAYER_LIGHT, true);
            Snd.SeCall(SE_BLK_ROOM, SE_LIGHT_END, &cVec(-7.0f, 0.5f, 49.35f).x, 0, 0);
            break;
        }
        if (isEnd) {
            break;
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetEnable(AT_LIGHT);
    g_SceAt.SetDisable(AT_MESS);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LIGHT;
    oldPos = *Getplayer()->getPos();
    Getplayer()->setPos(pos);
    SaveManager()->setCheckPoint(false, 0, 0);
    Getplayer()->setPos(oldPos);
    bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_NO_ADD_EM);
    bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_NO_PILLAR);
    Sce()->taskExec(taskAddEm, -1);
    Sce()->taskExec(taskPillar, -1);
    Sce()->exit();
}

/* the scenery for the battle at a pillar in place of the whole field */
static void setBossScene(int no) {
    for (int i = 0; i < PILLAR_NUM; i++) {
        cOmBase *pPillar = objbaseArray.SearchOM(PillarName[i]);
        if (pPillar) {
            pPillar->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    }
    displayScrollLayer(LAYER_FIELD, false);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD, false);
    displayScrollLayer(LAYER_BOSS, true);
    g_CollScr.SetLayerCollEnable(LAYER_BOSS, true);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD_COLL, false);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD_COLL_2, false);
    displayScrollLayer(PillarLayer[no], true);
    g_CollScr.SetLayerCollEnable(PillarLayer[no], true);
    for (int i = 0; i < AT_NUM; i++) {
        if (i != AT_EM && i != AT_LIGHT && i != AT_MESS) {
            g_SceAt.SetDisable(i);
        }
    }
}

/* the whole field again */
static void resetBossScene(int no) {
    for (int i = 0; i < PILLAR_NUM; i++) {
        cOmBase *pPillar = objbaseArray.SearchOM(PillarName[i]);
        if (pPillar) {
            pPillar->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        }
    }
    displayScrollLayer(LAYER_FIELD, true);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD, true);
    displayScrollLayer(LAYER_BOSS, false);
    g_CollScr.SetLayerCollEnable(LAYER_BOSS, false);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD_COLL, true);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD_COLL_2, true);
    displayScrollLayer(PillarLayer[no], false);
    g_CollScr.SetLayerCollEnable(PillarLayer[no], false);
    for (int i = 0; i < AT_NUM; i++) {
        if (i != AT_EM && i != AT_LIGHT && i != AT_MESS) {
            g_SceAt.SetEnable(i);
        }
    }
}

/* one of the new enemies that was not there yet, by chance; 0: none came */
static int addEm(const cVec &pos) {
    if ((u32)g_RoomSave.getFree(FREE_ADD_NUM) >= ADD_EM_NUM) {
        return 0;
    }
    u32 flag = g_RoomSave.getFree(FREE_ADD_FLAG);
    u32 count = 0;
    u32 no;
    while (1) {
        no = irand() % ADD_EM_NUM + ADD_EM_TOP;
        if (!bitCkTop(&flag, no)) {
            break;
        }
        if (count++ > 512) {
            return 0;
        }
    }
    bitOnTop(&flag, no);
    g_RoomSave.getFree(FREE_ADD_FLAG) = flag;
    cEmWrap em(no);
    g_EmSet.updateSetDataPos(no, pos);
    g_EmSet.setEm(em.m_No);
    em.StartAction();
    g_RoomSave.getFree(FREE_ADD_NUM)++;
    return 1;
}

/* how many enemies of the two kinds live */
static int getEmNum() {
    int num = 0;
    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && pEm->checkDeadFlag() != true && (pEm->m_EmKind == OBJ_ID_EM26 || pEm->m_EmKind == OBJ_ID_EM0F)) {
            num++;
        }
    }
    return num;
}

static void taskEm() {
    cEmWrap em0(5);
    cEmWrap em1(7);
    cEmWrap em2(8);
    cEmWrap *pEms[] = {&em0, &em1, &em2};
    for (u32 i = 0; i < ARRAY_NUM(pEms); i++) {
        g_EmSet.setEm(pEms[i]->m_No);
        pEms[i]->StartAction();
    }
    g_SceAt.SetDisable(AT_EM);
    Sce()->exit();
}

/* the player and the boss stand at the pillar, all other enemies are gone */
static void startBoss(int no) {
    cEmWrap em(EM_BOSS);
    cVec plPos(PillarPos[no]);
    f32 plAng = 0.0f;
    cVec emPos(PillarPos[no]);
    f32 emAng = PI;
    plPos.z -= 4.0f;
    emPos.z += 4.0f;
    g_EmManage.ReleaseEmAll();
    g_EmSet.updateSetDataPos(EM_BOSS, emPos);
    g_EmSet.updateSetDataRot(EM_BOSS, emAng);
    Getplayer()->setPos(plPos);
    Getplayer()->m_Rot.y = plAng;
    ((pl00 *)Getplayer())->reset();
    getCockpit()->m_MiddleBoss.m_Flag |= cCockMiddleBoss::FLAG_SHOW;
    if (!(Sys.m_RoomWorkFlag & WORK_MASK_BOSS_AGAIN)) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    g_EmSet.setEm(em.m_No);
    em.setDropItem(OBJ_ID_ITEM_9C2);
    Snd.SetBgmState(BGM_STATE_1);
}

/* back to the field */
static void endBoss(int no) {
    cEmWrap em(EM_BOSS);
    cVec pos(PillarPos[no]);
    *Getplayer()->m_pPos = pos;
    Getplayer()->m_Rot.y = 0.0f;
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    em.release();
    bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_NO_ADD_EM);
    bitOff(Sys.m_RoomWorkFlag, WORK_FLAG_NO_PILLAR);
    resetBossScene(no);
    bitOn(Sys.m_RoomWorkFlag, WORK_FLAG_BOSS_END);
    Snd.SetBgmState(BGM_STATE_0);
}

/* the new enemies that were here before the battle */
static void startAddedEm() {
    u32 flag = g_RoomSave.getFree(FREE_ADD_FLAG);
    for (int no = ADD_EM_TOP; no < ADD_EM_END; no++) {
        if (bitCkTop(&flag, no)) {
            cEmWrap em(no);
            em.StartAction();
        }
    }
}

/* the player is at the pyramid, the light is not there */
static void taskMess() {
    Sce()->waitEventStartOk();
    Sce()->execUpCut(MESS_SYMBOL, (const char *)0, false, 0, 1);
    Sce()->exit();
}

/* the light takes the player into the pyramid */
static void taskEnterPyramid() {
    cVec pos;
    g_SceAt.getCenterPos(AT_LIGHT, pos);
    Getplayer()->m_MutekiTime = 90.0f;
    g_EmManage.m_IsNoAttack = 1;
    *Getplayer()->m_pPos = pos;
    cObjBase *pJacket = GetJacket();
    if (pJacket) {
        pJacket->m_ObjFlag |= cObj::CLOTH_FOLLOW;
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, SE_PYRAMID, -1, -1, 0, 0);
    SetEffect(eEffDataType_Room, eEffId_6, 0, 0, -1, EFF_OWNER_SAME);
    Getplayer()->setSuspend(false);
    GetJacket()->setSuspend(false);
    ((pl00 *)Getplayer())->DiscardWeapon();
    ((pl00 *)Getplayer())->DiscardThrowObj();
    ((pl00 *)Getplayer())->setPyramidIn();
    Sce()->sleep(90);
    Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
    while (!Fade.isEnd()) {
        Sce()->sleep(1);
    }
    Sce()->endSoftEvent();
    Sce()->beginRoomJump(0x702, cVec(0.0f, 0.01f, 0.0f), 0.0f, 0, 0, 0);
    Sce()->exit();
}
