#include "cSubScr.h"
#include "packet.h"
#include "bg_mode.h"
#include "cMovie.h"
#include "cPlBase.h"
#include "cCockpit.h"
#include "cMessage.h"
#include "cSaveLoad.h"
#include "cSnd.h"
#include "pad.h"
#include "pl00.h"
#include "string.h"
#include <new>
#include "Sys.h"

bool cSubScr::entry(cSubScrBase *pScr, eSubScrId id) {
    int no = getFreeNo();
    if (no < 0) {
        return false;
    }
    m_Screen[no].pScr = pScr;
    m_Screen[no].id = id;
    return true;
}

cSubScrBase *cSubScr::search(eSubScrId id) {
    if (id == SUB_SCR_NONE) {
        return 0;
    }
    for (int i = 0; i < SUB_SCR_NUM; i++) {
        if (m_Screen[i].id == id) {
            return m_Screen[i].pScr;
        }
    }
    return 0;
}

int cSubScr::getFreeNo() {
    for (int i = 0; i < SUB_SCR_NUM; i++) {
        if (m_Screen[i].pScr == 0) {
            return i;
        }
    }
    return -1;
}

void cSubScr::init() {
    memset(m_Screen, 0, sizeof(m_Screen));
    entry(&m_Menu, SUB_SCR_MENU);
    entry(&m_Waza, SUB_SCR_WAZA);
    entry(&m_GodReel, SUB_SCR_GOD_REEL);
    entry(&m_Map, SUB_SCR_MAP);
    entry(&m_Option, SUB_SCR_OPTION);
    entry(&m_OptionT, SUB_SCR_OPTION_T);
    entry(&m_ShopEntrance, SUB_SCR_SHOP_ENTRANCE);
    entry(&m_ShopMain, SUB_SCR_SHOP_MAIN);
    entry(&m_Bonus, SUB_SCR_BONUS);
    for (int i = 0; i < SUB_SCR_NUM; i++) {
        if (m_Screen[i].pScr) {
            m_Screen[i].pScr->init();
        }
    }
    m_Id = SUB_SCR_NONE;
    m_Step = STEP_NONE;
    m_FadeColor.rgba = 0;
    m_FadeStep = FADE_STEP_CLEAR;
    resetHistory();
}

void cSubScr::clearHistory() {
    resetHistory();
}

void cSubScr::forceClose() {
    if (bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_SUB_SCR)) {
        cSubScrBase *pScr = getScreen();
        if (pScr) {
            pScr->close();
        }
        m_Id = SUB_SCR_NONE;
        u8 on = bitCkTop(&Sys.m_StopFlag2, cSys::NOSTOP2_HP_BAR);
        Sys.m_StopFlag[0] = m_StopFlag;
        Sys.m_StopFlag2 = m_StopFlag2;
        if (on) {
            bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_HP_BAR);
        } else {
            bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_HP_BAR);
        }
        bitOffTop(Sys.m_Flag5e4, cSys::NO5E4_SUB_SCR);
        m_FadeStep = 0;
        m_Step = STEP_NONE;
        resetHistory();
    }
}

void cSubScr::SubScrOn(eSubScrId id, u8 mode, u8 flag) {
    if (bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EVENT) || bitCkTop(Sys.m_Flag5e4, 3) || flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT) || flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)
        || bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_NO_SUB_SCR)) {
        return;
    }
    if (m_Step != STEP_NONE) {
        return;
    }
    m_Flag = flag;
    m_StopFlag = Sys.m_StopFlag[0];
    m_StopFlag2 = Sys.m_StopFlag2;
    m_Id = id;
    m_HistoryNum = 0;
    switch (id) {
    case SUB_SCR_WAZA:
        m_Waza.m_Mode = mode;
        break;
    case SUB_SCR_GOD_REEL:
        m_GodReel.m_Mode = mode;
        break;
    case SUB_SCR_MAP:
        m_Map.m_Mode = mode;
        break;
    case SUB_SCR_OPTION:
        m_Option.m_Mode = 0;
        break;
    case SUB_SCR_OPTION_T:
        m_OptionT.m_Mode = 0;
        break;
    case SUB_SCR_SHOP_MAIN:
        m_ShopMain.m_Mode = 0;
        break;
    case SUB_SCR_SHOP_ENTRANCE:
        m_ShopEntrance.m_Mode = 0;
        break;
    case SUB_SCR_BONUS:
        m_Bonus.m_Mode = 0;
        break;
    case SUB_SCR_MENU:
    default:
        m_Map.m_Mode = 0;
        break;
    }
    m_Step = STEP_START;
    Getplayer()->m_MutekiTime = 5.0f;
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EM);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_OM);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EFFECT);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_SCROLL);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_COCKPIT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
    bitOnTop(Sys.m_Flag5e4, cSys::NO5E4_SUB_SCR);
    m_History[m_HistoryNum] = id;
    m_HistoryNum++;
}

