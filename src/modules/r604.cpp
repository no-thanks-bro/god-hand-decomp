#include <new>

#include "bit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cHeatSys.h"
#include "cObjBaseArray.h"
#include "cOl2b.h"
#include "cOl2c.h"
#include "cOmBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "espSys.h"
#include "r6xx.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_NO_HUMAN = 0x1000,
    MESS_BE_HONEST = 0x1001
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_ARM = 224
};

/* A room with a big arm that two levers turn. When the arm has stood in the fire it burns; turned to the other side it
   then opens the way. */
class cR604 {
public:
    int m_FireWait;    /* 0x0 how many frames the arm is in the fire */
    cSceAtUnit m_Mess; /* 0x4 a message where the last enemy died */
};

/* the flags of the room, see cRoomSave::ckFlag */
enum {
    ROOM_FLAG_OPEN = 0, /* the way is open */
    ROOM_FLAG_CAM = 1   /* the view of the room was shown */
};
/* the bits of Sys.m_RoomWorkFlag */
enum {
    BIT_ARM_OPEN = 31,  /* the first lever was used last */
    BIT_ARM_CLOSE = 30, /* the second one */
    BIT_ARM_FIRE = 29,
    BIT_FIRE = 28       /* the scene in which the fire begins was shown */
};

enum {
    AT_LAST_EM = 2,
    AT_EM = 5,
    AT_ADD_EM = 6,
    AT_CAM = 7
};

enum { LAYER_10 = 10 };

/* setArm */
enum {
    ARM_OPEN,
    ARM_OPEN_FIX, /* ..._FIX: at once */
    ARM_CLOSE,
    ARM_CLOSE_FIX,
    ARM_INIT = 8,
    ARM_INIT_FIX,
    ARM_FIRE,
    ARM_FIRE_END
};

/* showArm */
enum {
    ARM_CAM_OPEN,
    ARM_CAM_CLOSE,
    ARM_CAM_FIRE = 3
};

static cR604 *pRoom;
inline cR604 *&Room() { return pRoom; }

static void initRoom();
static void taskEm();
static void taskLastEm();
static void taskAddEm();
static void taskCam();
static void taskOpen();
static void taskLever();
static void setArm(int mode);
static int getArmState();
static int isArmActive();
static int isFire();
static int isFireStart();
static void showArm(int no);

void R604End();

void R604Init() {
    Room() = new cR604;
    initRoom();
    cOmBase *pCasket = objbaseArray.SearchOM("CasketG");
    if (pCasket) {
        pCasket->m_DropItem = OBJ_ID_ITEM_LIFE_3D0;
    }
    pCasket = objbaseArray.SearchOM("CasketR");
    if (pCasket) {
        pCasket->m_DropItem = 0xA3A;
    }
    Sce()->SetRoomExitFunc((void *)R604End, 0);
}

void R604Move() {
    if (!bitCk(&Sys.m_RoomWorkFlag, BIT_ARM_FIRE) && getArmState() == cOl2b::STATE_OPEN && isFire()) {
        if (++Room()->m_FireWait > 10) {
            bitOn(Sys.m_RoomWorkFlag, BIT_ARM_FIRE);
            setArm(ARM_FIRE);
        }
    }
}

void R604End() {
}

