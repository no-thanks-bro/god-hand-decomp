#include <new>

#include "bit.h"
#include "cCoreSave.h"
#include "cDoor.h"
#include "cDvd.h"
#include "cEvent.h"
#include "cGame.h"
#include "cIDBase.h"
#include "cIDManager.h"
#include "cRoomSave.h"
#include "cSaveLoad.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cWorldTime.h"
#include "classFADE.h"
#include "memory.h"
#include "objId.h"
#include "pad.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_RANK_BONUS = 0x1000
};

/* The result of a stage: the time, the continues, the dead and the level of the enemies give gold.
   Then the scene between two stages, or the map for the way to the next one. */
class cR021 {
public:
    /* m_State; the first ones stand in the order in which the parts come in */
    enum {
        STATE_INIT = 0,
        STATE_CLEAR_TIME = 1,
        STATE_CONTINUE = 2,
        STATE_DEAD_MAN = 3,
        STATE_EM_LV = 4,
        STATE_GOLD = 5,
        STATE_GOLD_END = 6,
        STATE_FADE_OUT = 7,
        STATE_EVENT = 8, /* to the scene that ends the stage */
        STATE_MAP = 9,   /* here the room begins when the scene is over */
        STATE_MAP_WAIT = 10,
        STATE_JUMP = 11
    };
    /* m_Step of the parts */
    enum {
        STEP_START = 0,
        STEP_IN = 1, /* the line comes in from the right */
        STEP_COUNT = 2,
        STEP_GET_WAIT = 2, /* move_Get: until the button is pressed */
        STEP_COUNT_GOLD = 3,
        STEP_GET_END = 3,
        STEP_END = 4
    };
    enum { /* m_Step of move_Result_Out */
        OUT_MOVE,
        OUT_WAIT,
        OUT_END
    };
    enum { /* m_Step of move_Save */
        SAVE_OPEN,
        SAVE_WAIT
    };
    /* places in m_pWork */
    enum {
        WORK_ALL = 0,
        WORK_TIME = 1, /* the lines */
        WORK_CONTINUE = 2,
        WORK_DEAD_MAN = 3,
        WORK_EM_LV = 4,
        WORK_GOLD = 5,
        WORK_GET = 6,
        WORK_TIME_GOLD = 7, /* the numbers in them */
        WORK_SECOND = 8,
        WORK_MINUTE = 9,
        WORK_HOUR = 10,
        WORK_CONTINUE_GOLD = 11,
        WORK_CONTINUE_NUM = 12,
        WORK_DEAD_MAN_GOLD = 13,
        WORK_DEAD_MAN_NUM = 14,
        WORK_GOLD_NUM = 15,
        WORK_EM_NUM = 16, /* enemies of each level */
        WORK_EM_GOLD = 20,
        WORK_GET_MESS = 23,
        WORK_EM_RATE = 25, /* gold for one enemy of each level */
        WORK_GOLD_ALL = 29,
        WORK_DIFFICULTY = 30, /* GUESS: some of them are dark, by the difficulty */
        WORK_NUM = 34
    };

    void Init();
    void move();
    void tranc();
    void Fin();
    void move_Gold();
    void move_ClearTime();
    void move_EM_LV();
    void move_Result_Out();
    void move_Continue();
    void move_Dead_man();
    void move_Get();
    void setRoomJump();
    void setEventJump();
    void setInnEventJump();
    int CuntGold(int *pGold, int goal); /* 1: it has reached the goal */
    int move_Save();                    /* 1: over */

    s16 m_State;                /* 0x000 */
    s16 m_Step;                 /* 0x002 */
    s16 m_Count;                /* 0x004 GUESS: the name; nothing reads it */
    cIDBase m_Id;               /* 0x010 */
    cIDWork *m_pWork[WORK_NUM]; /* 0x060 */
    int m_Gold;                 /* 0x0E8 the sum */
    int m_TimeGold;             /* 0x0EC */
    int m_DeadManGold;          /* 0x0F0 is taken away */
    int m_ContinueGold;         /* 0x0F4 */
    int m_EmGold;               /* 0x0F8 */
    cVec field_0x100;           /* 0x100 */
    cVec field_0x110;           /* 0x110 */
    u8 field_0x120[8];          /* 0x120 */
    u16 m_NextRoomNo;           /* 0x128 */
    u16 m_GoldRate;             /* 0x12A 2 when the game was won before */
    cRoomJump m_Jump;           /* 0x12C */
};