void cSubScr::move() {
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_GAME)) {
        return;
    }
    cSubScrBase *pScr = getScreen();
    if (pScr && pScr->m_Locked) {
        return;
    }
    switch (m_Step) {
    case STEP_NONE:
        break;
    case STEP_START:
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EM);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_OM);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EFFECT);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_SCROLL);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_COCKPIT);
        bitOnTop(Sys.m_Flag5e4, cSys::NO5E4_SUB_SCR);
        for (int i = 0; i < SUB_SCR_NUM; i++) {
            cSubScrBase *p = m_Screen[i].pScr;
            if (p) {
                p->m_Cursor = 0;
                p->m_Cursor2 = 0;
                p->m_Cursor3 = 0;
                p->m_Unknown5D = 0;
            }
        }
        if (m_Flag & FLAG_START_NO_FADE) {
            m_FadeStep = 0;
            m_Step = STEP_OPEN;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.isEnd()) {
                m_FadeStep = 0;
                m_Step = STEP_OPEN;
            }
        }
        break;
    case STEP_OPEN:
        if (pScr) {
            if (m_Id == SUB_SCR_WAZA || m_Id == SUB_SCR_SHOP_MAIN) {
                ((pl00 *)Getplayer())->SubscreenMode(1);
                bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
            }
            pScr->open();
            pScr->move();
        }
        m_Step++;
        break;
    case STEP_OPEN_WAIT:
        m_Step++;
        break;
    case STEP_FADE_IN:
        if ((m_Flag & FLAG_OPEN_NO_FADE) && !(m_Flag & FLAG_CHANGE)) {
            m_FadeStep = 0;
            m_Step = STEP_MAIN;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.m_Status == 0) {
                m_Step = STEP_MAIN;
                m_FadeStep = 0;
                m_Flag &= ~FLAG_CHANGE;
            }
        }
        break;
    case STEP_MAIN:
        if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_SUB_SCR)) {
            break;
        }
        if (pScr) {
            pScr->control();
            pScr->move();
            eSubScrId id = pScr->m_NextId;
            if (id == SUB_SCR_NONE) {
                m_Step = STEP_END;
            } else if (id == SUB_SCR_BONUS_MOVIE) {
                m_NextId = id;
                m_Step = STEP_MOVIE;
            } else if (id == SUB_SCR_SAVE) {
                m_NextId = id;
                m_Step = STEP_SAVE;
            } else if (id == SUB_SCR_LOAD) {
                m_Step = STEP_LOAD;
                m_NextId = id;
            } else if (id == SUB_SCR_BACK) {
                if (m_HistoryNum == 1) {
                    m_Step = STEP_END;
                } else {
                    m_HistoryNum--;
                    m_Step = STEP_CHANGE;
                    m_NextId = m_History[m_HistoryNum];
                    m_History[m_HistoryNum] = SUB_SCR_NONE;
                    if (m_HistoryNum >= 3) {
                        if (m_History[m_HistoryNum - 1] == SUB_SCR_MAP) {
                            m_ShopEntrance.m_Mode = cSubScrShopEntrance::MODE_RETURN;
                        }
                    } else if (m_NextId == SUB_SCR_MAP) {
                        m_Map.m_Mode = cSubScrMap::MODE_CASINO;
                    }
                }
            } else if (id != m_Id) {
                m_Step = STEP_CHANGE;
                m_History[m_HistoryNum] = m_Id;
                m_HistoryMode[m_HistoryNum] = pScr->m_Mode;
                m_HistoryNum++;
                m_NextId = pScr->m_NextId;
                switch (m_NextId) {
                case SUB_SCR_SHOP_ENTRANCE:
                    m_ShopEntrance.m_Mode = cSubScrShopEntrance::MODE_RETURN;
                    break;
                case SUB_SCR_WAZA:
                    if (m_Id == SUB_SCR_SHOP_MAIN) {
                        m_Waza.m_Mode = cSubScrWaza::MODE_SHOP;
                    }
                    break;
                }
            }
        }
        break;
    case STEP_CHANGE:
        m_Flag |= FLAG_CHANGE;
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_FadeStep++;
        }
        if (Fade.isEnd()) {
            m_FadeStep = 0;
            m_Step = STEP_CHANGE_CLOSE;
        }
        break;
    case STEP_CHANGE_CLOSE:
        if (m_NextId == SUB_SCR_TITLE) {
            bitOnTop(&Sys.m_Flag584, cSys::NO584_SOFT_RESET);
        }
        if (pScr) {
            switch (m_Id) {
            case SUB_SCR_WAZA:
            case SUB_SCR_SHOP_MAIN:
                ((pl00 *)Getplayer())->SubscreenMode(0);
                m_Step = STEP_CHANGE_PL_WAIT;
                break;
            case SUB_SCR_TITLE:
                bitOnTop(&Sys.m_Flag584, cSys::NO584_SOFT_RESET);
                break;
            default:
                m_Step = STEP_OPEN;
                break;
            }
            pScr->close();
        }
        m_Id = m_NextId;
        break;
    case STEP_CHANGE_PL_WAIT:
        if (Getplayer()->m_Rno2 < 2) {
            m_Step = STEP_OPEN;
            bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
        }
        break;
    case STEP_END:
        if (m_Flag & FLAG_END_NO_FADE) {
            m_FadeStep = 0;
            m_Step = STEP_END_CLOSE;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.isEnd()) {
                m_FadeStep = 0;
                m_Step = STEP_END_CLOSE;
            }
        }
        break;
    case STEP_END_CLOSE:
        if (pScr) {
            if (m_Id == SUB_SCR_WAZA || m_Id == SUB_SCR_SHOP_MAIN) {
                ((pl00 *)Getplayer())->SubscreenMode(0);
            }
            pScr->close();
        }
        m_Id = SUB_SCR_NONE;
        Sys.m_StopFlag2 = m_StopFlag2;
        m_Step = STEP_END_FADE_IN;
        break;
    case STEP_END_FADE_IN:
        if (m_Flag & FLAG_END_NO_FADE_IN) {
            m_Step = STEP_NONE;
            bitOffTop(Sys.m_Flag5e4, cSys::NO5E4_SUB_SCR);
            Sys.m_StopFlag[0] = m_StopFlag;
            m_FadeStep = 0;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.m_Status != 0) {
                m_Step = STEP_NONE;
                bitOffTop(Sys.m_Flag5e4, cSys::NO5E4_SUB_SCR);
                Sys.m_StopFlag[0] = m_StopFlag;
                m_FadeStep = 0;
            }
        }
        break;
    case STEP_SAVE:
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_FadeStep++;
        }
        if (Fade.isEnd()) {
            if (pScr) {
                pScr->close();
            }
            m_Id = m_NextId;
            m_FadeStep = 0;
            m_Step = STEP_SAVE_MAIN;
        }
        break;
    case STEP_SAVE_MAIN:
        if (moveSave()) {
            m_Step = STEP_SAVE_END;
        }
        break;
    case STEP_SAVE_END:
        m_Id = SUB_SCR_MAP;
        m_Map.m_Mode = cSubScrMap::MODE_CASINO_SAVE;
        m_Step = STEP_OPEN;
        break;
    case STEP_LOAD:
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_FadeStep++;
        }
        if (Fade.isEnd()) {
            if (pScr) {
                pScr->close();
            }
            m_Id = m_NextId;
            m_FadeStep = 0;
            m_Step = STEP_LOAD_MAIN;
        }
        break;
    case STEP_LOAD_MAIN:
        if (moveLoad()) {
            m_Step = STEP_LOAD_END;
        }
        break;
    case STEP_LOAD_END:
        if (flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED)) {
            forceClose();
            SubScrOn(SUB_SCR_MAP, cSubScrMap::MODE_CASINO_SAVE, FLAG_START_NO_FADE | FLAG_END_NO_FADE_IN);
        } else {
            m_Id = SUB_SCR_OPTION;
        }
        m_Step = STEP_OPEN;
        break;
    case STEP_MOVIE:
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_BgColor.rgba = Sys.m_BgColor;
            m_FadeStep++;
        }
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_LIGHT);
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        if (Fade.m_Status != 0) {
            break;
        }
        if (pScr) {
            pScr->close();
        }
        m_Id = m_NextId;
        m_FadeStep = 0;
        m_Step = STEP_MOVIE_MAIN;
        /* fall through */
    case STEP_MOVIE_MAIN:
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_LIGHT);
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        if (moveMovie()) {
            m_Step = STEP_MOVIE_END;
        }
        break;
    case STEP_MOVIE_END:
        Set_bg_mode(BG_MODE_COLOR, m_BgColor.c.r, m_BgColor.c.g, m_BgColor.c.b);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_LIGHT);
        forceClose();
        SubScrOn(SUB_SCR_BONUS, 0, 0);
        m_Step = STEP_OPEN;
        break;
    }
    moveFade();
    if (bitCkTop(&Sys.m_Flag584, cSys::NO584_SEPIA)) {
        ScrDraw->clearZ(OT_TYPE_6, 5);
    }
}

