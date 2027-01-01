#include <new>

#include "BlackJack.h"
#include "cDvd.h"
#include "cIDManager.h"
#include "gp.h"
#include "memory.h"
#include "packet.h"

BlackJackId::BlackJackId() : field_0x0000(0) {
}

void BlackJackId::Initialize() {
    char path[64];
    u32 *pData;
    IDManager->getLocalFileName(path, "idblackjack", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (id == 0) {
        return;
    }
    Dvd.CheckWait(id);
    IDSys->pManager->setIDData((eIdData)ID_DATA_NO, pData);
    m_Id.initialize((eIdData)ID_DATA_NO, ID_NO_NONE);
    m_Id.restartAnim();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    m_Work[WORK_BACK].SetDisp(false);
    SetBet(0);
    SetGold(0);
    SetDealerPoint(0);
    SetPlayerPoint(0);
    SetDefaultDisp();
}

void BlackJackId::Release() {
    m_Id.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_NO);
}

void BlackJackId::Move() {
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void BlackJackId::Trans() {
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    cVec from;
    cVec to;
    from = cVec(-1.0f, -1.0f, 0.0f);
    to = cVec(513.0f, 448.0f, 0.0f);
    u32 *pTex = getIDManager()->getTexAddr((eIdData)ID_DATA_NO, CARD_GAME_TEX_BACK);
    pos[0].set(from.x, from.y, 0.0f, 1.0f);
    pos[1].set(to.x, from.y, 0.0f, 1.0f);
    pos[2].set(from.x, to.y, 0.0f, 1.0f);
    pos[3].set(to.x, to.y, 0.0f, 1.0f);
    info.m_Uv[0] = 0.0f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 1.0f;
    info.m_Uv[3] = 0.875f;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, ID_COLOR_DEFAULT, 1, pTex, getStencilCockpitAddr(), 0x1CF0, &info, OT_TYPE_0, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    m_Id.trans();
}

void BlackJackId::SetDisp(int no, bool isDisp) {
    if (isDisp) {
        if (no == WORK_ALL) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_BACK) {
                    m_Work[i].SetDisp(true);
                }
            }
        } else if (no != WORK_BACK) {
            m_Work[no].SetDisp(true);
        }
    } else {
        if (no == WORK_ALL) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_BACK) {
                    m_Work[i].SetDisp(false);
                }
            }
        } else if (no != WORK_BACK) {
            m_Work[no].SetDisp(false);
        }
    }
}

void BlackJackId::SetDefaultDisp() {
    SetDisp(WORK_ALL, false);
    SetDisp(WORK_BET_NAME, true);
    SetDisp(WORK_BET_NO, true);
    SetDisp(WORK_GOLD_NAME, true);
    SetDisp(WORK_GOLD_NO, true);
    SetDisp(WORK_MAX_BET, true);
    SetDisp(WORK_BET, true);
    SetDisp(WORK_DEAL_OFF, true);
    SetDisp(WORK_EXIT, true);
    SetDisp(WORK_TITLE, true);
}

void BlackJackId::SetBetState(u8 state) {
    switch (state) {
    case STATE_LIGHT:
        SetDisp(WORK_BET_LIGHT, true);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, true);
        break;
    case STATE_ON:
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, true);
        break;
    case STATE_OFF:
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, false);
        SetDisp(WORK_BET_OFF, true);
        break;
    }
}

void BlackJackId::SetMaxBetState(u8 state) {
    switch (state) {
    case STATE_LIGHT:
        SetDisp(WORK_MAX_BET_LIGHT, true);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, true);
        break;
    case STATE_ON:
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, true);
        break;
    case STATE_OFF:
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, false);
        SetDisp(WORK_MAX_BET_OFF, true);
        break;
    }
}

void BlackJackId::SetDealState(u8 state) {
    switch (state) {
    case STATE_LIGHT:
        SetDisp(WORK_DEAL_LIGHT, true);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    case STATE_ON:
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    case STATE_OFF:
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, false);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    }
}