/* gold for what the player did in a stage */
struct STAGE_GOLD {
    enum {
        TIME_NUM = 4,
        CONTINUE_NUM = 5
    };

    struct {
        s16 minute; /* 0x0 under this time */
        int gold;   /* 0x4 */
    } m_Time[TIME_NUM]; /* 0x00 */
    struct {
        s16 num;     /* 0x0 not more than so many */
        int gold;    /* 0x4 */
    } m_Continue[CONTINUE_NUM]; /* 0x20 */
    s16 m_EmRate[4]; /* 0x48 GUESS */
    s16 m_DeadMan;   /* 0x50 for each one that died */
};

enum {
    ID_DATA_CLEAR = 16, /* the file of the screen, an eIdData */
    BIT_EVENT_END = 18, /* bit of Sys.m_Flag5e4: the scene that ends the stage was shown */
    ROOM_EVENT = 2,     /* where the scene is played */
    ROOM_LAST = 0x806
};

enum {
    SE_NO_LINE = 0x161 /* a line comes in */
};

f32 GENE_Pos_Data[10] = { -1.0f, 0.0f, 1.4f, 3.0f, 6.0f, 8.0f, 9.9f, 11.1f, 14.0f, 15.0f };

/* two lines and how their points move */
cVec DrawLinePosData1[16] = {
    cVec(256.0f, 304.0f, 0.0f),
    cVec(199.0f, 240.0f, 0.0f),
    cVec(116.0f, 178.0f, 0.0f),
    cVec(133.0f, 105.0f, 0.0f),
    cVec(168.0f, 121.0f, 0.0f),
    cVec(187.0f, 172.0f, 0.0f),
    cVec(235.0f, 138.0f, 0.0f),
    cVec(279.0f, 160.0f, 0.0f),
    cVec(310.0f, 204.0f, 0.0f),
    cVec(335.0f, 185.0f, 0.0f),
    cVec(312.0f, 151.0f, 0.0f),
    cVec(325.0f, 97.0f, 0.0f),
    cVec(358.0f, 93.0f, 0.0f),
    cVec(376.0f, 128.0f, 0.0f),
    cVec(404.0f, 106.0f, 0.0f),
    cVec(454.0f, 57.0f, 0.0f)
};
cVec DrawLineVecData1[16] = {
    cVec(-180.0f, 38.0f, 0.0f),
    cVec(2.0f, -82.0f, 0.0f),
    cVec(-63.0f, -43.0f, 0.0f),
    cVec(63.0f, -55.0f, 0.0f),
    cVec(-8.0f, 32.0f, 0.0f),
    cVec(91.0f, 16.0f, 0.0f),
    cVec(35.0f, -71.0f, 0.0f),
    cVec(0.0f, 44.0f, 0.0f),
    cVec(55.0f, -15.0f, 0.0f),
    cVec(3.0f, -21.0f, 0.0f),
    cVec(-64.0f, -46.0f, 0.0f),
    cVec(11.0f, -8.0f, 0.0f),
    cVec(10.0f, 35.0f, 0.0f),
    cVec(13.0f, 1.0f, 0.0f),
    cVec(44.0f, -97.0f, 0.0f),
    cVec(11.0f, -26.0f, 0.0f)
};
cVec DrawLinePosData2[2] = {
    cVec(102.0f, 276.0f, 0.0f),
    cVec(171.0f, 213.0f, 0.0f)
};
cVec DrawLineVecData2[2] = {
    cVec(-21.0f, -16.0f, 0.0f),
    cVec(7.0f, -48.0f, 0.0f)
};

struct MOVE_LINE {
    MOVE_LINE() {
        field_0x0 = 0;
        field_0x4 = 0;
        field_0x8 = 0;
    }

    int field_0x0;
    int field_0x4;
    int field_0x8;
};
MOVE_LINE Move_Line;

static cR021 *pRoom;

/* to the next step of a part. GUESS: the name */
inline void nextStep(s16 &step) { step++; }

s16 TestNo;