void cSubScr::trans() {
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_GAME)) {
        return;
    }
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_SUB_SCR)) {
        return;
    }
    transFade();
    cSubScrBase *pScr = getScreen();
    if (pScr && !pScr->m_Hidden) {
        switch (m_Step) {
        case STEP_FADE_IN:
        case STEP_MAIN:
        case STEP_CHANGE:
        case STEP_END:
        case STEP_SAVE:
        case STEP_LOAD:
        case STEP_MOVIE:
            pScr->trans();
            break;
        }
    }
}

void cSubScr::moveFade() {
    if (m_FadeStep == FADE_STEP_CLEAR) {
        return;
    }
    if (m_FadeStep == FADE_STEP_DARK) {
        return;
    }
    if (m_FadeStep == FADE_STEP_IN) {
        m_FadeColor.rgba = (m_FadeColor.rgba & 0xFFFFFF) | ((int)((f32)m_FadeCount / FADE_COLOR_FRAME * 128.0f) << 24);
        if (m_FadeCount == FADE_COLOR_FRAME) {
            m_FadeStep = FADE_STEP_CLEAR;
        }
    }
    if (m_FadeStep == FADE_STEP_OUT) {
        m_FadeColor.rgba = (m_FadeColor.rgba & 0xFFFFFF) | ((int)((1.0f - (f32)m_FadeCount / FADE_COLOR_FRAME) * 128.0f) << 24);
        if (m_FadeCount == FADE_COLOR_FRAME) {
            m_FadeStep = FADE_STEP_DARK;
        }
    }
    m_FadeCount++;
}

