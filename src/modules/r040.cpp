#include <new>

#include "CasinoWork.h"
#include "ColiseumBattle.h"
#include "PetitDevilId.h"
#include "Sys.h"
#include "bit.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "memory.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cOl40.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cSnd.h"
#include "classFADE.h"
#include "dbObj.h"
#include "espSys.h"
#include "objId.h"
#include "pad.h"
#include "stageData.h"
#include "types.h"
#include "vec.h"

/* The extra game with the small devils, and one of the rooms for the battles of the arena. The player comes here from
   a door in one of nine rooms and has a time to beat what is there: enemies, or a carriage. */
class cR040 {
public:
    cOl40 *m_pCarriage;      /* 0x0000 only in three of the stages */
    f32 m_Time;              /* 0x0004 what is left */
    bool m_IsWin;            /* 0x0008 */
    int field_0x0c;          /* 0x000C */
    int m_NextEm;            /* 0x0010 the enemy that comes next beside the carriage */
    u8 m_Step;               /* 0x0014 which group of enemies is there: even while it comes, odd while it fights */
    u8 field_0x15;           /* 0x0015 */
    u8 field_0x16;           /* 0x0016 */
    u8 m_EmEnd;              /* 0x0017 behind the last of the enemies that come beside the carriage */
    PetitDevilId m_Id;       /* 0x0020 */
    ColiseumBattle m_Battle; /* 0x0F00 */
    /* size 0x1BE0 */
};

/* the stages, each with a door of its own */
enum {
    STAGE_NONE = -1,
    STAGE_R105,
    STAGE_R102,
    STAGE_R204,
    STAGE_R300,
    STAGE_R404,
    STAGE_R503,
    STAGE_R607,
    STAGE_R701,
    STAGE_R802,
    STAGE_NUM
};

enum {
    EM_SET_COLISEUM = 8,   /* the sets of enemies for the arena stand behind this one */
    SAVE_BIT_CLEAR = 17,   /* CORE_SAVE::m_Flag, counted from the top: the player has won stage 0; the others follow */
    SAVE_BIT_NUM = 64,
    PRIZE_STEP = 100,      /* so much goes over to the gold of the player in a frame */
    LEVEL_NUM = 6          /* what cCoreSave::getGameLevel gives */
};

/* bits of KEY_INFO::m_Push */
enum {
    KEY_NEXT = 0x30000000 /* on with the rules or the prize */
};

static cR040 *pRoom;
inline cR040 *&Room() { return pRoom; }
static int stageNo;
inline int &Stage() { return stageNo; }

static void taskStart();
static void taskBattle();
static void taskResult();
static void taskStage0();
static void taskStage1();
static void taskStage2();
static void taskStage3();
static void taskStage4();
static void taskStage5();
static void taskStage6();
static void taskStage7();
static void taskStage8();
static int isLost();
static int isWon();
static int isCarriageBroken();
static int getEmNum();
static int getKindEmNum(int kind);
static int getEmNum(cEmWrap **ems, int num);
static int getPrize();
static void setEm(cEmWrap **ems, const int *no, int num);
static void taskId();
static void taskRule();
static void taskColiseum();

/* how much of a frame goes by, 1: as usual */
static f32 getFrameRate() {
    return g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
}

void R040PreInit() {
    u32 set = 0;
    u16 backRoom = Sce()->m_BackRoomNo;
    u8 type = 0;

    Stage() = STAGE_NONE;
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
        COLISEUM_ENTRY entry = g_CasinoWork.getEntry();
        set = entry.m_No + EM_SET_COLISEUM;
        type = entry.m_LevelStage;
    } else {
        switch (backRoom) {
        case 0x105:
            Stage() = STAGE_R105;
            set = 1;
            type = 1;
            break;
        case 0x102:
            Stage() = STAGE_R102;
            type = 1;
            break;
        case 0x204:
            Stage() = STAGE_R204;
            set = 2;
            type = 2;
            break;
        case 0x300:
            Stage() = STAGE_R300;
            set = 3;
            type = 3;
            break;
        case 0x404:
            Stage() = STAGE_R404;
            set = 4;
            type = 4;
            break;
        case 0x503:
            Stage() = STAGE_R503;
            set = 5;
            type = 5;
            break;
        case 0x607:
            Stage() = STAGE_R607;
            set = 6;
            type = 6;
            break;
        case 0x701:
            Stage() = STAGE_R701;
            set = 7;
            type = 7;
            break;
        case 0x802:
            Stage() = STAGE_R802;
            set = 8;
            type = 8;
            break;
        }
    }
    if (set) {
        g_EmManage.m_LevelStage = type;
        g_EmSet.rewriteDataSet(SearchData(Sys.m_pRoomData, "EMS", set));
    }
}

