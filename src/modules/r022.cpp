#include <new>

#include "bg_mode.h"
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
#include "cScenario.h"
#include "cSnd.h"
#include "cWorldTime.h"
#include "classFADE.h"
#include "memory.h"
#include "objId.h"
#include "pad.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_HARD_MODE = 0x1000,
    MESS_SHOP_BONUS = 0x1001,
    MESS_EMPTY = 0x1002
};

/* The result of the whole game: the time, the continues, the dead and the level of the enemies.
   Then what the end of the game opens, and the save. */
class cR022 {
public:
    /* m_State; the first ones stand in the order in which the parts come in */
    enum {
        STATE_INIT = 0,
        STATE_CLEAR_TIME = 1,
        STATE_CONTINUE = 2,
        STATE_DEAD_MAN = 3,
        STATE_EM_LV = 4,
        STATE_GOLD = 5,
        STATE_GET = 6, /* the message about what is new */
        STATE_FADE_OUT = 7,
        STATE_END = 8,
        STATE_CLEAR = 9, /* the game is won: opens what belongs to it */
        STATE_SAVE = 10,
        STATE_BGM_STOP = 11
    };
    /* m_Step of the parts */
    enum {
        STEP_START = 0,
        STEP_IN = 1, /* the line comes in from the right */
        STEP_COUNT = 2,
        STEP_GET_WAIT = 2, /* move_Get: until the button is pressed */
        STEP_COUNT_END = 3,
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
        WORK_SECOND = 6, /* the numbers in them */
        WORK_MINUTE = 7,
        WORK_HOUR = 8,
        WORK_CONTINUE_NUM = 9,
        WORK_DEAD_MAN_NUM = 10,
        WORK_EM_LV_NUM = 11, /* ten times the mean level */
        WORK_EM_NUM = 12,    /* enemies of each level */
        WORK_GOLD_ALL = 17,
        WORK_DIFFICULTY = 18, /* GUESS: some of them are dark, by the difficulty */
        WORK_GET = 22,
        WORK_GET_MESS = 23,
        WORK_GET_MESS2 = 25,
        WORK_NUM = 26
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