static void initRoom() {
    if (!g_RoomSave.ckFlag(ROOM_FLAG_OPEN)) {
        r6xx_setLever("Lever01", R6XX_OBJ_CLOSE_FIX, PI / 3.0f, -PI / 3.0f);
        r6xx_setLever("Lever02", R6XX_OBJ_CLOSE_FIX, -PI / 2.0f, 0.0f);
        r6xx_setLever("Lever01", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        r6xx_setLever("Lever02", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        r6xx_setLever("Lever01", R6XX_OBJ_EVENT_OFF, R6XX_ROT_NONE, R6XX_ROT_NONE);
        r6xx_setLever("Lever02", R6XX_OBJ_EVENT_OFF, R6XX_ROT_NONE, R6XX_ROT_NONE);
        Room()->m_FireWait = 0;
        setArm(ARM_INIT_FIX);
        displayScrollLayer(LAYER_10, false);
        setAlphaScrollLayer(LAYER_10, 0.0f);
        g_CollScr.SetCollEnable("EX_FLR01", false);
        g_CollScr.SetCollEnable("EX_WAL01", false);
        g_CollScr.SetCollEnable("ST_WAL01", true);
        bitOff(Sys.m_RoomWorkFlag, BIT_FIRE);
        bitOff(Sys.m_RoomWorkFlag, BIT_ARM_FIRE);
        bitOff(Sys.m_RoomWorkFlag, BIT_ARM_OPEN);
        bitOff(Sys.m_RoomWorkFlag, BIT_ARM_CLOSE);
        Sce()->taskExec(taskOpen, -1);
        Sce()->taskExec(taskLever, -1);
        Sce()->taskExec(taskEm, -1);
        Sce()->taskExec(taskAddEm, -1);
    } else {
        r6xx_setLever("Lever01", R6XX_OBJ_CLOSE_FIX, PI / 3.0f, -PI / 3.0f);
        r6xx_setLever("Lever02", R6XX_OBJ_OPEN_FIX, -PI / 2.0f, 0.0f);
        r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        setArm(ARM_INIT_FIX);
        displayScrollLayer(LAYER_10, true);
        setAlphaScrollLayer(LAYER_10, 1.0f);
        g_CollScr.SetCollEnable("EX_FLR01", true);
        g_CollScr.SetCollEnable("EX_WAL01", true);
        g_CollScr.SetCollEnable("ST_WAL01", false);
        cEmWrap ems[] = {1, 2, 3};
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            ems[i].release();
        }
        Sce()->taskExec(taskLastEm, -1);
    }
    if (!g_RoomSave.ckFlag(ROOM_FLAG_CAM)) {
        Sce()->taskExec(taskCam, -1);
    }
}

static void taskEm() {
    while (!g_SceAt.isHit(AT_EM, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    eSndId se = (eSndId)Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_CALL, -1, -1, 0, 0);
    while (!Snd.SeEndCk(se)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    cEmWrap em(3);
    g_EmSet.setEm(em.m_No);
    em.setDropItem(OBJ_ID_ITEM_GOLD_1000);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_1, -1, -1, 0, 0);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_2, -1, -1, 0, 0);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    em.setSuspend(false);
    Sce()->setCam("A06");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    while (!em.isDead()) {
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* The message at the place where the enemy died depends on whether the player used the heat mode or a god item. */
static void taskLastEm() {
    cEmWrap em(0);
    g_EmSet.setEm(em.m_No);
    em.setDropItem((eObjId)(OBJ_ID_ITEM_SKILL + PL_SKILL_DOUBLE_SPIN_KICK));
    g_EmManage.GetEm(em.m_No)->setNoLost();
    while (!g_SceAt.isHit(AT_LAST_EM, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SetBgmState(BGM_STATE_1);
    em.setSuspend(false);
    Sce()->setCam("A08");
    Sce()->sleep(15);
    {
        cVec pos(-0.07f, -6.2f, -168.2f);
        if (!em.CkActive()) {
            em.setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
    }
    bool isGodUsed = false;
    Sce()->waitCam();
    Sce()->endSoftEvent();
    u32 itemNum = CoreSave.getGodItemNum();
    while (!em.isDead()) {
        if (!isGodUsed) {
            u32 num = CoreSave.getGodItemNum();
            if (g_HeatSys.m_HeatMode || num < itemNum) {
                isGodUsed = true;
            }
            if (num > itemNum) {
                itemNum = num;
            }
        }
        Sce()->sleep(1);
    }
    cVec pos(em.getPos());
    Room()->m_Mess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
    Room()->m_Mess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    if (isGodUsed) {
        Room()->m_Mess.m_Mess.m_MessNo = MESS_BE_HONEST;
    } else {
        Room()->m_Mess.m_Mess.m_MessNo = MESS_NO_HUMAN;
    }
    g_SceAt.addUnitData(&Room()->m_Mess, SCE_PRIORITY_1, 0, -1);
    Snd.SetBgmState(BGM_STATE_0);
    Sce()->exit();
}

/* three more enemies come when the first three are dead */
static void taskAddEm() {
    while (!g_SceAt.isHit(AT_ADD_EM, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    {
        cEmWrap ems[] = {1, 2, 3};
        int num = 0;
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            if (ems[i].isDead()) {
                num++;
            }
        }
        if (num < 3) {
            Sce()->exit();
        }
    }
    cEmWrap ems[] = {4, 5, 6};
    cVec pos(25.38f, -15.7f, -104.68f);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
        g_EmSet.setEm(ems[i].m_No);
        ems[i].setSuspend(false);
        ems[i].setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    }
    Sce()->setCam("A05");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->exit();
}

static void taskCam() {
    while (!g_SceAt.isHit(AT_CAM, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A03");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_RoomSave.onFlag(ROOM_FLAG_CAM);
    Sce()->exit();
}

/* the burning arm was turned to the other side: the way opens */
static void taskOpen() {
    while (1) {
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_ARM_FIRE) || getArmState() != cOl2b::STATE_CLOSE) {
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    setArm(ARM_INIT);
    Sce()->sleep(20);
    SetEffect(eEffDataType_Room, eEffId_2, 0, 0, -1, EFF_OWNER_SAME);
    Snd.SeCall(SE_BLK_ROOM, SE_ARM, -1, -1, 0, 0);
    Sce()->sleep(130);
    displayScrollLayer(LAYER_10, true);
    setAlphaScrollLayer(LAYER_10, 0.0f);
    f32 alpha = 0.0f;
    do {
        alpha += 0.01f;
        setAlphaScrollLayer(LAYER_10, alpha);
        Sce()->sleep(1);
    } while (alpha < 1.0f);
    setAlphaScrollLayer(LAYER_10, 1.0f);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    setArm(ARM_FIRE_END);
    g_RoomSave.onFlag(ROOM_FLAG_OPEN);
    cVec pos(0.46f, -7.73f, -107.01f);
    cVec ang(0.0f, 3.11f, 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    Sce()->sleep(1);
    r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    g_CollScr.SetCollEnable("EX_FLR01", true);
    g_CollScr.SetCollEnable("EX_WAL01", true);
    g_CollScr.SetCollEnable("ST_WAL01", false);
    Sce()->taskExec(taskLastEm, -1);
    Sce()->exit();
}

inline bool isArmState(int state) { return getArmState() == state; }

/* each lever turns the arm to its side and lets the other one go back */
static void taskLever() {
    while (1) {
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_FIRE) && isFireStart()) {
            bitOn(Sys.m_RoomWorkFlag, BIT_FIRE);
            Sce()->waitEventStartOk();
            showArm(ARM_CAM_FIRE);
        }
        if (isArmActive()) {
            r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            Sce()->sleep(1);
            continue;
        }
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_ARM_OPEN)) {
            r6xx_setLever("Lever01", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        }
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_ARM_CLOSE)) {
            r6xx_setLever("Lever02", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        }
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_ARM_OPEN) && !isArmState(cOl2b::STATE_OPEN) && r6xx_isOpenLever("Lever01")) {
            bitOn(Sys.m_RoomWorkFlag, BIT_ARM_OPEN);
            r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever02", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever02", R6XX_OBJ_CLOSE, R6XX_ROT_NONE, R6XX_ROT_NONE);
            Sce()->waitEventStartOk();
            setArm(ARM_OPEN);
            showArm(ARM_CAM_OPEN);
            bitOff(Sys.m_RoomWorkFlag, BIT_ARM_CLOSE);
            Sce()->sleep(30);
            continue;
        }
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_ARM_CLOSE) && !isArmState(cOl2b::STATE_CLOSE) && r6xx_isOpenLever("Lever02")) {
            bitOn(Sys.m_RoomWorkFlag, BIT_ARM_CLOSE);
            r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever01", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever01", R6XX_OBJ_CLOSE, R6XX_ROT_NONE, R6XX_ROT_NONE);
            Sce()->waitEventStartOk();
            setArm(ARM_CLOSE);
            showArm(ARM_CAM_CLOSE);
            bitOff(Sys.m_RoomWorkFlag, BIT_ARM_OPEN);
            Sce()->sleep(30);
            continue;
        }
        if (bitCk(&Sys.m_RoomWorkFlag, BIT_ARM_FIRE) && getArmState() == cOl2b::STATE_CLOSE) {
            break;
        }
        if (g_RoomSave.ckFlag(ROOM_FLAG_OPEN)) {
            break;
        }
        Sce()->sleep(1);
    }
    r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    Sce()->exit();
}