void R040Init() {
    Room() = new cR040;
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM)) {
        Room()->m_Step = 0;
        Room()->field_0x15 = 0;
        Room()->field_0x16 = 0;
        Room()->m_EmEnd = 0;
        Room()->m_IsWin = false;
        Room()->m_pCarriage = 0;
        if (Stage() == STAGE_R102 || Stage() == STAGE_R404 || Stage() == STAGE_R701) {
            g_DataManager.loadWait(OBJ_ID_OL40, RoomHeap, true);
            Room()->m_pCarriage = (cOl40 *)CreateObj(OBJ_ID_OL40, OBJ_ID_NONE);
            if (Room()->m_pCarriage) {
                Room()->m_pCarriage->Initialize();
                Room()->m_pCarriage->setPos(cVec(0.0f, 1.6f, 0.0f));
                Room()->m_pCarriage->setRot(cVec(0.0f, PI, 0.0f));
            }
        }
        switch (Stage()) {
        case STAGE_R102:
            if (Room()->m_pCarriage) {
                Room()->m_pCarriage->setVitalMax(195);
            }
            break;
        case STAGE_R404:
            if (Room()->m_pCarriage) {
                Room()->m_pCarriage->setVitalMax(390);
            }
            break;
        case STAGE_R701:
            if (Room()->m_pCarriage) {
                Room()->m_pCarriage->setVitalMax(585);
            }
            break;
        }
        if (Room()->m_Id.Initialize()) {
            Sce()->taskExec(taskId, -1);
        }
        u32 bgm = 2;
        switch (Stage()) {
        case STAGE_R105:
            Room()->m_Time = 3600.0f;
            bgm = 2;
            break;
        case STAGE_R102:
            Room()->m_Time = 1800.0f;
            bgm = 2;
            break;
        case STAGE_R204:
            Room()->m_Time = 3600.0f;
            bgm = 3;
            break;
        case STAGE_R300:
            Room()->m_Time = 3600.0f;
            bgm = 4;
            break;
        case STAGE_R404:
            Room()->m_Time = 3600.0f;
            bgm = 5;
            break;
        case STAGE_R503:
            Room()->m_Time = 4500.0f;
            bgm = 6;
            break;
        case STAGE_R607:
            Room()->m_Time = 4950.0f;
            bgm = 7;
            break;
        case STAGE_R701:
            Room()->m_Time = 3600.0f;
            bgm = 8;
            break;
        case STAGE_R802:
            Room()->m_Time = 4500.0f;
            bgm = 9;
            break;
        }
        Room()->m_Id.SetTime(true, Room()->m_Time, true);
        SetBgmTbl(Sys.m_RoomNo, (eBgmReqNo)bgm, BGM_STATE_0);
        Sce()->m_IsKeepState = 0;
        Sce()->taskExec(taskStart, -1);
        KeyStop();
    } else {
        getCockpit()->m_MiddleBoss.roomInit();
        getCockpit()->m_BossBar.roomInit();
        g_EmManage.m_IsNoAttack = 1;
        Room()->m_Battle.PlCtrlOff(true);
        g_EmManage.m_IsNoAttack = 1;
        Sce()->taskExec(taskColiseum, -1);
    }
}

void R040Move() {
}

/* the rules, then the word for the start */
static void taskStart() {
    Sce()->taskExec(taskRule, -1);
    while (!flagTest(Room()->m_Id.m_Flag, 0)) {
        Sce()->sleep(1);
    }
    Sce()->sleep(15);
    Room()->m_Id.SetFight();
    while (bitTest(Room()->m_Id.m_Flag, PetitDevilId::BIT_FIGHT)) {
        Sce()->sleep(1);
    }
    bitOff(Sys.m_StopFlag, cSys::STOP_KEY);
    Sce()->taskExec(taskBattle, -1);
    Sce()->exit();
}