    s16 m_State;                /* 0x00 */
    s16 m_Step;                 /* 0x02 */
    cIDBase m_Id;               /* 0x10 */
    cIDWork *m_pWork[WORK_NUM]; /* 0x60 */
    u16 m_NextRoomNo;           /* 0xC8 */
    u8 field_0xcc[8];           /* 0xCC */
    int m_Timer;                /* 0xD4 */
    u8 field_0xd8[8];           /* 0xD8 */
};

enum {
    ID_DATA_ALL_CLEAR = 26, /* the file of the screen, an eIdData */
    ID_DATA_CLEAR = 16,     /* that of the result of a stage */
    BIT_EVENT_END = 18,     /* bit of Sys.m_Flag5e4 */
    ROOM_EVENT = 2          /* where the scene is played */
};

enum {
    SE_NO_LINE = 0x161 /* a line comes in */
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

static cR022 *pRoom;

s16 TestNo;

void R022Fin();

void R022Init() {
    pRoom = new cR022;
    pRoom->Init();
    Sce()->SetRoomExitFunc((void *)R022Fin, 0);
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
    bitOn(Sys.m_StopFlag, cSys::STOP_LIGHT);
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    TestNo = 0;
    bitOn(Sys.m_Flag5e4, BIT_EVENT_END);
}

void R022Move() {
    pRoom->move();
    pRoom->tranc();
}

void R022Fin() {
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

void cR022::Init() {
    Fade.kill();
    if (!bitCk(Sys.m_Flag5e4, BIT_EVENT_END)) {
        char path[64];
        void *pData;

        IDManager->getLocalFileName(path, "idAllClear", -1);
        Dvd.CheckWait(Dvd.ReadAlloc(path, &pData, RoomHeap, DVD_ID_NONE, 0, 0, 0));
        IDSys->pManager->setIDData((eIdData)ID_DATA_ALL_CLEAR, (u32 *)pData);
        m_Id.initialize((eIdData)ID_DATA_ALL_CLEAR, ID_NO_NONE);
        m_Id.restartAnim();
        for (u16 i = 0; i < WORK_NUM; i++) {
            m_pWork[i] = m_Id.getIDWork(i);
        }
        m_pWork[WORK_TIME]->m_X += 532.0f;
        m_pWork[WORK_CONTINUE]->m_X += 532.0f;
        m_pWork[WORK_DEAD_MAN]->m_X += 532.0f;
        m_pWork[WORK_EM_LV]->m_X += 532.0f;
        m_pWork[WORK_GOLD]->m_X += 532.0f;
        m_pWork[WORK_GET]->m_X += 532.0f;
        if (CoreSave.getGameDifficulty() == DIFFICULTY_HARD) {
            m_pWork[WORK_DIFFICULTY + 1]->m_Color.rgba = 0x80262626;
            m_pWork[WORK_DIFFICULTY + 2]->m_Color.rgba = 0x80262626;
            m_pWork[WORK_DIFFICULTY + 3]->m_Color.rgba = 0x80262626;
        } else if (CoreSave.getGameDifficulty() == DIFFICULTY_EASY) {
            m_pWork[WORK_DIFFICULTY]->m_Color.rgba = 0x80262626;
            m_pWork[WORK_DIFFICULTY + 1]->m_Color.rgba = 0x80262626;
        }
        m_pWork[WORK_GOLD_ALL]->m_Number = CoreSave.getGold();
        m_State = STATE_INIT;
        m_Step = STEP_START;
    }
}

void cR022::move() {
    switch (m_State) {
    case STATE_INIT:
        CoreSave.addAllStageTime(WorldTime.m_StageTime);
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
    case STATE_GET:
        move_Get();
        break;
    case STATE_FADE_OUT:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        m_State = STATE_CLEAR;
        break;
    case STATE_CLEAR:
        if (Fade.isEnd()) {
            Fin();
            CoreSave.setClearNum(CoreSave.getClearNum() + 1);
            bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR);
            if (CoreSave.ckPaper()) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_ALL_PAPER);
            }
            if (CoreSave.getGameDifficulty() == DIFFICULTY_NORMAL) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL);
            }
            if (CoreSave.getGameDifficulty() == DIFFICULTY_HARD) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_HARD);
            }
            if (CoreSave.getClearNum() >= 99u) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_HARD);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_ALL_PAPER);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_HARD);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_0);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_2);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_3);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_BONUS_MOVIE);
            }
            m_State = STATE_SAVE;
        }
        break;
    case STATE_SAVE:
        if (move_Save()) {
            Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
            m_State = STATE_BGM_STOP;
        }
        break;
    case STATE_BGM_STOP:
        m_State = STATE_END;
        m_Timer = 15;
        Snd.BattleBgmAllPause(m_Timer);
        break;
    case STATE_END:
        m_Timer--;
        if (Fade.isEnd() && m_Timer < 0) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_SOFT_RESET);
            bitOff(Sys.m_Flag5e4, BIT_EVENT_END);
        }
        break;
    }
    Game.m_NoSubScrTime = 15;
    m_Id.move();
}

void cR022::tranc() { m_Id.trans(); }

void cR022::Fin() {
    m_Id.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_CLEAR);
}

void cR022::move_Gold() {
    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_Step++;
    case STEP_IN:
        m_pWork[WORK_GOLD]->m_X -= 80.0f;
        if (m_pWork[WORK_GOLD]->m_X < m_pWork[WORK_GOLD]->m_pParam->m_X) {
            m_pWork[WORK_GOLD]->m_X = m_pWork[WORK_GOLD]->m_pParam->m_X;
            m_Step++;
        }
        break;
    case STEP_COUNT:
        m_Step++;
        break;
    case STEP_COUNT_END:
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_Step++;
        }
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
}