void BlackJackId::SetExitDisp(bool isLight) {
    SetDisp(WORK_EXIT_LIGHT, isLight);
    SetDisp(WORK_EXIT, true);
}

void BlackJackId::SetHitDisp(bool isLight) {
    SetDisp(WORK_HIT_LIGHT, isLight);
    SetDisp(WORK_HIT, true);
}

void BlackJackId::SetStandDisp(bool isLight) {
    SetDisp(WORK_STAND_LIGHT, isLight);
    SetDisp(WORK_STAND, true);
}

void BlackJackId::SetDoubleState(u8 state) {
    switch (state) {
    case STATE_LIGHT:
        SetDisp(WORK_DOUBLE_LIGHT, true);
        SetDisp(WORK_DOUBLE, true);
        SetDisp(WORK_DOUBLE_OFF, true);
        break;
    case STATE_ON:
        SetDisp(WORK_DOUBLE_LIGHT, false);
        SetDisp(WORK_DOUBLE, true);
        SetDisp(WORK_DOUBLE_OFF, true);
        break;
    case STATE_OFF:
        SetDisp(WORK_DOUBLE_LIGHT, false);
        SetDisp(WORK_DOUBLE, false);
        SetDisp(WORK_DOUBLE_OFF, true);
        break;
    }
}

void BlackJackId::SetBet(int bet) {
    m_Work[WORK_BET_NO].SetNumber(bet);
}

void BlackJackId::SetGold(int gold) {
    m_Work[WORK_GOLD_NO].SetNumber(gold);
}

void BlackJackId::SetBetBlink(bool isBlink) {
    if (isBlink) {
        COL from;
        COL to;
        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        m_Work[WORK_BET_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_BET_LIGHT].ResetColorAnim();
    }
}

void BlackJackId::SetMaxBetBlink(bool isBlink) {
    if (isBlink) {
        COL from;
        COL to;
        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        m_Work[WORK_MAX_BET_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_MAX_BET_LIGHT].ResetColorAnim();
    }
}

void BlackJackId::SetDealBlink(bool isBlink) {
    if (isBlink) {
        COL from;
        COL to;
        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        m_Work[WORK_DEAL_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_DEAL_LIGHT].ResetColorAnim();
    }
}

void BlackJackId::SetExitBlink(bool isBlink) {
    if (isBlink) {
        COL from;
        COL to;
        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        m_Work[WORK_EXIT_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_EXIT_LIGHT].ResetColorAnim();
    }
}

void BlackJackId::SetHitBlink(bool isBlink) {
    if (isBlink) {
        COL from;
        COL to;
        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        m_Work[WORK_HIT_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_HIT_LIGHT].ResetColorAnim();
    }
}

void BlackJackId::SetStandBlink(bool isBlink) {
    if (isBlink) {
        COL from;
        COL to;
        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        m_Work[WORK_STAND_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_STAND_LIGHT].ResetColorAnim();
    }
}

void BlackJackId::SetDoubleBlink(bool isBlink) {
    if (isBlink) {
        COL from;
        COL to;
        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        m_Work[WORK_DOUBLE_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_DOUBLE_LIGHT].ResetColorAnim();
    }
}

void BlackJackId::SetBetMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_BET_LIGHT].SetOffsetPosX(-320);
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, false);
        SetDisp(WORK_BET_OFF, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_BET_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, false);
        break;
    case MOVE_IN:
        m_Work[WORK_BET_LIGHT].SetMoveOffsetPosX(-320, 0, MOVE_FRAMES);
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, false);
        break;
    case MOVE_AWAY:
        m_Work[WORK_BET_LIGHT].SetMoveOffsetPosX(0, -320, MOVE_FRAMES);
        break;
    }
}

void BlackJackId::SetMaxBetMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_MAX_BET_LIGHT].SetOffsetPosX(-320);
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, false);
        SetDisp(WORK_MAX_BET_OFF, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_MAX_BET_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, false);
        break;
    case MOVE_IN:
        m_Work[WORK_MAX_BET_LIGHT].SetMoveOffsetPosX(-320, 0, MOVE_FRAMES);
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, false);
        break;
    case MOVE_AWAY:
        m_Work[WORK_MAX_BET_LIGHT].SetMoveOffsetPosX(0, -320, MOVE_FRAMES);
        break;
    }
}