static void taskBattle() {
    bitOff(Sys.m_RoomWorkFlag, 31);
    switch (Stage()) {
    case STAGE_R105:
        Sce()->taskExec(taskStage0, -1);
        break;
    case STAGE_R102:
        Sce()->taskExec(taskStage1, -1);
        break;
    case STAGE_R204:
        Sce()->taskExec(taskStage2, -1);
        break;
    case STAGE_R300:
        Sce()->taskExec(taskStage3, -1);
        break;
    case STAGE_R404:
        Sce()->taskExec(taskStage4, -1);
        break;
    case STAGE_R503:
        Sce()->taskExec(taskStage5, -1);
        break;
    case STAGE_R607:
        Sce()->taskExec(taskStage6, -1);
        break;
    case STAGE_R701:
        Sce()->taskExec(taskStage7, -1);
        break;
    case STAGE_R802:
        Sce()->taskExec(taskStage8, -1);
        break;
    }
    while (1) {
        Room()->m_Time -= getFrameRate();
        Room()->m_Id.SetTime(true, Room()->m_Time, true);
        if (isWon()) {
            Room()->m_IsWin = true;
            break;
        }
        if (isLost()) {
            Room()->m_IsWin = false;
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->taskExec(taskResult, -1);
    Sce()->exit();
}

/* the word for the end and the prize, then back to the room with the door */
static void taskResult() {
    if (Sce()->m_IsExtraGame) {
        Getplayer()->m_MutekiTime = 60.0f;
        KeyStop();
        g_EmManage.m_IsNoAttack = 1;
    }
    if (Room()->m_IsWin) {
        u32 unit = PRIZE_STEP;
        Room()->m_Id.SetYouWin(true);
        Sce()->sleep(60);
        Room()->m_Id.SetYouWin(false);
        Sce()->sleep(15);
        u32 prize = getPrize();
        u32 num = prize / unit;
        Room()->m_Id.PrizeDisp(true, prize);
        Sce()->sleep(60);
        while (1) {
            if (num == 0 || (Sys.m_Key.m_Push & KEY_NEXT)) {
                Room()->m_Id.PrizeDisp(true, 0);
                CoreSave.setGold(CoreSave.getGold() + num * unit);
                break;
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_COUNT, -1, -1, 0, 0);
            prize -= PRIZE_STEP;
            num--;
            Room()->m_Id.PrizeDisp(true, prize);
            CoreSave.setGold(CoreSave.getGold() + PRIZE_STEP);
            Sce()->sleep(1);
        }
        Sce()->sleep(30);
        Room()->m_Id.PrizeDisp(false, 0);
        Sce()->sleep(30);
        int no = Stage() + SAVE_BIT_CLEAR;
        if (no < SAVE_BIT_NUM) {
            bitOnTop(&CoreSave.m_pSave->m_Flag, no);
        }
    } else {
        Room()->m_Id.SetTimeUp();
        Sce()->sleep(60);
    }
    Sce()->m_IsKeepState = Room()->m_IsWin;
    if (Sce()->m_IsExtraGame) {
        Sce()->endExtraGame();
    } else {
        while (1) {
            Sce()->debugPrint("ExtraGame  End");
            Sce()->sleep(1);
        }
    }
    Sce()->exit();
}

static void taskStage0() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap em3(3);
    cEmWrap em4(4);
    cEmWrap em5(5);
    cEmWrap em6(6);
    cEmWrap *pEms0[] = { &em0, &em1, &em2 };
    cEmWrap *pEms1[] = { &em3, &em4, &em5 };
    cEmWrap *pLast = &em6;
    int no0[] = { 0, 1, 2 };
    int no1[] = { 3, 4, 5 };
    int lastNo = 6;

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms0, no0, 3);
            Room()->m_Step++;
            break;
        case 1:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        case 2:
            setEm(pEms1, no1, 3);
            Room()->m_Step++;
            break;
        case 3:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        case 4:
            setEm(&pLast, &lastNo, 1);
            Room()->m_Step++;
            break;
        case 5:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        }
        Sce()->sleep(1);
    }
}

/* only the carriage */
static void taskStage1() {
    while (1) {
        Sce()->sleep(1);
    }
}

static void taskStage2() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em4(4);
    cEmWrap em2(2);
    cEmWrap em3(3);
    cEmWrap em5(5);
    cEmWrap *pEms0[] = { &em0, &em1, &em4 };
    cEmWrap *pEms1[] = { &em2, &em3, &em5 };
    int no0[] = { 0, 1, 4 };
    int no1[] = { 2, 3, 5 };

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms0, no0, 3);
            Room()->m_Step++;
            break;
        case 1:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        case 2:
            setEm(pEms1, no1, 3);
            Room()->m_Step++;
            break;
        case 3:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        }
        Sce()->sleep(1);
    }
}

