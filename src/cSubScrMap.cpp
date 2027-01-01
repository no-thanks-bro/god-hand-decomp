#include <new>
#include "cSubScrMap.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cDoor.h"
#include "cEvent.h"
#include "cIDManager.h"
#include "cMessage.h"
#include "cScenario.h"
#include "cSnd.h"
#include "gp.h"
#include "math.h"

#include "packet.h"
#include "pad.h"
#include "range.h"
#include "Sys.h"

/* GUESS: the names of the type and of its functions. A curve through a row of points, with the direction at the beginning and at the end of each stretch */
struct MAP_CURVE {
    MAP_CURVE() {
        m_pPos = 0;
        m_pDir = 0;
        m_Num = 0;
    }
    void set(cVec *pPos, cVec *pDir, u32 num);
    cVec getPoint(f32 rate); /* rate: the number of the point, and how far on the way to the next one */
    void trans();            /* does nothing */

    cVec *m_pPos; /* 0x0 */
    cVec *m_pDir; /* 0x4 */
    u32 m_Num;    /* 0x8 */
};

enum {
    MESS_NONE = 0x20A3,
    MESS_ROOM = 0x2013, /* the names of the rooms, 16 for each stage */
    MESS_CASINO = 0x2022
};

/* the point of the curve that belongs to each stage */
static f32 StageRate[10] = {-1.0f, 0.0f, 1.0f, 3.0f, 6.0f, 8.0f, 9.9f, 11.1f, 14.0f, 15.0f};
static f32 BackRate = 0.0f; /* how far the picture in the back has moved; the player goes on with it */
static f32 PlRate = 0.0f;   /* where the player stands on the curve */

/* GUESS: the names of these two */
inline f32 &getBackRate() { return BackRate; }
inline f32 &getPlRate() { return PlRate; }

static MAP_CURVE PlCurve;
static cVec CurvePos[16] = {
    cVec(102.0f, 276.0f, 0.0f), cVec(165.0f, 210.0f, 0.0f), cVec(116.0f, 178.0f, 0.0f), cVec(133.0f, 105.0f, 0.0f),
    cVec(168.0f, 121.0f, 0.0f), cVec(187.0f, 172.0f, 0.0f), cVec(235.0f, 138.0f, 0.0f), cVec(279.0f, 160.0f, 0.0f),
    cVec(310.0f, 204.0f, 0.0f), cVec(335.0f, 185.0f, 0.0f), cVec(312.0f, 151.0f, 0.0f), cVec(325.0f, 97.0f, 0.0f),
    cVec(358.0f, 93.0f, 0.0f), cVec(376.0f, 128.0f, 0.0f), cVec(404.0f, 106.0f, 0.0f), cVec(454.0f, 57.0f, 0.0f)
};
static cVec CurveDir[16] = {
    cVec(11.0f, -35.0f, 0.0f), cVec(3.0f, -13.0f, 0.0f), cVec(-63.0f, -43.0f, 0.0f), cVec(63.0f, -55.0f, 0.0f),
    cVec(-8.0f, 32.0f, 0.0f), cVec(91.0f, 16.0f, 0.0f), cVec(35.0f, -71.0f, 0.0f), cVec(0.0f, 44.0f, 0.0f),
    cVec(55.0f, -15.0f, 0.0f), cVec(3.0f, -21.0f, 0.0f), cVec(-64.0f, -46.0f, 0.0f), cVec(11.0f, -8.0f, 0.0f),
    cVec(10.0f, 35.0f, 0.0f), cVec(13.0f, 1.0f, 0.0f), cVec(44.0f, -97.0f, 0.0f), cVec(11.0f, -26.0f, 0.0f)
};
static cVec CurvePos2[2] = {cVec(102.0f, 276.0f, 0.0f), cVec(171.0f, 213.0f, 0.0f)}; /* not used */
static cVec CurveDir2[2] = {cVec(-21.0f, -16.0f, 0.0f), cVec(7.0f, -48.0f, 0.0f)};   /* not used */

/* the lines of the choice in the picture, for each language */
static const f32 SelectY[6][cSubScrMap::SELECT_NUM] = {
    {21.0f, 65.0f, 109.0f, 155.0f},
    {22.0f, 66.0f, 110.0f, 156.0f},
    {22.0f, 66.0f, 110.0f, 156.0f},
    {22.0f, 66.0f, 110.0f, 156.0f},
    {22.0f, 66.0f, 110.0f, 156.0f},
    {22.0f, 66.0f, 110.0f, 156.0f}
};