const STAGE_GOLD StageGold[GAME_STAGE_NUM + 1] = {
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 },
    { { { 30, 10000 }, { 60, 5000 }, { 90, 3000 }, { -1, 0 } },
      { { 0, 50000 }, { 3, 30000 }, { 9, 10000 }, { 15, 5000 }, { 16, 0 } },
      { 2, 3, 4, 8 },
      3000 }
};

void R021Fin();

void R021Init() {
    pRoom = new cR021;
    pRoom->Init();
    Sce()->SetRoomExitFunc((void *)R021Fin, 0);
    bitOn(Sys.m_StopFlag, cSys::STOP_EM);
    bitOn(Sys.m_StopFlag, cSys::STOP_PL);
    bitOn(Sys.m_StopFlag, cSys::STOP_OM);
    bitOn(Sys.m_StopFlag, cSys::STOP_EFFECT);
    bitOn(Sys.m_StopFlag, cSys::STOP_SCROLL);
    bitOn(Sys.m_StopFlag, cSys::STOP_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL01);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    if (bitCk(Sys.m_Flag5e4, BIT_EVENT_END)) {
        pRoom->m_State = cR021::STATE_MAP;
        pRoom->m_Step = cR021::STEP_START;
        pRoom->m_Count = 0;
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 0);
    }
    TestNo = 0;
    bitOn(Sys.m_Flag5e4, BIT_EVENT_END);
}

void R021Move() {
    pRoom->move();
    pRoom->tranc();
}

void R021Fin() {
    bitOff(Sys.m_StopFlag, cSys::STOP_EM);
    bitOff(Sys.m_StopFlag, cSys::STOP_PL);
    bitOff(Sys.m_StopFlag, cSys::STOP_OM);
    bitOff(Sys.m_StopFlag, cSys::STOP_EFFECT);
    bitOff(Sys.m_StopFlag, cSys::STOP_SCROLL);
    bitOff(Sys.m_StopFlag, cSys::STOP_COCKPIT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_PL01);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    pRoom->Fin();
    CoreSave.stageInit();
    RoomSave().systemInit();
}

void cR021::Init() {
    if (!bitCk(Sys.m_Flag5e4, BIT_EVENT_END)) {
        char path[64];
        void *pData;

        IDManager->getLocalFileName(path, "idGameClear", -1);
        Dvd.CheckWait(Dvd.ReadAlloc(path, &pData, RoomHeap, DVD_ID_NONE, 0, 0, 0));
        IDSys->pManager->setIDData((eIdData)ID_DATA_CLEAR, (u32 *)pData);
        m_Id.initialize((eIdData)ID_DATA_CLEAR, ID_NO_NONE);
        m_Id.restartAnim();
        for (u16 i = 0; i < WORK_NUM; i++) {
            m_pWork[i] = m_Id.getIDWork(i);
        }
        m_pWork[WORK_TIME]->m_X = 532.0f;
        m_pWork[WORK_CONTINUE]->m_X = 532.0f;
        m_pWork[WORK_DEAD_MAN]->m_X = 532.0f;
        m_pWork[WORK_GOLD]->m_X = 532.0f;
        m_pWork[WORK_EM_LV]->m_X = 532.0f;
        m_pWork[WORK_GET]->m_X = 532.0f;
        if (CoreSave.getGameDifficulty() == DIFFICULTY_HARD) {
            m_pWork[WORK_DIFFICULTY]->m_Color.rgba = 0x802E2E2E;
            m_pWork[WORK_DIFFICULTY + 1]->m_Color.rgba = 0x802E2E2E;
            m_pWork[WORK_DIFFICULTY + 2]->m_Color.rgba = 0x802E2E2E;
        } else if (CoreSave.getGameDifficulty() == DIFFICULTY_EASY) {
            m_pWork[WORK_DIFFICULTY + 2]->m_Color.rgba = 0x802E2E2E;
            m_pWork[WORK_DIFFICULTY + 3]->m_Color.rgba = 0x802E2E2E;
        }
        m_pWork[WORK_GOLD_ALL]->m_Number = CoreSave.getGold();
        m_State = STATE_INIT;
        m_Step = STEP_START;
    }
}