void BlackJackId::SetDealMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_DEAL_LIGHT].SetOffsetPosX(-320);
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, false);
        SetDisp(WORK_DEAL_OFF, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_DEAL_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, false);
        break;
    case MOVE_IN:
        m_Work[WORK_DEAL_LIGHT].SetMoveOffsetPosX(-320, 0, MOVE_FRAMES);
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, false);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_DEAL_LIGHT].SetMoveOffsetPosX(0, -320, MOVE_FRAMES);
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    }
}

void BlackJackId::SetExitMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_EXIT_LIGHT].SetOffsetPosY(70);
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_EXIT_LIGHT].SetOffsetPosY(0);
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, true);
        break;
    case MOVE_IN:
        m_Work[WORK_EXIT_LIGHT].SetMoveOffsetPosY(70, 0, MOVE_FRAMES);
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_EXIT_LIGHT].SetMoveOffsetPosY(0, 70, MOVE_FRAMES);
        break;
    }
}

void BlackJackId::SetHitMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_HIT_LIGHT].SetOffsetPosX(-320);
        break;
    case MOVE_STAY:
        m_Work[WORK_HIT_LIGHT].SetOffsetPosX(0);
        break;
    case MOVE_IN:
        m_Work[WORK_HIT_LIGHT].SetMoveOffsetPosX(-320, 0, MOVE_FRAMES);
        break;
    case MOVE_AWAY:
        m_Work[WORK_HIT_LIGHT].SetMoveOffsetPosX(0, -320, MOVE_FRAMES);
        break;
    }
    SetDisp(WORK_HIT_LIGHT, false);
    SetDisp(WORK_HIT, move != MOVE_OUT);
}

void BlackJackId::SetStandMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_STAND_LIGHT].SetOffsetPosX(-320);
        break;
    case MOVE_STAY:
        m_Work[WORK_STAND_LIGHT].SetOffsetPosX(0);
        break;
    case MOVE_IN:
        m_Work[WORK_STAND_LIGHT].SetMoveOffsetPosX(-320, 0, MOVE_FRAMES);
        break;
    case MOVE_AWAY:
        m_Work[WORK_STAND_LIGHT].SetMoveOffsetPosX(0, -320, MOVE_FRAMES);
        break;
    }
    SetDisp(WORK_STAND_LIGHT, false);
    SetDisp(WORK_STAND, move != MOVE_OUT);
}

void BlackJackId::SetDoubleMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_DOUBLE_LIGHT].SetOffsetPosY(70);
        SetDisp(WORK_DOUBLE_LIGHT, false);
        SetDisp(WORK_DOUBLE, false);
        SetDisp(WORK_DOUBLE_OFF, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_DOUBLE_LIGHT].SetOffsetPosY(0);
        break;
    case MOVE_IN:
        m_Work[WORK_DOUBLE_LIGHT].SetMoveOffsetPosY(70, 0, MOVE_FRAMES);
        SetDisp(WORK_DOUBLE_LIGHT, false);
        SetDisp(WORK_DOUBLE, true);
        SetDisp(WORK_DOUBLE_OFF, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_DOUBLE_LIGHT].SetMoveOffsetPosY(0, 70, MOVE_FRAMES);
        break;
    case MOVE_IN_OFF:
        m_Work[WORK_DOUBLE_LIGHT].SetMoveOffsetPosY(70, 0, MOVE_FRAMES);
        SetDisp(WORK_DOUBLE_LIGHT, false);
        SetDisp(WORK_DOUBLE, false);
        SetDisp(WORK_DOUBLE_OFF, true);
        break;
    }
}