static void taskStage3() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap em3(3);
    cEmWrap em4(4);
    cEmWrap em5(5);
    cEmWrap em7(7);
    cEmWrap *pEms0[] = { &em0, &em1, &em2 };
    cEmWrap *pEms1[] = { &em3, &em4, &em5 };
    cEmWrap *pLast = &em7;
    int no0[] = { 0, 1, 2 };
    int no1[] = { 3, 4, 5 };
    int lastNo = 7;

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms0, no0, 3);
            Room()->m_Step++;
            break;
        case 1:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        case 2:
            setEm(pEms1, no1, 3);
            Room()->m_Step++;
            break;
        case 3:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        case 4:
            setEm(&pLast, &lastNo, 1);
            Room()->m_Step++;
            break;
        case 5:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        }
        Sce()->sleep(1);
    }
}

/* the carriage with four enemies */
static void taskStage4() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap em3(3);
    cEmWrap *pEms[] = { &em0, &em1, &em2, &em3 };
    int no[] = { 0, 1, 2, 3 };

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms, no, 4);
            Room()->m_Step++;
            break;
        case 1:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        }
        Sce()->sleep(1);
    }
}

static void taskStage5() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em4(4);
    cEmWrap em5(5);
    cEmWrap em6(6);
    cEmWrap em7(7);
    cEmWrap em2(2);
    cEmWrap em8(8);
    cEmWrap *pEms[] = { &em0, &em1, &em4, &em5, &em6, &em7, &em2, &em8 };
    int no[] = { 0, 1, 4, 5, 6, 7, 2, 3 };

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms, no, 8);
            Room()->m_Step++;
            break;
        case 1:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        }
        Sce()->sleep(1);
    }
}

static void taskStage6() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap *pEms0[] = { &em1 };
    int no0[] = { 1 };
    cEmWrap *pEms1[] = { &em0 };
    int no1[] = { 0 };

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms0, no0, 1);
            Room()->m_Step++;
            break;
        case 1:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        case 2: {
            setEm(pEms1, no1, 1);
            cEm00 *pEm = g_EmManage.GetEm(pEms1[0]->m_No);
            if (pEm) {
                pEm->setNoLost();
            }
            Room()->m_Step++;
            break;
        }
        case 3:
            if (getEmNum(pEms1, 1) == 0) {
                Room()->m_Step++;
            }
            break;
        case 4:
            if (getKindEmNum(OBJ_ID_EM09)) {
                Room()->m_Step++;
            }
            break;
        case 5:
            if (getEmNum() == 0) {
                Room()->m_Step++;
            }
            break;
        }
        Sce()->sleep(1);
    }
}

/* the carriage; when the two enemies are beaten the next ones come one by one */
static void taskStage7() {
    f32 wait = 0.0f;
    Room()->m_NextEm = 10;
    Room()->m_EmEnd = 12;
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap *pEms[] = { &em0, &em1 };
    int no[] = { 0, 1 };
    cVec pos;

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms, no, 2);
            Room()->m_Step++;
            break;
        case 1:
            if (getKindEmNum(OBJ_ID_EM26) == 0 && wait <= 0.0f) {
                wait = 0.0f;
                if (Room()->m_NextEm < Room()->m_EmEnd) {
                    pos = g_EmSet.getSetDataPos(Room()->m_NextEm);
                    SetEffectPos(eEffDataType_Room, eEffId_1, 0, pos, 1.0f, -1);
                    while (1) {
                        wait += g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
                        if (wait >= 30.0f) {
                            break;
                        }
                        Sce()->sleep(1);
                    }
                    wait = 300.0f;
                    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GROUP, -1, -1, 0, 0);
                    cEmWrap em(Room()->m_NextEm);
                    g_EmSet.setEm(em.m_No);
                    em.setAlphaMode(false);
                    em.StartAction();
                    Room()->m_NextEm++;
                }
            } else if (getKindEmNum(OBJ_ID_EM26) == 0) {
                wait -= getFrameRate();
            }
            break;
        }
        Sce()->sleep(1);
    }
}

static void taskStage8() {
    cEmWrap em(0);
    cEmWrap *pEms[] = { &em };
    int no[] = { 0 };

    while (1) {
        switch (Room()->m_Step) {
        case 0:
            setEm(pEms, no, 1);
            Room()->m_Step++;
            break;
        case 1:
            if (em.isDead() || em.GetVital() <= 0) {
                Room()->m_Step++;
            }
            break;
        }
        Sce()->sleep(1);
    }
}

/* the time is over or the player is beaten */
static int isLost() {
    if (Room()->m_Time <= 0.0f) {
        return 1;
    }
    return Getplayer()->m_Hp == 0;
}