/* GUESS: the names of these two */
/* the picture of the player goes to the stage */
static inline void setPlPos(cSubScrMap *pMap, int stage) {
    switch (stage) {
    case 0:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 254.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 289.0f;
        break;
    case 1:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 102.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 266.0f;
        break;
    case 2:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 167.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 195.0f;
        break;
    case 3:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 134.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 92.0f;
        break;
    case 4:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 235.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 126.0f;
        break;
    case 5:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 320.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 190.0f;
        break;
    case 6:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 320.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 88.0f;
        break;
    case 7:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 408.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 88.0f;
        break;
    case 8:
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_X = 455.0f;
        pMap->m_pWork[cSubScrMap::WORK_PL]->m_Y = 47.0f;
        break;
    }
}
/* the stage is over: its mark and the way to the next one */
static inline void showStage(cSubScrMap *pMap, int no) {
    switch (no) {
    case 0:
        pMap->m_pWork[1]->show();
        pMap->m_pWork[9]->show();
        break;
    case 1:
        pMap->m_pWork[2]->show();
        pMap->m_pWork[10]->show();
        break;
    case 2:
        pMap->m_pWork[3]->show();
        pMap->m_pWork[11]->show();
        break;
    case 3:
        pMap->m_pWork[4]->show();
        pMap->m_pWork[12]->show();
        break;
    case 4:
        pMap->m_pWork[5]->show();
        pMap->m_pWork[13]->show();
        pMap->m_pWork[6]->show();
        break;
    case 5:
        pMap->m_pWork[7]->show();
        pMap->m_pWork[14]->show();
        break;
    case 6:
        pMap->m_pWork[8]->show();
        pMap->m_pWork[15]->show();
        break;
    case 7:
        pMap->m_pWork[16]->show();
        break;
    }
}

void cSubScrMap::init() {
    cSubScrBase::init();
    m_Cursor = 0;
    m_Cursor2 = 0;
    m_Cursor3 = 0;
    m_Unknown5D = 0;
}

void cSubScrMap::open() {
    cSubScrBase::open();
    m_RoomNo = 0;
    m_CasinoPos = 0;
    if (load("idsubscrmap")) {
        IDSys->pManager->setIDData(ID_DATA_MAP, (u32 *)m_pData);
        m_IdBase.initialize(ID_DATA_MAP, ID_NO_NONE);
        m_IdBase.restartAnim();
        m_IdBase.setPackedMessData(ID_DATA_MAP, ID_NO_MAP_MESS);
        m_NextId = SUB_SCR_MAP;
    }
    int i;
    for (i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    for (i = 1; i <= GAME_STAGE_NUM; i++) {
        m_pWork[WORK_STAGE - 1 + i]->hide();
        if (CoreSave.ckClearStage(i)) {
            showStage(this, i - 1);
        }
    }
    switch (m_Mode) {
    case MODE_MENU:
        m_Select = SELECT_SAVE;
        openMenu();
        break;
    case MODE_CLEAR:
        m_Select = SELECT_SAVE;
        openClear();
        break;
    case MODE_CASINO:
        if (flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED)) {
            m_Select = SELECT_NEXT;
            getCockpit()->m_PlBar.initData();
        } else {
            m_Select = SELECT_SAVE;
        }
        openCasino();
        break;
    case MODE_CASINO_SAVE:
        if (flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED)) {
            m_Select = SELECT_NEXT;
            getCockpit()->m_PlBar.initData();
        } else {
            m_Select = SELECT_SAVE;
        }
        openCasino();
        break;
    }
}

void cSubScrMap::openMenu() {
    u8 stage;
    u8 room;
    if (g_Sce->m_IsExtraGame) {
        stage = Sys.m_LastStage;
        room = Sys.m_LastRoom;
    } else {
        stage = Sys.m_Stage;
        room = Sys.m_Room;
    }
    u16 mess;
    if (stage) {
        mess = stage * 16 + MESS_ROOM + room;
    } else {
        mess = MESS_NONE;
    }
    if (mess > MESS_NONE) {
        mess = MESS_NONE;
    }
    m_pWork[WORK_MESS]->m_MessageNo = mess;
    m_pWork[WORK_MESS + 1]->m_MessageNo = mess;
    setPlPos(this, stage);
}