void BlackJackId::SetWinMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_WIN].SetOffsetPosX(-450);
        SetDisp(WORK_WIN, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_WIN].SetOffsetPosX(0);
        SetDisp(WORK_WIN, true);
        break;
    case MOVE_IN:
        m_Work[WORK_WIN].SetMoveOffsetPosX(-450, 0, RESULT_FRAMES);
        SetDisp(WORK_WIN, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_WIN].SetMoveOffsetPosX(0, 450, RESULT_FRAMES);
        SetDisp(WORK_WIN, true);
        break;
    case MOVE_FADE: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x80;
        m_Work[WORK_WIN].SetColorAnimNormal(from, to, 8);
        m_Work[WORK_WIN].SetOffsetPosX(0);
        SetDisp(WORK_WIN, true);
        break;
    }
    }
}

void BlackJackId::SetLoseMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_LOSE].SetOffsetPosX(-450);
        SetDisp(WORK_LOSE, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_LOSE].SetOffsetPosX(0);
        SetDisp(WORK_LOSE, true);
        break;
    case MOVE_IN:
        m_Work[WORK_LOSE].SetMoveOffsetPosX(-450, 0, RESULT_FRAMES);
        SetDisp(WORK_LOSE, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_LOSE].SetMoveOffsetPosX(0, 450, RESULT_FRAMES);
        SetDisp(WORK_LOSE, true);
        break;
    case MOVE_FADE: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x80;
        m_Work[WORK_LOSE].SetColorAnimNormal(from, to, 8);
        m_Work[WORK_LOSE].SetOffsetPosX(0);
        SetDisp(WORK_LOSE, true);
        break;
    }
    }
}

void BlackJackId::SetDrawMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_DRAW].SetOffsetPosX(-450);
        SetDisp(WORK_DRAW, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_DRAW].SetOffsetPosX(0);
        SetDisp(WORK_DRAW, true);
        break;
    case MOVE_IN:
        m_Work[WORK_DRAW].SetMoveOffsetPosX(-450, 0, RESULT_FRAMES);
        SetDisp(WORK_DRAW, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_DRAW].SetMoveOffsetPosX(0, 450, RESULT_FRAMES);
        SetDisp(WORK_DRAW, true);
        break;
    case MOVE_FADE: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x80;
        m_Work[WORK_DRAW].SetColorAnimNormal(from, to, 8);
        m_Work[WORK_DRAW].SetOffsetPosX(0);
        SetDisp(WORK_DRAW, true);
        break;
    }
    }
}

void BlackJackId::SetBlackJackMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_BLACK_JACK].SetOffsetPosX(-450);
        SetDisp(WORK_BLACK_JACK, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_BLACK_JACK].SetOffsetPosX(0);
        SetDisp(WORK_BLACK_JACK, true);
        break;
    case MOVE_IN:
        m_Work[WORK_BLACK_JACK].SetMoveOffsetPosX(-450, 0, RESULT_FRAMES);
        SetDisp(WORK_BLACK_JACK, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_BLACK_JACK].SetMoveOffsetPosX(0, 450, RESULT_FRAMES);
        SetDisp(WORK_BLACK_JACK, true);
        break;
    case MOVE_FADE: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x80;
        m_Work[WORK_BLACK_JACK].SetColorAnimNormal(from, to, 8);
        m_Work[WORK_BLACK_JACK].SetOffsetPosX(0);
        SetDisp(WORK_BLACK_JACK, true);
        break;
    }
    }
}

void BlackJackId::SetFiveCardMove(u16 move) {
    switch (move) {
    case MOVE_OUT:
    default:
        m_Work[WORK_FIVE_CARD].SetOffsetPosX(-450);
        SetDisp(WORK_FIVE_CARD, false);
        break;
    case MOVE_STAY:
        m_Work[WORK_FIVE_CARD].SetOffsetPosX(0);
        SetDisp(WORK_FIVE_CARD, true);
        break;
    case MOVE_IN:
        m_Work[WORK_FIVE_CARD].SetMoveOffsetPosX(-450, 0, RESULT_FRAMES);
        SetDisp(WORK_FIVE_CARD, true);
        break;
    case MOVE_AWAY:
        m_Work[WORK_FIVE_CARD].SetMoveOffsetPosX(0, 450, RESULT_FRAMES);
        SetDisp(WORK_FIVE_CARD, true);
        break;
    case MOVE_FADE: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x80;
        m_Work[WORK_FIVE_CARD].SetColorAnimNormal(from, to, 8);
        m_Work[WORK_FIVE_CARD].SetOffsetPosX(0);
        SetDisp(WORK_FIVE_CARD, true);
        break;
    }
    }
}