static int isWon() {
    switch (Stage()) {
    case STAGE_R105:
    case STAGE_R300:
        if (Room()->m_Step >= 6) {
            return 1;
        }
        break;
    case STAGE_R204:
        if (Room()->m_Step >= 4) {
            return 1;
        }
        break;
    case STAGE_R503:
        if (Room()->m_Step >= 2) {
            return 1;
        }
        break;
    case STAGE_R607:
        if (Room()->m_Step >= 6) {
            return 1;
        }
        break;
    case STAGE_R102:
    case STAGE_R404:
    case STAGE_R701:
        if (isCarriageBroken()) {
            return 1;
        }
        break;
    case STAGE_R802:
        if (Room()->m_Step >= 2) {
            return 1;
        }
        break;
    }
    return 0;
}

static int isCarriageBroken() {
    if (Room()->m_pCarriage && !Room()->m_pCarriage->isDead()) {
        return 0;
    }
    return 1;
}

/* how many enemies live, without the devils */
static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->m_Hp > 0 && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

/* how many enemies of one kind live */
static int getKindEmNum(int kind) {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && pEm->checkDeadFlag() != true && pEm->m_Hp > 0 && pEm->m_EmKind == kind) {
            num++;
        }
    }
    return num;
}

/* how many of these enemies live */
static int getEmNum(cEmWrap **ems, int num) {
    int alive = 0;

    for (int i = 0; i < num; i++) {
        if (!ems[i]->isDead() || ems[i]->GetVital() > 0) {
            alive++;
        }
    }
    return alive;
}

static int getPrize() {
    if (Stage() == STAGE_NONE) {
        return 0;
    }
    int prize[STAGE_NUM][LEVEL_NUM] = {
        { 0, 5000, 7500, 10000, 10000, 20000 },
        { 0, 5000, 5000, 5000, 5000, 5000 },
        { 0, 5000, 7500, 10000, 10000, 20000 },
        { 0, 7500, 10000, 15000, 15000, 30000 },
        { 0, 5000, 7500, 10000, 10000, 15000 },
        { 0, 5000, 7500, 10000, 10000, 15000 },
        { 0, 7500, 10000, 15000, 15000, 30000 },
        { 0, 7500, 10000, 15000, 15000, 30000 },
        { 0, 10000, 15000, 20000, 20000, 40000 }
    };
    return prize[Stage()][CoreSave.getGameLevel()];
}

/* lets a group of enemies come: first the light where they will stand, half a second later they are there */
static void setEm(cEmWrap **ems, const int *no, int num) {
    cVec pos;
    int i;

    for (i = 0; i < num; i++) {
        pos = g_EmSet.getSetDataPos(no[i]);
        SetEffectPos(eEffDataType_Room, eEffId_1, 0, pos, 1.0f, -1);
    }
    f32 timer = 0.0f;
    while (1) {
        timer += g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        if (timer >= 30.0f) {
            break;
        }
        Sce()->sleep(1);
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GROUP, -1, -1, 0, 0);
    for (i = 0; i < num; i++) {
        g_EmSet.setEm(ems[i]->m_No);
        ems[i]->setAlphaMode(false);
        ems[i]->StartAction();
    }
}

static void taskId() {
    while (1) {
        Room()->m_Id.Move();
        Room()->m_Id.Trans();
        Sce()->sleep(1);
    }
}

static void taskRule() {
    COL off;
    COL on;
    off.rgba = 0x808080;
    on.rgba = 0x60808080;
    Room()->m_Id.SetFade(true, off, on, 15);
    Sce()->sleep(15);
    u8 no;
    switch (Stage()) {
    case STAGE_R102:
    case STAGE_R404:
    case STAGE_R701:
        no = 1;
        break;
    case STAGE_R105:
    case STAGE_R204:
    case STAGE_R300:
    case STAGE_R503:
    case STAGE_R607:
    case STAGE_R802:
    default:
        no = 0;
        break;
    }
    Room()->m_Id.SetWinCondition(true, no);
    Sce()->sleep(10);
    while (!(Sys.m_Key.m_Push & KEY_NEXT)) {
        Sce()->sleep(1);
    }
    Sce()->sleep(5);
    Room()->m_Id.SetWinCondition(false, 0);
    Room()->m_Id.SetFade(true, on, off, 15);
    Sce()->sleep(15);
    bitOn(Room()->m_Id.m_Flag, 0);
    Sce()->exit();
}

static void taskColiseum() {
    Room()->m_Battle.Initialize();
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 1);
    while (1) {
        Room()->m_Battle.Main();
        Sce()->sleep(1);
    }
}