void cSubScrMap::openClear() {
    setNextStage();
    u16 mess;
    if (Event.m_pReserve->m_Flag & 1) {
        u16 roomNo = Event.m_pReserve->m_RoomNo;
        if (roomNo >> 8) {
            mess = (roomNo >> 8) * 16 + MESS_ROOM + (roomNo & 0xFF);
        } else {
            mess = MESS_NONE;
        }
    } else {
        u16 roomNo = Door.m_CasinoJump.m_RoomNo;
        if (roomNo >> 8) {
            mess = (roomNo >> 8) * 16 + MESS_ROOM + (roomNo & 0xFF);
        } else {
            mess = MESS_NONE;
        }
    }
    if (mess > MESS_NONE) {
        mess = MESS_NONE;
    }
    Message->m_ScrollMessNo = mess;
    m_pWork[WORK_MESS]->m_MessageNo = MESS_CASINO;
    m_pWork[WORK_MESS + 1]->m_MessageNo = MESS_CASINO;
    for (m_Stage = 1; m_Stage < GAME_STAGE_NUM && CoreSave.ckClearStage(m_Stage); m_Stage++) {
    }
    m_Stage--;
    for (u32 i = 1; i <= GAME_STAGE_NUM; i++) {
        m_pWork[WORK_STAGE - 1 + i]->hide();
        if (i < m_Stage) {
            showStage(this, i - 1);
        }
    }
    PlCurve.set(CurvePos, CurveDir, 16);
    switch (m_Stage) {
    case 0:
        PlCurve.set(CurvePos, CurveDir, 16);
        m_RateFrom = StageRate[1];
        m_RateTo = StageRate[1];
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        PlCurve.set(CurvePos, CurveDir, 16);
        m_RateFrom = StageRate[m_Stage];
        m_RateTo = StageRate[m_Stage + 1];
        break;
    case 5:
        PlCurve.set(CurvePos, CurveDir, 16);
        m_RateFrom = StageRate[m_Stage];
        m_RateTo = StageRate[m_Stage + 2];
        break;
    case 6:
    case 7:
        PlCurve.set(CurvePos, CurveDir, 16);
        m_RateFrom = StageRate[m_Stage + 1];
        m_RateTo = StageRate[m_Stage + 2];
        break;
    case 8:
        PlCurve.set(CurvePos, CurveDir, 16);
        m_RateFrom = StageRate[m_Stage + 1];
        m_RateTo = StageRate[m_Stage + 1];
        break;
    }
    cVec pos;
    pos = PlCurve.getPoint(m_RateFrom);
    m_pWork[WORK_PL]->m_X = pos.x;
    m_pWork[WORK_PL]->m_Y = pos.y - 16.0f;
}

void cSubScrMap::openCasino() {
    const DOOR_JUMP *pJump = Door.getCasinoJump();
    if (pJump) {
        u16 mess;
        u32 stage;
        if (Event.m_pReserve->m_Flag & 1) {
            u16 roomNo = Event.m_pReserve->m_RoomNo;
            stage = roomNo >> 8;
            if (stage) {
                mess = (roomNo >> 8) * 16 + MESS_ROOM + (roomNo & 0xFF);
            } else {
                mess = MESS_NONE;
            }
        } else {
            u16 roomNo = pJump->m_RoomNo;
            stage = roomNo >> 8;
            if (stage) {
                mess = (roomNo >> 8) * 16 + MESS_ROOM + (roomNo & 0xFF);
            } else {
                mess = MESS_NONE;
            }
        }
        setPlPos(this, stage);
        if (mess > MESS_NONE) {
            mess = MESS_NONE;
        }
        m_PlX = m_pWork[WORK_PL]->m_X;
        m_PlY = m_pWork[WORK_PL]->m_Y;
        getMessage()->m_ScrollMessNo = mess;
        m_pWork[WORK_MESS]->m_MessageNo = MESS_CASINO;
        m_pWork[WORK_MESS + 1]->m_MessageNo = MESS_CASINO;
    }
}

void cSubScrMap::close() {
    cSubScrBase::close();
    m_IdBase.release();
    IDSys->pManager->releaseIDData(ID_DATA_MENU);
    release();
}

void cSubScrMap::move() {
    m_pWork[WORK_GOLD]->m_Number = CoreSave.getGold();
    m_pWork[WORK_MESS]->show();
    switch (m_Mode) {
    case MODE_MENU:
        moveMenu();
        break;
    case MODE_CLEAR:
        moveClear();
        break;
    case MODE_CASINO:
    case MODE_CASINO_SAVE:
        moveCasino();
        break;
    }
    m_IdBase.move();
}