void cR021::move() {
    switch (m_State) {
    case STATE_INIT:
        if (CoreSave.getClearNum()) {
            m_GoldRate = 2;
        } else {
            m_GoldRate = 1;
        }
        m_State++;
        break;
    case STATE_CLEAR_TIME:
        move_ClearTime();
        break;
    case STATE_CONTINUE:
        move_Continue();
        break;
    case STATE_DEAD_MAN:
        move_Dead_man();
        break;
    case STATE_EM_LV:
        move_EM_LV();
        break;
    case STATE_GOLD:
        move_Gold();
        break;
    case STATE_FADE_OUT:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        m_State++;
        break;
    case STATE_GOLD_END:
        m_State++;
        break;
    case STATE_EVENT:
        if (Fade.isEnd()) {
            SaveManager()->stageClear();
            CoreSave.m_pSave->m_StartFlag.m_Flag |= 1 << CORE_SAVE_FLAG::START_STAGE_INIT;
            Fin();
            setEventJump();
        }
        break;
    case STATE_MAP:
        setRoomJump();
        Door.setCasinoJumpPoint(m_NextRoomNo, 0);
        setInnEventJump();
        if (m_NextRoomNo != ROOM_LAST) {
            getSubScr()->SubScrOn(SUB_SCR_MAP, cSubScrMap::MODE_CLEAR, cSubScr::FLAG_START_NO_FADE | cSubScr::FLAG_END_NO_FADE_IN);
        } else {
            getSubScr()->SubScrOn(SUB_SCR_MAP, cSubScrMap::MODE_CASINO, cSubScr::FLAG_START_NO_FADE | cSubScr::FLAG_END_NO_FADE_IN);
        }
        m_State = STATE_MAP_WAIT;
        break;
    case STATE_MAP_WAIT:
        if ((u32)SubScr->m_Id == 0xFFFFFFFF) {
            u16 room = SubScr->m_Map.m_RoomNo;
            m_State = STATE_JUMP;
            m_NextRoomNo = room;
        }
        break;
    case STATE_JUMP: {
        cVec pos;
        u16 room;
        if (m_NextRoomNo == cSubScrMap::ROOM_CASINO) {
            u16 no = SubScr->m_Map.m_CasinoPos;
            room = m_NextRoomNo;
            pos = CasinoPos[no];
            pos.w = CasinoAng[no];
        } else {
            room = Door.getCasinoJump()->m_RoomNo;
            m_Jump.setTblAddr(Sys.m_pRoomJumpTbl);
            m_Jump.setNextPos(room, 0, &pos);
        }
        Sce()->beginRoomJump(room, pos, pos.w, 0, 0, 1);
        Fin();
        break;
    }
    }
    Game.m_NoSubScrTime = 15;
    m_Id.move();
}

void cR021::tranc() { m_Id.trans(); }

void cR021::Fin() {
    switch (m_State) {
    case STATE_INIT:
    case STATE_CLEAR_TIME:
    case STATE_CONTINUE:
    case STATE_DEAD_MAN:
    case STATE_EM_LV:
    case STATE_GOLD:
    case STATE_GOLD_END:
    case STATE_FADE_OUT:
    case STATE_EVENT:
        m_Id.release();
        IDSys->pManager->releaseIDData((eIdData)ID_DATA_CLEAR);
        break;
    case STATE_MAP:
    case STATE_MAP_WAIT:
    case STATE_JUMP:
        bitOff(Sys.m_Flag5e4[0], BIT_EVENT_END);
        break;
    }
}