void cR022::move_ClearTime() {
    u32 hour;
    u32 minute;
    u32 second;

    switch (m_Step) {
    case STEP_START:
        m_pWork[WORK_SECOND]->m_Number = 0;
        m_pWork[WORK_MINUTE]->m_Number = 0;
        m_pWork[WORK_HOUR]->m_Number = 0;
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_Step++;
    case STEP_IN:
        m_pWork[WORK_TIME]->m_X -= 80.0f;
        if (m_pWork[WORK_TIME]->m_X < m_pWork[WORK_TIME]->m_pParam->m_X) {
            m_pWork[WORK_TIME]->m_X = m_pWork[WORK_TIME]->m_pParam->m_X;
            m_Step++;
        }
        break;
    case STEP_COUNT:
        WorldTime.getGlobalHMS(&hour, &minute, &second);
        m_pWork[WORK_SECOND]->m_Number++;
        if (m_pWork[WORK_SECOND]->m_Number > second) {
            m_pWork[WORK_SECOND]->m_Number = second;
            second = 0;
        }
        m_pWork[WORK_MINUTE]->m_Number++;
        if (m_pWork[WORK_MINUTE]->m_Number > minute) {
            m_pWork[WORK_MINUTE]->m_Number = minute;
            minute = 0;
        }
        m_pWork[WORK_HOUR]->m_Number++;
        if (m_pWork[WORK_HOUR]->m_Number > hour) {
            m_pWork[WORK_HOUR]->m_Number = hour;
            hour = 0;
        }
        if (hour == 0 && minute == 0 && second == 0) {
            m_Step++;
        }
        break;
    case STEP_COUNT_END:
        m_Step++;
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step != STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        CoreSave.getAllStageTime((u32 *)&m_pWork[WORK_HOUR]->m_Number, (u32 *)&m_pWork[WORK_MINUTE]->m_Number,
                                 (u32 *)&m_pWork[WORK_SECOND]->m_Number);
        m_pWork[WORK_TIME]->m_X = m_pWork[WORK_TIME]->m_pParam->m_X;
        m_Step = STEP_START;
        m_State++;
    }
}

void cR022::move_EM_LV() {
    u16 num;
    f32 rate;

    switch (m_Step) {
    case STEP_START:
        m_pWork[WORK_EM_NUM]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 1]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 2]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 3]->m_Number = 0;
        m_pWork[WORK_EM_LV_NUM]->m_Number = 0;
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_Step++;
    case STEP_IN:
        m_pWork[WORK_EM_LV]->m_X -= 80.0f;
        if (m_pWork[WORK_EM_LV]->m_X < m_pWork[WORK_EM_LV]->m_pParam->m_X) {
            m_pWork[WORK_EM_LV]->m_X = m_pWork[WORK_EM_LV]->m_pParam->m_X;
            m_Step++;
        }
        break;
    case STEP_COUNT:
        m_pWork[WORK_EM_NUM]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM]->m_Number > CoreSave.getAllKillEmNum(GAME_LEVEL_1)) {
            m_pWork[WORK_EM_NUM]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_1);
        }
        m_pWork[WORK_EM_NUM + 1]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 1]->m_Number > CoreSave.getAllKillEmNum(GAME_LEVEL_2)) {
            m_pWork[WORK_EM_NUM + 1]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_2);
        }
        m_pWork[WORK_EM_NUM + 2]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 2]->m_Number > CoreSave.getAllKillEmNum(GAME_LEVEL_3)) {
            m_pWork[WORK_EM_NUM + 2]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_3);
        }
        m_pWork[WORK_EM_NUM + 3]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 3]->m_Number > CoreSave.getAllKillEmNum(GAME_LEVEL_MAX)) {
            m_pWork[WORK_EM_NUM + 3]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_MAX);
        }
        if (m_pWork[WORK_EM_NUM]->m_Number == CoreSave.getAllKillEmNum(GAME_LEVEL_1) &&
            m_pWork[WORK_EM_NUM + 1]->m_Number == CoreSave.getAllKillEmNum(GAME_LEVEL_2) &&
            m_pWork[WORK_EM_NUM + 2]->m_Number == CoreSave.getAllKillEmNum(GAME_LEVEL_3) &&
            m_pWork[WORK_EM_NUM + 3]->m_Number == CoreSave.getAllKillEmNum(GAME_LEVEL_MAX)) {
            m_Step++;
        }
        break;
    case STEP_COUNT_END:
        num = CoreSave.getAllKillEmNum(GAME_LEVEL_1) + CoreSave.getAllKillEmNum(GAME_LEVEL_2) + CoreSave.getAllKillEmNum(GAME_LEVEL_3) + CoreSave.getAllKillEmNum(GAME_LEVEL_MAX);
        rate = (CoreSave.getAllKillEmNum(GAME_LEVEL_1) + CoreSave.getAllKillEmNum(GAME_LEVEL_2) * 2.0f + CoreSave.getAllKillEmNum(GAME_LEVEL_3) * 3.0f + CoreSave.getAllKillEmNum(GAME_LEVEL_MAX) * 5.0f) / num;
        num = (u32)(rate * 10.0f);
        m_pWork[WORK_EM_LV_NUM]->m_Number++;
        if (m_pWork[WORK_EM_LV_NUM]->m_Number > num) {
            m_pWork[WORK_EM_LV_NUM]->m_Number = num;
            m_Step++;
        }
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step != STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_EM_NUM]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_1);
        m_pWork[WORK_EM_NUM + 1]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_2);
        m_pWork[WORK_EM_NUM + 2]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_3);
        m_pWork[WORK_EM_NUM + 3]->m_Number = CoreSave.getAllKillEmNum(GAME_LEVEL_MAX);
        m_pWork[WORK_EM_LV]->m_X = m_pWork[WORK_EM_LV]->m_pParam->m_X;
        num = CoreSave.getAllKillEmNum(GAME_LEVEL_1) + CoreSave.getAllKillEmNum(GAME_LEVEL_2) + CoreSave.getAllKillEmNum(GAME_LEVEL_3) + CoreSave.getAllKillEmNum(GAME_LEVEL_MAX);
        rate = (CoreSave.getAllKillEmNum(GAME_LEVEL_1) + CoreSave.getAllKillEmNum(GAME_LEVEL_2) * 2.0f + CoreSave.getAllKillEmNum(GAME_LEVEL_3) * 3.0f + CoreSave.getAllKillEmNum(GAME_LEVEL_MAX) * 5.0f) / num;
        num = (u32)(rate * 10.0f);
        m_pWork[WORK_EM_LV_NUM]->m_Number = num;
        m_Step = STEP_START;
        m_State++;
    }
}