void cSubScrMap::moveMenu() {
    u8 stage;
    if (g_Sce->m_IsExtraGame) {
        stage = Sys.m_LastStage;
    } else {
        stage = Sys.m_Stage;
    }
    setPlPos(this, stage);
}

void cSubScrMap::moveClear() {
    switch (m_Cursor2) {
    case STEP_START:
        m_pWork[WORK_GOLD]->hide();
        m_Cursor3 = 0;
        m_Cursor2++;
        break;
    case STEP_CLEAR:
        if (m_Stage == -1 || m_Stage == 0) {
            m_Cursor2++;
        } else {
            moveClearStage();
        }
        break;
    case STEP_PL:
        moveClearPl();
        break;
    case STEP_PL_END:
        m_Cursor2++;
        break;
    case STEP_END:
        m_Cursor2 = 0;
        m_Cursor++;
        break;
    }
}

void cSubScrMap::moveClearStage() {
    switch (m_Cursor3) {
    case CLEAR_START:
        m_Line = V0001;
        m_Line2 = V0001;
        m_Line.x = m_pWork[WORK_STAGE - 1 + m_Stage]->m_X + m_pWork[WORK_STAGE - 1 + m_Stage]->m_W * m_pWork[WORK_STAGE - 1 + m_Stage]->m_ScaleX;
        m_Line.y = m_pWork[WORK_STAGE - 1 + m_Stage]->m_Y;
        m_Line2.x = m_pWork[WORK_STAGE - 1 + m_Stage]->m_X;
        m_Line2.y = m_pWork[WORK_STAGE - 1 + m_Stage]->m_Y;
        m_Cursor3++;
    case CLEAR_LINE:
        m_Line.z += 0.1f;
        if (m_Line.z > 1.0f) {
            m_Line.z = 1.0f;
            m_Cursor3++;
        }
        break;
    case CLEAR_LINE2:
        m_Line2.z += 0.1f;
        if (m_Line2.z > 1.0f) {
            m_Line2.z = 1.0f;
            m_Cursor3++;
        }
        break;
    case CLEAR_SHOW: {
        s8 no = m_Stage - 1;
        showStage(this, no);
    }
    case CLEAR_END:
        m_Cursor3 = 0;
        m_Cursor2++;
        break;
    }
}

void cSubScrMap::moveClearPl() {
    cVec pos(*(const cVec *)V0001);
    switch (m_Cursor3) {
    case PL_START:
        getBackRate() = 0.0f;
        m_Cursor3++;
    case PL_MOVE:
        if (m_Stage == -1) {
            m_Cursor3++;
        } else {
            pos = PlCurve.getPoint(m_RateFrom + (m_RateTo - m_RateFrom) * getBackRate());
            m_pWork[WORK_PL]->m_X = pos.x;
            m_pWork[WORK_PL]->m_Y = pos.y - 16.0f;
            getBackRate() += 0.01f;
            m_pWork[WORK_BACK]->m_X = getBackRate() * 623.0f + m_pWork[WORK_BACK]->m_pParam->m_X;
            if (getBackRate() > 1.0f) {
                getPlRate() = m_RateTo;
                m_PlX = m_pWork[WORK_PL]->m_X;
                m_PlY = m_pWork[WORK_PL]->m_Y;
                m_Cursor3++;
            }
        }
        break;
    case PL_SELECT:
        m_pWork[WORK_GOLD]->show();
        m_pWork[WORK_SELECT]->show();
        m_pWork[WORK_SELECT_HELP]->hide();
        m_pWork[WORK_SELECT_HELP + 3]->hide();
        m_pWork[WORK_SELECT_HELP + 2]->hide();
        m_pWork[WORK_SELECT_HELP + 1]->hide();
        switch (m_Select) {
        case 0:
            m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][0];
            m_pWork[WORK_SELECT_HELP]->show();
            m_IsCasino = 0;
            break;
        case 1:
            m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][1];
            m_pWork[WORK_SELECT_HELP + 1]->show();
            m_IsCasino = 0;
            break;
        case 2:
            m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][2];
            m_pWork[WORK_SELECT_HELP + 2]->show();
            m_IsCasino = 1;
            break;
        case 3:
            m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][3];
            m_pWork[WORK_SELECT_HELP + 3]->show();
            m_IsCasino = 1;
            break;
        }
        if (m_IsCasino == 0) {
            m_pWork[WORK_PL]->m_X = m_PlX;
            m_pWork[WORK_PL]->m_Y = m_PlY;
        }
        if (m_IsCasino == 1) {
            m_pWork[WORK_PL]->m_X = 255.0f;
            m_pWork[WORK_PL]->m_Y = 283.0f;
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            m_Cursor3++;
        }
        break;
    case PL_SELECT_END:
        m_Cursor3++;
        break;
    case PL_END:
        m_Cursor3 = 0;
        m_Cursor2++;
        break;
    }
    if (m_Cursor3 != PL_MOVE) {
        getBackRate() += 0.01f;
    }
    m_pWork[WORK_BACK]->m_X = getBackRate() * 623.0f + m_pWork[WORK_BACK]->m_pParam->m_X;
    if (getBackRate() > 2.0f) {
        getBackRate() = 0.0f;
    }
}