void cR021::move_Gold() {
    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_pWork[WORK_GOLD_NUM]->m_Number = 0;
        nextStep(m_Step);
    case STEP_IN:
        m_Gold = m_ContinueGold - m_DeadManGold + m_EmGold;
        if (m_Gold > 999999) {
            m_Gold = 999999;
        }
        if (m_Gold < 0) {
            m_Gold = 0;
        }
        m_pWork[WORK_GOLD]->m_X -= 80.0f;
        if (m_pWork[WORK_GOLD]->m_X < m_pWork[WORK_GOLD]->m_pParam->m_X || (Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            }
            m_pWork[WORK_GOLD]->m_X = m_pWork[WORK_GOLD]->m_pParam->m_X;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT:
        if (CuntGold(&m_pWork[WORK_GOLD_NUM]->m_Number, m_Gold)) {
            m_pWork[WORK_GOLD_NUM]->m_Number = m_Gold;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT_GOLD:
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_pWork[WORK_GOLD_NUM]->m_Number = m_Gold;
            CoreSave.addGold(m_Gold, true);
            m_pWork[WORK_GOLD_ALL]->m_Number = CoreSave.getGold();
            nextStep(m_Step);
        }
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
}

void cR021::move_ClearTime() {
    u32 hour;
    u32 minute;
    u32 second;

    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_pWork[WORK_TIME_GOLD]->m_Number = 0;
        m_pWork[WORK_SECOND]->m_Number = 0;
        m_pWork[WORK_MINUTE]->m_Number = 0;
        m_pWork[WORK_HOUR]->m_Number = 0;
        nextStep(m_Step);
    case STEP_IN:
        m_pWork[WORK_TIME]->m_X -= 80.0f;
        if (m_pWork[WORK_TIME]->m_X < m_pWork[WORK_TIME]->m_pParam->m_X) {
            m_pWork[WORK_TIME]->m_X = m_pWork[WORK_TIME]->m_pParam->m_X;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT:
        WorldTime.getStageHMS(&hour, &minute, &second);
        m_pWork[WORK_SECOND]->m_Number += 5;
        if (m_pWork[WORK_SECOND]->m_Number > second) {
            m_pWork[WORK_SECOND]->m_Number = second;
            second = 0;
        }
        m_pWork[WORK_MINUTE]->m_Number += 5;
        if (m_pWork[WORK_MINUTE]->m_Number > minute) {
            m_pWork[WORK_MINUTE]->m_Number = minute;
            minute = 0;
        }
        m_pWork[WORK_HOUR]->m_Number += 5;
        if (m_pWork[WORK_HOUR]->m_Number > hour) {
            m_pWork[WORK_HOUR]->m_Number = hour;
            hour = 0;
        }
        if (hour == 0 && minute == 0 && second == 0) {
            for (u16 i = 0; i < STAGE_GOLD::TIME_NUM; i++) {
                if (StageGold[Sys.m_LastStage].m_Time[i].minute > m_pWork[WORK_HOUR]->m_Number * 60 + m_pWork[WORK_MINUTE]->m_Number || i == STAGE_GOLD::TIME_NUM - 1) {
                    m_TimeGold = StageGold[Sys.m_LastStage].m_Time[i].gold * m_GoldRate;
                    break;
                }
            }
            CoreSave.addAllStageTime(WorldTime.m_StageTime);
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT_GOLD:
        nextStep(m_Step);
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step < STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        WorldTime.getStageHMS((u32 *)&m_pWork[WORK_HOUR]->m_Number, (u32 *)&m_pWork[WORK_MINUTE]->m_Number,
                              (u32 *)&m_pWork[WORK_SECOND]->m_Number);
        for (u16 i = 0; i < STAGE_GOLD::TIME_NUM; i++) {
            if (StageGold[Sys.m_LastStage].m_Time[i].minute > m_pWork[WORK_HOUR]->m_Number * 60 + m_pWork[WORK_MINUTE]->m_Number || i == STAGE_GOLD::TIME_NUM - 1) {
                m_TimeGold = StageGold[Sys.m_LastStage].m_Time[i].gold * m_GoldRate;
                break;
            }
        }
        m_pWork[WORK_GOLD_NUM]->m_Number = m_TimeGold;
        m_pWork[WORK_TIME]->m_X = m_pWork[WORK_TIME]->m_pParam->m_X;
        m_Step = STEP_START;
        m_State++;
    }
}

void cR021::move_EM_LV() {
    static int gold = 0;

    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_pWork[WORK_EM_NUM]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 1]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 2]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 3]->m_Number = 0;
        m_pWork[WORK_EM_GOLD]->m_Number = 0;
        m_pWork[WORK_EM_RATE]->m_Number = m_GoldRate * 100;
        m_pWork[WORK_EM_RATE + 1]->m_Number = m_GoldRate * 150;
        m_pWork[WORK_EM_RATE + 2]->m_Number = m_GoldRate * 200;
        m_pWork[WORK_EM_RATE + 3]->m_Number = m_GoldRate * 300;
        gold = 0;
        nextStep(m_Step);
    case STEP_IN:
        m_pWork[WORK_EM_LV]->m_X -= 80.0f;
        if (m_pWork[WORK_EM_LV]->m_X < m_pWork[WORK_EM_LV]->m_pParam->m_X) {
            m_pWork[WORK_EM_LV]->m_X = m_pWork[WORK_EM_LV]->m_pParam->m_X;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT:
        m_pWork[WORK_EM_NUM]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM]->m_Number > CoreSave.getKillEmNum(GAME_LEVEL_1)) {
            m_pWork[WORK_EM_NUM]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_1);
        }
        m_pWork[WORK_EM_NUM + 1]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 1]->m_Number > CoreSave.getKillEmNum(GAME_LEVEL_2)) {
            m_pWork[WORK_EM_NUM + 1]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_2);
        }
        m_pWork[WORK_EM_NUM + 2]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 2]->m_Number > CoreSave.getKillEmNum(GAME_LEVEL_3)) {
            m_pWork[WORK_EM_NUM + 2]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_3);
        }
        m_pWork[WORK_EM_NUM + 3]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 3]->m_Number > CoreSave.getKillEmNum(GAME_LEVEL_MAX)) {
            m_pWork[WORK_EM_NUM + 3]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_MAX);
        }
        if (m_pWork[WORK_EM_NUM]->m_Number == CoreSave.getKillEmNum(GAME_LEVEL_1) && m_pWork[WORK_EM_NUM + 1]->m_Number == CoreSave.getKillEmNum(GAME_LEVEL_2) &&
            m_pWork[WORK_EM_NUM + 2]->m_Number == CoreSave.getKillEmNum(GAME_LEVEL_3) && m_pWork[WORK_EM_NUM + 3]->m_Number == CoreSave.getKillEmNum(GAME_LEVEL_MAX)) {
            gold = CoreSave.getKillEmNum(GAME_LEVEL_1) * 100 * m_GoldRate + CoreSave.getKillEmNum(GAME_LEVEL_2) * 150 * m_GoldRate + CoreSave.getKillEmNum(GAME_LEVEL_3) * 200 * m_GoldRate + CoreSave.getKillEmNum(GAME_LEVEL_MAX) * 300 * m_GoldRate;
            m_EmGold = gold;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT_GOLD:
        if (CuntGold(&m_pWork[WORK_EM_GOLD]->m_Number, m_EmGold) || (Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            m_pWork[WORK_EM_GOLD]->m_Number = m_EmGold;
            nextStep(m_Step);
        }
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step < STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_EM_LV]->m_X = m_pWork[WORK_EM_LV]->m_pParam->m_X;
        gold = CoreSave.getKillEmNum(GAME_LEVEL_1) * 100 * m_GoldRate + CoreSave.getKillEmNum(GAME_LEVEL_2) * 150 * m_GoldRate + CoreSave.getKillEmNum(GAME_LEVEL_3) * 200 * m_GoldRate + CoreSave.getKillEmNum(GAME_LEVEL_MAX) * 300 * m_GoldRate;
        m_EmGold = gold;
        m_pWork[WORK_EM_NUM]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_1);
        m_pWork[WORK_EM_NUM + 1]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_2);
        m_pWork[WORK_EM_NUM + 2]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_3);
        m_pWork[WORK_EM_NUM + 3]->m_Number = CoreSave.getKillEmNum(GAME_LEVEL_MAX);
        m_pWork[WORK_EM_GOLD]->m_Number = m_EmGold;
        m_Step = STEP_START;
        m_State++;
    }
}