void cR022::move_Result_Out() {
    switch (m_Step) {
    case OUT_MOVE:
        m_pWork[WORK_ALL]->m_X -= 80.0f;
        if (m_pWork[WORK_ALL]->m_X < -774.0f) {
            m_pWork[WORK_ALL]->m_X = -774.0f;
            m_Step++;
        }
        break;
    case OUT_WAIT:
        m_Step++;
        break;
    case OUT_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
}

void cR022::move_Continue() {
    switch (m_Step) {
    case STEP_START:
        m_pWork[WORK_CONTINUE_NUM]->m_Number = 0;
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_Step++;
    case STEP_IN:
        m_pWork[WORK_CONTINUE]->m_X -= 80.0f;
        if (m_pWork[WORK_CONTINUE]->m_X < m_pWork[WORK_CONTINUE]->m_pParam->m_X) {
            m_pWork[WORK_CONTINUE]->m_X = m_pWork[WORK_CONTINUE]->m_pParam->m_X;
            m_Step++;
        }
        break;
    case STEP_COUNT:
        m_pWork[WORK_CONTINUE_NUM]->m_Number += 5;
        if (m_pWork[WORK_CONTINUE_NUM]->m_Number > CoreSave.getAllContinueNum()) {
            m_pWork[WORK_CONTINUE_NUM]->m_Number = CoreSave.getAllContinueNum();
            m_Step++;
        }
        break;
    case STEP_COUNT_END:
        m_Step++;
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step != STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_CONTINUE]->m_X = m_pWork[WORK_CONTINUE]->m_pParam->m_X;
        m_pWork[WORK_CONTINUE_NUM]->m_Number = CoreSave.getAllContinueNum();
        m_Step = STEP_START;
        m_State++;
    }
}

void cR022::move_Dead_man() {
    switch (m_Step) {
    case STEP_START:
        m_pWork[WORK_DEAD_MAN_NUM]->m_Number = 0;
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_Step++;
    case STEP_IN:
        m_pWork[WORK_DEAD_MAN]->m_X -= 80.0f;
        if (m_pWork[WORK_DEAD_MAN]->m_X < m_pWork[WORK_DEAD_MAN]->m_pParam->m_X) {
            m_pWork[WORK_DEAD_MAN]->m_X = m_pWork[WORK_DEAD_MAN]->m_pParam->m_X;
            m_Step++;
        }
        break;
    case STEP_COUNT:
        m_pWork[WORK_DEAD_MAN_NUM]->m_Number += 2;
        if (m_pWork[WORK_DEAD_MAN_NUM]->m_Number > CoreSave.getAllKillNpcNum()) {
            m_pWork[WORK_DEAD_MAN_NUM]->m_Number = CoreSave.getAllKillNpcNum();
            m_Step++;
        }
        break;
    case STEP_COUNT_END:
        m_Step++;
        break;
    case STEP_END:
        m_Step = STEP_START;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step != STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_DEAD_MAN]->m_X = m_pWork[WORK_DEAD_MAN]->m_pParam->m_X;
        m_pWork[WORK_DEAD_MAN_NUM]->m_Number = CoreSave.getAllKillNpcNum();
        m_Step = STEP_START;
        m_State++;
    }
}