void cSubScrMap::transClear() {
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    info.m_Uv[0] = 1.0f - m_Line.z;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 1.0f;
    info.m_Uv[3] = m_Line.z;
    cVec pos[4];
    u32 *pTex = IDManager->getTexAddr(ID_DATA_MAP, TEX_LINE);
    pos[0].set(m_Line.x - m_pWork[WORK_STAGE - 1 + m_Stage]->m_W * m_Line.z, m_Line.y, 0.0f, 1.0f);
    pos[1].set(m_Line.x, m_Line.y, 0.0f, 1.0f);
    pos[2].set(m_Line.x - m_pWork[WORK_STAGE - 1 + m_Stage]->m_W * m_Line.z, m_Line.y + m_pWork[WORK_STAGE - 1 + m_Stage]->m_H * m_Line.z, 0.0f, 1.0f);
    pos[3].set(m_Line.x, m_Line.y + m_pWork[WORK_STAGE - 1 + m_Stage]->m_H * m_Line.z, 0.0f, 1.0f);
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, ID_COLOR_DEFAULT, 1, pTex, 0x3800, 0x1CF0, &info, OT_TYPE_6, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    info.m_Uv[0] = 0.0f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = m_Line2.z;
    info.m_Uv[3] = m_Line2.z;
    pTex = IDManager->getTexAddr(ID_DATA_MAP, TEX_LINE2);
    pos[0].set(m_Line2.x, m_Line2.y, 0.0f, 1.0f);
    pos[1].set(m_Line2.x + m_pWork[WORK_STAGE - 1 + m_Stage]->m_W * m_Line2.z, m_Line2.y, 0.0f, 1.0f);
    pos[2].set(m_Line2.x, m_Line2.y + m_pWork[WORK_STAGE - 1 + m_Stage]->m_H * m_Line2.z, 0.0f, 1.0f);
    pos[3].set(m_Line2.x + m_pWork[WORK_STAGE - 1 + m_Stage]->m_W * m_Line2.z, m_Line2.y + m_pWork[WORK_STAGE - 1 + m_Stage]->m_H * m_Line2.z, 0.0f, 1.0f);
    p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, ID_COLOR_DEFAULT, 1, pTex, 0x3800, 0x1CF0, &info, OT_TYPE_6, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
}

void cSubScrMap::moveCasino() {
    m_pWork[WORK_SELECT]->show();
    m_pWork[WORK_SELECT_HELP]->hide();
    m_pWork[WORK_SELECT_HELP + 3]->hide();
    m_pWork[WORK_SELECT_HELP + 2]->hide();
    m_pWork[WORK_SELECT_HELP + 1]->hide();
    switch (m_Select) {
    case 0:
        m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][0];
        m_pWork[WORK_SELECT_HELP]->show();
        m_IsCasino = 0;
        break;
    case 1:
        m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][1];
        m_pWork[WORK_SELECT_HELP + 1]->show();
        m_IsCasino = 0;
        break;
    case 2:
        m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][2];
        m_pWork[WORK_SELECT_HELP + 2]->show();
        m_IsCasino = 1;
        break;
    case 3:
        m_pWork[WORK_SELECT_CURSOR]->m_Y = SelectY[Sys.m_Language][3];
        m_pWork[WORK_SELECT_HELP + 3]->show();
        m_IsCasino = 1;
        break;
    }
    if (m_IsCasino == 0) {
        m_pWork[WORK_PL]->m_X = m_PlX;
        m_pWork[WORK_PL]->m_Y = m_PlY;
    } else if (m_IsCasino == 1) {
        m_pWork[WORK_PL]->m_X = 255.0f;
        m_pWork[WORK_PL]->m_Y = 283.0f;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED)) {
        m_pWork[WORK_KEY_HELP]->hide();
    }
}