void cR021::move_Result_Out() {
    switch (m_Step) {
    case OUT_MOVE:
        m_pWork[WORK_ALL]->m_X -= 80.0f;
        if (m_pWork[WORK_ALL]->m_X < -774.0f) {
            m_pWork[WORK_ALL]->m_X = -774.0f;
            nextStep(m_Step);
        }
        break;
    case OUT_WAIT:
        nextStep(m_Step);
        break;
    case OUT_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
}

void cR021::move_Continue() {
    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_pWork[WORK_CONTINUE_NUM]->m_Number = 0;
        m_pWork[WORK_CONTINUE_GOLD]->m_Number = 0;
        nextStep(m_Step);
    case STEP_IN:
        m_pWork[WORK_CONTINUE]->m_X -= 80.0f;
        if (m_pWork[WORK_CONTINUE]->m_X < m_pWork[WORK_CONTINUE]->m_pParam->m_X) {
            m_pWork[WORK_CONTINUE]->m_X = m_pWork[WORK_CONTINUE]->m_pParam->m_X;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT:
        m_pWork[WORK_CONTINUE_NUM]->m_Number += 5;
        if (m_pWork[WORK_CONTINUE_NUM]->m_Number > CoreSave.getContinueNum()) {
            m_pWork[WORK_CONTINUE_NUM]->m_Number = CoreSave.getContinueNum();
            for (u16 i = 0; i < STAGE_GOLD::CONTINUE_NUM; i++) {
                if (StageGold[Sys.m_LastStage].m_Continue[i].num >= CoreSave.getContinueNum() || i == STAGE_GOLD::CONTINUE_NUM - 1) {
                    m_ContinueGold = StageGold[Sys.m_LastStage].m_Continue[i].gold;
                    break;
                }
            }
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT_GOLD:
        if (CuntGold(&m_pWork[WORK_CONTINUE_GOLD]->m_Number, m_ContinueGold)) {
            m_pWork[WORK_CONTINUE_GOLD]->m_Number = m_ContinueGold;
            nextStep(m_Step);
        }
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step < STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_CONTINUE]->m_X = m_pWork[WORK_CONTINUE]->m_pParam->m_X;
        m_pWork[WORK_CONTINUE_NUM]->m_Number = CoreSave.getContinueNum();
        for (u16 i = 0; i < STAGE_GOLD::CONTINUE_NUM; i++) {
            if (StageGold[Sys.m_LastStage].m_Continue[i].num >= CoreSave.getContinueNum() || i == STAGE_GOLD::CONTINUE_NUM - 1) {
                m_ContinueGold = StageGold[Sys.m_LastStage].m_Continue[i].gold;
                break;
            }
        }
        m_pWork[WORK_CONTINUE_GOLD]->m_Number = m_ContinueGold;
        m_Step = STEP_START;
        m_State++;
    }
}

void cR021::move_Dead_man() {
    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_pWork[WORK_DEAD_MAN_NUM]->m_Number = 0;
        m_pWork[WORK_DEAD_MAN_GOLD]->m_Number = 0;
        nextStep(m_Step);
    case STEP_IN:
        m_pWork[WORK_DEAD_MAN]->m_X -= 80.0f;
        if (m_pWork[WORK_DEAD_MAN]->m_X < m_pWork[WORK_DEAD_MAN]->m_pParam->m_X) {
            m_pWork[WORK_DEAD_MAN]->m_X = m_pWork[WORK_DEAD_MAN]->m_pParam->m_X;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT:
        m_pWork[WORK_DEAD_MAN_NUM]->m_Number += 5;
        if (m_pWork[WORK_DEAD_MAN_NUM]->m_Number > CoreSave.getKillNpcNum()) {
            m_pWork[WORK_DEAD_MAN_NUM]->m_Number = CoreSave.getKillNpcNum();
            m_DeadManGold = CoreSave.getKillNpcNum() * StageGold[Sys.m_LastStage].m_DeadMan;
            nextStep(m_Step);
        }
        break;
    case STEP_COUNT_GOLD:
        if (CuntGold(&m_pWork[WORK_DEAD_MAN_GOLD]->m_Number, m_DeadManGold)) {
            m_pWork[WORK_DEAD_MAN_GOLD]->m_Number = -m_DeadManGold;
            nextStep(m_Step);
        }
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step < STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_DEAD_MAN]->m_X = m_pWork[WORK_DEAD_MAN]->m_pParam->m_X;
        m_pWork[WORK_DEAD_MAN_NUM]->m_Number = CoreSave.getKillNpcNum();
        m_DeadManGold = CoreSave.getKillNpcNum() * StageGold[Sys.m_LastStage].m_DeadMan;
        m_pWork[WORK_DEAD_MAN_GOLD]->m_Number = -m_DeadManGold;
        m_Step = STEP_START;
        m_State++;
    }
}