void cR022::setRoomJump() {
    u16 stage;
    for (stage = 1; stage < GAME_STAGE_NUM; stage++) {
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
    }
}

void cR022::setEventJump() {
    CoreSave.setClearStage(Sys.m_LastStage);
    switch (Sys.m_LastStage) {
    case 1:
        Event.setReserveEvent(0x07, ROOM_CLEAR, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 2:
        Event.setReserveEvent(0x11, ROOM_CLEAR, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 3:
        Event.setReserveEvent(0x15, ROOM_CLEAR, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 4:
        Event.setReserveEvent(0x19, ROOM_CLEAR, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 5:
        Event.setReserveEvent(0x23, ROOM_CLEAR, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    case 6:
        Event.setReserveEvent(0x27, ROOM_CLEAR, ZeroVec, 0.0f);
        Event.beginReserveEventJump(ROOM_EVENT, 0);
        break;
    default:
        m_State = STATE_INIT;
        break;
    }
}

void cR022::setInnEventJump() {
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
        pJump->m_RoomNo = 4;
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

int cR022::CuntGold(int *pGold, int goal) {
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

int cR022::move_Save() {
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) || bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_SAVE) || flagTest(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP) || flagTest(Sys.m_Flag584, cSys::FLAG584_LOAD_DATA)) {
        return 1;
    }
    switch (m_Step) {
    case SAVE_OPEN:
        SaveLoad->openSave(SAVE_POINT_1);
        m_Step++;
    case SAVE_WAIT:
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD)) {
            return 0;
        }
        break;
    }
    bitOff(Sys.m_Flag584, cSys::FLAG584_LOAD_DATA);
    m_Step = SAVE_OPEN;
    return 1;
}

void cR022::move_Get() {
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR) && bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL)) {
        m_State = STATE_FADE_OUT;
        return;
    }
    switch (m_Step) {
    case STEP_START:
        m_pWork[24]->m_Flag &= ~0x08000000;
        switch (CoreSave.getGameDifficulty()) {
        case DIFFICULTY_EASY:
            m_pWork[WORK_GET_MESS]->m_MessageNo = MESS_SHOP_BONUS;
            m_pWork[WORK_GET_MESS2]->m_MessageNo = MESS_EMPTY;
            m_pWork[WORK_GET_MESS]->m_Y += 50.0f;
            break;
        case DIFFICULTY_NORMAL:
            if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR) && !bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL)) {
                m_pWork[WORK_GET_MESS]->m_MessageNo = MESS_HARD_MODE;
                m_pWork[WORK_GET_MESS2]->m_MessageNo = MESS_SHOP_BONUS;
            } else if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL)) {
                m_pWork[WORK_GET_MESS]->m_MessageNo = MESS_HARD_MODE;
                m_pWork[WORK_GET_MESS2]->m_MessageNo = MESS_EMPTY;
                m_pWork[WORK_GET_MESS]->m_Y += 50.0f;
            }
            break;
        case DIFFICULTY_HARD:
            break;
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_LINE, -1, -1, 0, 0);
        m_Step++;
    case STEP_IN:
        m_pWork[WORK_GET]->m_X -= 80.0f;
        if (m_pWork[WORK_GET]->m_X < m_pWork[WORK_GET]->m_pParam->m_X) {
            m_pWork[WORK_GET]->m_X = m_pWork[WORK_GET]->m_pParam->m_X;
            m_Step++;
        }
        break;
    case STEP_GET_WAIT:
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_Step = STEP_START;
            m_State = STATE_FADE_OUT;
        }
        break;
    }
}