void BlackJackId::SetPlayerPointDisp(bool isDisp) {
    SetDisp(WORK_PLAYER_POINT_NAME, isDisp);
    SetDisp(WORK_PLAYER_POINT, isDisp);
}

void BlackJackId::SetDealerPointDisp(bool isDisp) {
    SetDisp(WORK_DEALER_POINT_NAME, isDisp);
    SetDisp(WORK_DEALER_POINT, isDisp);
}

void BlackJackId::SetDealerPoint(int point) {
    m_Work[WORK_DEALER_POINT].SetNumber(point);
}

void BlackJackId::SetPlayerPoint(int point) {
    m_Work[WORK_PLAYER_POINT].SetNumber(point);
}

void BlackJackId::SetFilter(u8 state) {
    switch (state) {
    case FILTER_OFF:
        m_Work[WORK_FILTER].ResetColorAnim();
        SetDisp(WORK_FILTER, false);
        break;
    case FILTER_IN: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x40;
        m_Work[WORK_FILTER].SetColorAnimNormal(from, to, 2);
        SetDisp(WORK_FILTER, true);
        break;
    }
    case FILTER_AWAY: {
        COL to;
        to.r = to.g = to.b = 0x80;
        to.a = 0;
        m_Work[WORK_FILTER].SetColorAnimNormal(to, 2);
        SetDisp(WORK_FILTER, true);
        break;
    }
    }
}

void BlackJackId::SetPlayerBustDisp(bool isDisp) {
    SetDisp(WORK_PLAYER_BUST, isDisp);
}

void BlackJackId::SetPlayerBlackJackDisp(bool isDisp) {
    SetDisp(WORK_PLAYER_BLACK_JACK, isDisp);
    SetDisp(WORK_PLAYER_BLACK_JACK + 1, isDisp);
}

void BlackJackId::SetPlayerFiveCardDisp(bool isDisp) {
    SetDisp(WORK_PLAYER_FIVE_CARD, isDisp);
    SetDisp(WORK_PLAYER_FIVE_CARD + 1, isDisp);
}

void BlackJackId::SetDealerBustDisp(bool isDisp) {
    SetDisp(WORK_DEALER_BUST, isDisp);
}

void BlackJackId::SetDealerBlackJackDisp(bool isDisp) {
    SetDisp(WORK_DEALER_BLACK_JACK, isDisp);
    SetDisp(WORK_DEALER_BLACK_JACK + 1, isDisp);
}

void BlackJackId::SetDealerFiveCardDisp(bool isDisp) {
    SetDisp(WORK_DEALER_FIVE_CARD, isDisp);
    SetDisp(WORK_DEALER_FIVE_CARD + 1, isDisp);
}

void BlackJackId::SetBetFront(bool isFront) {
    if (isFront) {
        m_Work[WORK_BET_NAME].SetLayer(LAYER_FRONT);
        m_Work[WORK_BET_NO].SetLayer(LAYER_FRONT + 1);
    } else {
        m_Work[WORK_BET_NAME].ResetLayer();
        m_Work[WORK_BET_NO].ResetLayer();
    }
}

void BlackJackId::SetGoldFront(bool isFront) {
    if (isFront) {
        m_Work[WORK_GOLD_NAME].SetLayer(LAYER_FRONT);
        m_Work[WORK_GOLD_NO].SetLayer(LAYER_FRONT + 1);
    } else {
        m_Work[WORK_GOLD_NAME].ResetLayer();
        m_Work[WORK_GOLD_NO].ResetLayer();
    }
}