void cR021::move_Get() {
    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_pWork[WORK_GET_MESS]->m_MessageNo = MESS_RANK_BONUS;
        nextStep(m_Step);
    case STEP_IN:
        m_pWork[WORK_GET]->m_X -= 80.0f;
        if (m_pWork[WORK_GET]->m_X < m_pWork[WORK_GET]->m_pParam->m_X) {
            m_pWork[WORK_GET]->m_X = m_pWork[WORK_GET]->m_pParam->m_X;
            nextStep(m_Step);
        }
        break;
    case STEP_GET_WAIT:
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            nextStep(m_Step);
        }
        break;
    case STEP_GET_END:
        nextStep(m_Step);
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step < STEP_GET_WAIT) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_GET]->m_X = m_pWork[WORK_GET]->m_pParam->m_X;
        m_Step = STEP_START;
        m_State++;
    }
}

void cR021::setRoomJump() {
    u16 stage;
    for (stage = 1; stage <= GAME_STAGE_NUM; stage++) {
        if (!CoreSave.ckClearStage(stage)) {
            break;
        }
    }
    stage--;
    switch (stage) {
    case 1:
        m_NextRoomNo = 0x200;
        break;
    case 2:
        m_NextRoomNo = 0x300;
        break;
    case 3:
        m_NextRoomNo = 0x400;
        break;
    case 4:
        m_NextRoomNo = 0x500;
        break;
    case 5:
        m_NextRoomNo = 0x600;
        break;
    case 6:
        m_NextRoomNo = 0x700;
        break;
    case 7:
        m_NextRoomNo = 0x802;
        break;
    case 8:
        m_NextRoomNo = 0x806;
        break;
    }
}