void cSubScrMap::trans() {
    if (m_Mode == MODE_CLEAR && m_Cursor2 == STEP_CLEAR) {
        transClear();
    }
    PlCurve.trans();
    m_IdBase.trans();
}

void cSubScrMap::control() {
    switch (m_Mode) {
    case MODE_MENU:
        controlMenu();
        break;
    case MODE_CLEAR:
        controlClear();
        break;
    case MODE_CASINO:
    case MODE_CASINO_SAVE:
        controlCasino();
        break;
    }
}

void cSubScrMap::controlMenu() {
    if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
        m_NextId = SUB_SCR_BACK;
    }
    if (Sys.m_Key.m_Push & KEY_MENU_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        m_NextId = SUB_SCR_NONE;
    }
}

void cSubScrMap::controlClear() {
    if (m_Cursor2 != STEP_PL) {
        return;
    }
    if (m_Cursor3 == PL_SELECT) {
        if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select--;
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select++;
        }
        m_Select = LOOP_NO(m_Select, 0, SELECT_NUM - 1);
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_NextId = SUB_SCR_NONE;
            switch (m_Select) {
            case SELECT_SAVE:
                m_RoomNo = ROOM_NO_NONE;
                m_NextId = SUB_SCR_SAVE;
                break;
            case SELECT_NEXT:
                setNextStage();
                break;
            case SELECT_CASINO2:
                m_RoomNo = ROOM_CASINO;
                m_CasinoPos = 1;
                break;
            case SELECT_CASINO:
                m_RoomNo = ROOM_CASINO;
                m_CasinoPos = 0;
                break;
            }
        }
    }
}

void cSubScrMap::controlCasino() {
    if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        m_Select--;
    }
    if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        m_Select++;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED)) {
        m_Select = LOOP_NO(m_Select, 1, SELECT_NUM - 1);
    } else {
        m_Select = LOOP_NO(m_Select, 0, SELECT_NUM - 1);
    }
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_NextId = SUB_SCR_NONE;
        switch (m_Select) {
        case SELECT_SAVE:
            m_RoomNo = ROOM_NO_NONE;
            m_NextId = SUB_SCR_SAVE;
            break;
        case SELECT_NEXT:
            if (Sys.m_RoomNo == ROOM_RESULT) {
                setNextStage();
            } else {
                m_RoomNo = Door.m_Jump.m_RoomNo;
            }
            break;
        case SELECT_CASINO2:
            m_RoomNo = ROOM_CASINO;
            m_CasinoPos = 1;
            break;
        case SELECT_CASINO:
            m_RoomNo = ROOM_CASINO;
            m_CasinoPos = 0;
            break;
        }
    }
}

void cSubScrMap::setNextStage() {
    u16 stage = 1;
    while (stage < 9 && CoreSave.ckClearStage(stage)) {
        stage++;
    }
    stage--;
    switch (stage) {
    case 1:
        m_RoomNo = 0x200;
        break;
    case 2:
        m_RoomNo = 0x300;
        break;
    case 3:
        m_RoomNo = 0x400;
        break;
    case 4:
        m_RoomNo = 0x500;
        break;
    case 5:
        m_RoomNo = 0x600;
        break;
    case 6:
        m_RoomNo = 0x700;
        break;
    case 7:
        m_RoomNo = 0x802;
        break;
    case 8:
        m_RoomNo = 0x806;
        break;
    }
}

void MAP_CURVE::set(cVec *pPos, cVec *pDir, u32 num) {
    m_pPos = pPos;
    m_pDir = pDir;
    m_Num = num;
}

cVec MAP_CURVE::getPoint(f32 rate) {
    if (rate > m_Num - 1) {
        return *(const cVec *)V0001;
    }
    u8 no = (int)rate;
    rate -= no;
    u32 num = m_Num;
    if (no == num - 1) {
        no = num - 2;
    }
    cVec p = m_pPos[no] * (2.0f * powf(rate, 3.0f) - 3.0f * powf(rate, 2.0f) + 1.0f);
    p += m_pPos[no + 1] * (-2.0f * powf(rate, 3.0f) + 3.0f * powf(rate, 2.0f));
    p += m_pDir[no] * (powf(rate, 3.0f) - 2.0f * powf(rate, 2.0f) + rate);
    p += m_pDir[no + 1] * (powf(rate, 3.0f) - powf(rate, 2.0f));
    return p;
}

void MAP_CURVE::trans() {
}