static void setArm(int mode) {
    cOl2b *pArm = (cOl2b *)objbaseArray.SearchOM("arm");
    if (pArm) {
        switch (mode) {
        case ARM_INIT:
            g_CollScr.SetCollEnable("EX_WAL02", true);
            pArm->setInit();
            break;
        case ARM_INIT_FIX:
            g_CollScr.SetCollEnable("EX_WAL02", true);
            pArm->setInitFix();
            break;
        case ARM_OPEN:
            g_CollScr.SetCollEnable("EX_WAL02", true);
            pArm->setOpen();
            break;
        case ARM_OPEN_FIX:
            g_CollScr.SetCollEnable("EX_WAL02", true);
            pArm->setOpenFix();
            break;
        case ARM_CLOSE:
            g_CollScr.SetCollEnable("EX_WAL02", false);
            pArm->setClose();
            break;
        case ARM_CLOSE_FIX:
            g_CollScr.SetCollEnable("EX_WAL02", false);
            pArm->setCloseFix();
            break;
        case ARM_FIRE:
            pArm->setFire();
            break;
        case ARM_FIRE_END:
            pArm->clearFire();
            break;
        }
    }
}

static int getArmState() {
    cOl2b *pArm = (cOl2b *)objbaseArray.SearchOM("arm");
    if (!pArm) {
        return cOl2b::STATE_OPEN;
    }
    return pArm->getState();
}

static int isArmActive() {
    cOl2b *pArm = (cOl2b *)objbaseArray.SearchOM("arm");
    if (!pArm) {
        return 0;
    }
    return pArm->isActive();
}

static int isFire() {
    cOl2c *pLighter = (cOl2c *)objbaseArray.SearchOM("Zippo");
    if (!pLighter) {
        return 0;
    }
    return pLighter->isFire();
}

static int isFireStart() {
    cOl2c *pLighter = (cOl2c *)objbaseArray.SearchOM("Zippo");
    if (!pLighter) {
        return 0;
    }
    return pLighter->isFireStart();
}

/* the camera on the arm for a time */
static void showArm(int no) {
    const char *cam[] = {"A07", "A07", "A07", "A04", "A04", "A04"};
    int time[] = {90, 90, 90, 90, 30, 20};
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam(cam[no]);
    for (int i = 1; i < time[no]; i++) {
        Sce()->sleep(1);
    }
    Sce()->endSoftEvent();
}