void cSubScr::transFade() {
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    pos[0].set(-1.0f, -1.0f, 0.0f, 1.0f);
    pos[1].set(513.0f, -1.0f, 0.0f, 1.0f);
    pos[2].set(-1.0f, 449.0f, 0.0f, 1.0f);
    pos[3].set(513.0f, 449.0f, 0.0f, 1.0f);
    GP_POLY4_WORK *p = Gp_draw_poly4((const f32 (*)[4])pos, m_FadeColor.rgba, 1, &info, OT_TYPE_6, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    getScrDraw()->drawInit();
    getScrDraw()->m_OtType = OT_TYPE_7;
    getScrDraw()->m_OtNo = 1;
}

bool cSubScr::moveSave() {
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_E3) || bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_SAVE) || flagTest(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP)) {
        return true;
    }
    switch (m_SubStep) {
    case 0:
        SaveLoad->openSave(SAVE_POINT_0);
        m_SubStep++;
    case 1:
        if (bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_SAVE_LOAD)) {
            return false;
        }
        break;
    }
    bitOffTop(&Sys.m_Flag584, cSys::NO584_LOAD_DATA);
    m_SubStep = 0;
    return true;
}

bool cSubScr::moveLoad() {
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_E3) || bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_SAVE) || flagTest(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP)) {
        return true;
    }
    switch (m_SubStep) {
    case 0:
        SaveLoad->openLoad();
        m_SubStep++;
    case 1:
        if (bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_SAVE_LOAD)) {
            return false;
        }
        break;
    }
    bitOffTop(&Sys.m_Flag584, cSys::NO584_LOAD_DATA);
    m_SubStep = 0;
    return true;
}

bool cSubScr::moveMovie() {
    static u32 movieId;
    static int movieWait;
    switch (m_SubStep) {
    case 0: {
        int no = m_Bonus.m_MovieNo + 2;
        KeyStop();
        Snd.BattleBgmAllPause(1.0f);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EM);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_OM);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EFFECT);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_MESSAGE);
        bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_COCKPIT);
        movieId = Movie.Start(no, false);
        int &wait = movieWait; /* FAKE: the reference; without it the code has the same instructions, but not all at their place */
        wait = 5;
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
        m_SubStep++;
    }
    case 1:
        if (--movieWait > 0) {
            return false;
        }
        Movie.PauseOff(movieId);
        m_SubStep++;
    case 2:
        if (Movie.GetStatus(movieId) != cMovie::STATUS_NONE) {
            return false;
        }
        Movie.Stop(movieId);
        Snd.BattleBgmAllPauseOff(20.0f);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_EM);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_OM);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_EFFECT);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_MESSAGE);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_COCKPIT);
        bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_KEY);
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 0);
        m_SubStep = 0;
        break;
    }
    return true;
}

cSubScrBase *cSubScr::getScreen() {
    return search(m_Id);
}

void cSubScr::finish() {
    forceClose();
}

cSubScr::cSubScr() {
}

static cSubScr SubScrWork;
cSubScr *SubScr = &SubScrWork;