void cR021::setEventJump() {
    CoreSave.setClearStage(Sys.m_LastStage);
    switch (Sys.m_LastStage) {
    case 1:
        Event.setReserveEvent(0x07, ROOM_RESULT, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 2:
        Event.setReserveEvent(0x11, ROOM_RESULT, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 3:
        Event.setReserveEvent(0x15, ROOM_RESULT, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 4:
        Event.setReserveEvent(0x19, ROOM_RESULT, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 5:
        Event.setReserveEvent(0x23, ROOM_RESULT, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 6:
        Event.setReserveEvent(0x27, ROOM_RESULT, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    default:
        m_State = STATE_MAP;
        break;
    }
}

void cR021::setInnEventJump() {
    DOOR_JUMP *pJump = (DOOR_JUMP *)Door.getCasinoJump();
    u16 room = pJump->m_RoomNo;
    f32 angY = pJump->m_AngY;
    cVec pos(pJump->m_Pos[0], pJump->m_Pos[1], pJump->m_Pos[2]);

    switch (room >> 8) {
    case 2:
        Event.setReserveEvent(0x08, room, pos, angY);
        pJump->m_RoomNo = 3;
        break;
    case 3:
        Event.setReserveEvent(0x12, room, pos, angY);
        pJump->m_RoomNo = 3;
        break;
    case 4:
        Event.setReserveEvent(0x16, room, pos, angY);
        pJump->m_RoomNo = 4;
        break;
    case 5:
        Event.setReserveEvent(0x20, room, pos, angY);
        pJump->m_RoomNo = 8;
        break;
    case 6:
        Event.setReserveEvent(0x24, room, pos, angY);
        pJump->m_RoomNo = 4;
        break;
    case 7:
        Event.setReserveEvent(0x28, room, pos, angY);
        pJump->m_RoomNo = 4;
        break;
    }
}

int cR021::CuntGold(int *pGold, int goal) {
    if (*pGold + 100000 < goal) {
        *pGold += 100000;
    } else if (*pGold + 10000 < goal) {
        *pGold += 10000;
    } else if (*pGold + 1000 < goal) {
        *pGold += 1000;
    } else if (*pGold + 100 < goal) {
        *pGold += 100;
    } else if (*pGold + 10 < goal) {
        *pGold += 10;
    } else {
        *pGold += 1;
    }
    Snd.SeCall(SE_BLK_CORE, SE_NO_COUNT, -1, -1, 0, 0);
    if (*pGold > goal) {
        *pGold = goal;
        return 1;
    }
    return 0;
}

int cR021::move_Save() {
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) || bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_SAVE) || flagTest(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP) || flagTest(Sys.m_Flag584, cSys::FLAG584_LOAD_DATA)) {
        return 1;
    }
    switch (m_Step) {
    case SAVE_OPEN:
        SaveLoad->openSave(SAVE_POINT_0);
        nextStep(m_Step);
    case SAVE_WAIT:
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD)) {
            return 0;
        }
        break;
    }
    bitOff(Sys.m_Flag584, cSys::FLAG584_LOAD_DATA);
    return 1;
}
