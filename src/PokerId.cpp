#include <new>

#include "PokerId.h"
#include "CardGame.h"
#include "cDvd.h"
#include "cIDManager.h"
#include "gp.h"
#include "memory.h"
#include "packet.h"
#include "Sys.h"

PokerGameId::PokerGameId() : field_0x0000(0) {
}

void PokerGameId::Initialize() {
    m_Id.initialize((eIdData)PokerId::ID_DATA_NO, (eIdNo)PokerId::ID_NO_GAME);
    m_Id.restartAnim();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    m_Work[WORK_BACK].SetDisp(false);
    SetBet(0);
    SetGold(0);
}

void PokerGameId::Release() {
    m_Id.release();
}

void PokerGameId::Move() {
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void PokerGameId::Trans() {
    m_Id.trans();
}

void PokerGameId::SetBet(int bet) {
    m_Work[WORK_BET_NO].SetNumber(bet);
}

void PokerGameId::SetGold(int gold) {
    m_Work[WORK_GOLD_NO].SetNumber(gold);
}

void PokerGameId::SetDisp(int no, bool isDisp) {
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

void PokerGameId::SetDefaultDisp() {
    SetDisp(WORK_ALL, false);
    SetDisp(WORK_TITLE, true);
    SetDisp(WORK_PACK, true);
    SetDisp(WORK_BET, true);
    SetDisp(WORK_MAX_BET, true);
    SetDisp(WORK_DEAL_OFF, true);
    SetDisp(WORK_EXIT, true);
    SetDisp(WORK_GOLD_NAME, true);
    SetDisp(WORK_GOLD_NO, true);
    SetDisp(WORK_BET_NAME, true);
    SetDisp(WORK_BET_NO, true);
    SetDisp(WORK_TABLE, true);
    SetDisp(WORK_HAND_NAME, true);
    SetDisp(WORK_HAND_NAME + 1, true);
    SetDisp(WORK_HAND_NAME + 2, true);
    SetDisp(WORK_HAND_NAME + 3, true);
    SetDisp(WORK_HAND_NAME + 4, true);
    SetDisp(WORK_HAND_NAME + 5, true);
    SetDisp(WORK_HAND_NAME + 6, true);
    SetDisp(WORK_HAND_NAME + 7, true);
    SetDisp(WORK_PRIZE, true);
    SetDisp(WORK_PRIZE + 1, true);
    SetDisp(WORK_PRIZE + 2, true);
    SetDisp(WORK_PRIZE + 3, true);
    SetDisp(WORK_PRIZE + 4, true);
    SetDisp(WORK_PRIZE + 5, true);
    SetDisp(WORK_PRIZE + 6, true);
    SetDisp(WORK_PRIZE + 7, true);
    SetDisp(WORK_PRIZE_OFF, true);
    SetDisp(WORK_PRIZE_OFF + 1, true);
    SetDisp(WORK_PRIZE_OFF + 2, true);
    SetDisp(WORK_PRIZE_OFF + 3, true);
    SetDisp(WORK_PRIZE_OFF + 4, true);
    SetDisp(WORK_PRIZE_OFF + 5, true);
    SetDisp(WORK_PRIZE_OFF + 6, true);
    SetDisp(WORK_PRIZE_OFF + 7, true);
}

void PokerGameId::SetPrizeOffDisp(bool isDisp) {
    SetDisp(WORK_PRIZE_OFF, isDisp);
    SetDisp(WORK_PRIZE_OFF + 1, isDisp);
    SetDisp(WORK_PRIZE_OFF + 2, isDisp);
    SetDisp(WORK_PRIZE_OFF + 3, isDisp);
    SetDisp(WORK_PRIZE_OFF + 4, isDisp);
    SetDisp(WORK_PRIZE_OFF + 5, isDisp);
    SetDisp(WORK_PRIZE_OFF + 6, isDisp);
    SetDisp(WORK_PRIZE_OFF + 7, isDisp);
}

void PokerGameId::SetPrize(u16 hand, int prize) {
    if (hand < PRIZE_NUM) {
        int work[PRIZE_NUM] = {
            WORK_PRIZE, WORK_PRIZE + 1, WORK_PRIZE + 2, WORK_PRIZE + 3,
            WORK_PRIZE + 4, WORK_PRIZE + 5, WORK_PRIZE + 6, WORK_PRIZE + 7
        };
        m_Work[work[hand]].SetNumber(prize);
    }
}

void PokerGameId::SetResultPrize(int prize) {
    m_Work[WORK_RESULT_PRIZE].SetNumber(prize);
    if (prize < 1000) {
        m_Work[WORK_RESULT_PRIZE].SetOffsetPosX(-41);
    } else if (prize < 10000) {
        m_Work[WORK_RESULT_PRIZE].SetOffsetPosX(-28);
    } else if (prize < 100000) {
        m_Work[WORK_RESULT_PRIZE].SetOffsetPosX(-13);
    } else {
        m_Work[WORK_RESULT_PRIZE].SetOffsetPosX(0);
    }
}

void PokerGameId::SetBetState(u8 state) {
    switch (state) {
    case POKER_STATE_LIGHT:
        SetDisp(WORK_BET_LIGHT, true);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, true);
        break;
    case POKER_STATE_ON:
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, true);
        break;
    case POKER_STATE_OFF:
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, false);
        SetDisp(WORK_BET_OFF, true);
        break;
    }
}

void PokerGameId::SetMaxBetState(u8 state) {
    switch (state) {
    case POKER_STATE_LIGHT:
        SetDisp(WORK_MAX_BET_LIGHT, true);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, true);
        break;
    case POKER_STATE_ON:
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, true);
        break;
    case POKER_STATE_OFF:
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, false);
        SetDisp(WORK_MAX_BET_OFF, true);
        break;
    }
}

void PokerGameId::SetDealState(u8 state) {
    switch (state) {
    case POKER_STATE_LIGHT:
        SetDisp(WORK_DEAL_LIGHT, true);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    case POKER_STATE_ON:
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    case POKER_STATE_OFF:
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, false);
        SetDisp(WORK_DEAL_OFF, true);
        break;
    }
}

void PokerGameId::SetExitState(u8 state) {
    switch (state) {
    case POKER_STATE_LIGHT:
        SetDisp(WORK_EXIT_LIGHT, true);
        SetDisp(WORK_EXIT, true);
        SetDisp(WORK_EXIT_OFF, true);
        break;
    case POKER_STATE_ON:
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, true);
        SetDisp(WORK_EXIT_OFF, true);
        break;
    case POKER_STATE_OFF:
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, false);
        SetDisp(WORK_EXIT_OFF, true);
        break;
    }
}

void PokerGameId::SetMarkDisp(u8 card, bool isDisp) {
    if (card < CARD_NUM) {
        int work[CARD_NUM] = {WORK_MARK, WORK_MARK + 1, WORK_MARK + 2, WORK_MARK + 3, WORK_MARK + 4};
        SetDisp(work[card], isDisp);
    }
}

/* GUESS: the game shows only its table */
void PokerGameId::SetCardFrameDisp(u8 card, bool isDisp) {
    if (card < CARD_NUM) {
        int work[CARD_NUM] = {
            WORK_CARD_FRAME, WORK_CARD_FRAME + 1, WORK_CARD_FRAME + 2, WORK_CARD_FRAME + 3, WORK_CARD_FRAME + 4
        };
        SetDisp(work[card], isDisp);
    }
}

void PokerGameId::SetBetBlink(bool isBlink) {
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

void PokerGameId::SetMaxBetBlink(bool isBlink) {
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

void PokerGameId::SetDealBlink(bool isBlink) {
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

void PokerGameId::SetExitBlink(bool isBlink) {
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

void PokerGameId::SetHoldState(u8 card, u8 state) {
    if (card < CARD_NUM) {
        int work[CARD_NUM][2] = {
            {WORK_HOLD_LIGHT, WORK_HOLD_LIGHT + 1},
            {WORK_HOLD_LIGHT + 2, WORK_HOLD_LIGHT + 3},
            {WORK_HOLD_LIGHT + 4, WORK_HOLD_LIGHT + 5},
            {WORK_HOLD_LIGHT + 6, WORK_HOLD_LIGHT + 7},
            {WORK_HOLD_LIGHT + 8, WORK_HOLD_LIGHT + 9}
        };
        switch (state) {
        case HOLD_NONE:
            SetDisp(work[card][0], false);
            SetDisp(work[card][1], false);
            break;
        case HOLD_OFF:
            SetDisp(work[card][0], false);
            SetDisp(work[card][1], true);
            break;
        case HOLD_ON:
            SetDisp(work[card][0], true);
            SetDisp(work[card][1], false);
            break;
        }
    }
}

void PokerGameId::SetCursorDisp(u8 card, bool isDisp) {
    if (card < CARD_NUM) {
        int framePos[CARD_NUM][2] = {{63, 195}, {159, 195}, {255, 195}, {352, 195}, {448, 195}};
        int cursorPos[CARD_NUM][2] = {{25, 283}, {121, 283}, {215, 283}, {313, 283}, {408, 283}};
        m_Work[WORK_CURSOR].SetLocalPosXY(cursorPos[card][0], cursorPos[card][1]);
        m_Work[WORK_CURSOR_FRAME].SetLocalPosXY(framePos[card][0], framePos[card][1]);
        SetDisp(WORK_CURSOR, isDisp);
        SetDisp(WORK_CURSOR_FRAME, isDisp);
    }
}

void PokerGameId::SetCursorMove(bool isMove) {
    if (isMove) {
        m_Work[WORK_CURSOR].SetMoveOffsetPosXSin(4, 8);
    } else {
        m_Work[WORK_CURSOR].ResetMoveOffsetPos();
    }
}

void PokerGameId::SetBetMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_BET_LIGHT].SetOffsetPosX(250);
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, false);
        SetDisp(WORK_BET_OFF, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_BET_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, false);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_BET_LIGHT].SetMoveOffsetPosX(250, 0, MOVE_FRAMES);
        SetDisp(WORK_BET_LIGHT, false);
        SetDisp(WORK_BET, true);
        SetDisp(WORK_BET_OFF, false);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_BET_LIGHT].SetMoveOffsetPosX(0, 250, MOVE_FRAMES);
        break;
    }
}

void PokerGameId::SetMaxBetMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_MAX_BET_LIGHT].SetOffsetPosX(250);
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, false);
        SetDisp(WORK_MAX_BET_OFF, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_MAX_BET_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, false);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_MAX_BET_LIGHT].SetMoveOffsetPosX(250, 0, MOVE_FRAMES);
        SetDisp(WORK_MAX_BET_LIGHT, false);
        SetDisp(WORK_MAX_BET, true);
        SetDisp(WORK_MAX_BET_OFF, false);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_MAX_BET_LIGHT].SetMoveOffsetPosX(0, 250, MOVE_FRAMES);
        break;
    }
}

void PokerGameId::SetDealMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_DEAL_LIGHT].SetOffsetPosX(250);
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, false);
        SetDisp(WORK_DEAL_OFF, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_DEAL_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, false);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_DEAL_LIGHT].SetMoveOffsetPosX(250, 0, MOVE_FRAMES);
        SetDisp(WORK_DEAL_LIGHT, false);
        SetDisp(WORK_DEAL, true);
        SetDisp(WORK_DEAL_OFF, false);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_DEAL_LIGHT].SetMoveOffsetPosX(0, 250, MOVE_FRAMES);
        break;
    }
}

void PokerGameId::SetExitMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_EXIT_LIGHT].SetOffsetPosX(250);
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, false);
        SetDisp(WORK_EXIT_OFF, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_EXIT_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, true);
        SetDisp(WORK_EXIT_OFF, false);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_EXIT_LIGHT].SetMoveOffsetPosX(250, 0, MOVE_FRAMES);
        SetDisp(WORK_EXIT_LIGHT, false);
        SetDisp(WORK_EXIT, true);
        SetDisp(WORK_EXIT_OFF, false);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_EXIT_LIGHT].SetMoveOffsetPosX(0, 250, MOVE_FRAMES);
        break;
    }
}

void PokerGameId::SetTitleMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_TITLE].SetOffsetPosY(-70);
        SetDisp(WORK_TITLE, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_TITLE].SetOffsetPosY(0);
        SetDisp(WORK_TITLE, true);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_TITLE].SetMoveOffsetPosY(-70, 0, MOVE_FRAMES);
        SetDisp(WORK_TITLE, true);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_TITLE].SetMoveOffsetPosY(0, -70, MOVE_FRAMES);
        SetDisp(WORK_TITLE, true);
        break;
    }
}

void PokerGameId::SetBetNoMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_BET_NAME].SetOffsetPosY(70);
        SetDisp(WORK_BET_NAME, false);
        SetDisp(WORK_BET_NO, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_BET_NAME].SetOffsetPosY(0);
        SetDisp(WORK_BET_NAME, true);
        SetDisp(WORK_BET_NO, true);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_BET_NAME].SetMoveOffsetPosY(70, 0, MOVE_FRAMES);
        SetDisp(WORK_BET_NAME, true);
        SetDisp(WORK_BET_NO, true);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_BET_NAME].SetMoveOffsetPosY(0, 70, MOVE_FRAMES);
        SetDisp(WORK_BET_NAME, true);
        SetDisp(WORK_BET_NO, true);
        break;
    }
}

void PokerGameId::SetResultMove(u8 hand, u8 move) {
    if (hand < PRIZE_NUM) {
        int work[PRIZE_NUM] = {
            WORK_RESULT_HAND, WORK_RESULT_HAND + 1, WORK_RESULT_HAND + 2, WORK_RESULT_HAND + 3,
            WORK_RESULT_HAND + 4, WORK_RESULT_HAND + 5, WORK_RESULT_HAND + 6, WORK_RESULT_HAND + 7
        };
        for (u32 i = 0; i < PRIZE_NUM; i++) {
            SetDisp(work[i], false);
        }
        SetDisp(WORK_RESULT, false);
        SetDisp(WORK_RESULT_PRIZE, false);
        switch (move) {
        case POKER_MOVE_OUT:
        default:
            m_Work[WORK_RESULT].SetOffsetPosX(-450);
            break;
        case POKER_MOVE_STAY:
            m_Work[WORK_RESULT].SetOffsetPosX(0);
            SetDisp(work[hand], true);
            SetDisp(WORK_RESULT, true);
            SetDisp(WORK_RESULT_PRIZE, true);
            break;
        case POKER_MOVE_IN:
            m_Work[WORK_RESULT].SetMoveOffsetPosX(-450, 0, MOVE_FRAMES);
            SetDisp(work[hand], true);
            SetDisp(WORK_RESULT, true);
            SetDisp(WORK_RESULT_PRIZE, true);
            break;
        case POKER_MOVE_AWAY:
            m_Work[WORK_RESULT].SetMoveOffsetPosX(0, 450, MOVE_FRAMES);
            SetDisp(work[hand], true);
            SetDisp(WORK_RESULT, true);
            SetDisp(WORK_RESULT_PRIZE, true);
            break;
        }
    }
}

void PokerGameId::SetTableMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_TABLE].SetOffsetPosX(-220);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_TABLE].SetOffsetPosX(0);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_TABLE].SetMoveOffsetPosX(-220, 0, MOVE_FRAMES);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_TABLE].SetMoveOffsetPosX(0, -220, MOVE_FRAMES);
        break;
    }
}

void PokerGameId::SetHandLight(u8 hand) {
    int work[PRIZE_NUM] = {
        WORK_HAND_NAME, WORK_HAND_NAME + 1, WORK_HAND_NAME + 2, WORK_HAND_NAME + 3,
        WORK_HAND_NAME + 4, WORK_HAND_NAME + 5, WORK_HAND_NAME + 6, WORK_HAND_NAME + 7
    };
    for (u32 i = 0; i < PRIZE_NUM; i++) {
        m_Work[work[i]].ResetColorAnim();
    }
    m_Work[WORK_HAND_LIGHT].ResetColorAnim();
    m_Work[WORK_HAND_LIGHT].SetOffsetPosY(0);
    SetDisp(WORK_HAND_LIGHT, false);
    if (hand < PRIZE_NUM) {
        COL color;
        color.r = 0xE1;
        color.g = 0x51;
        color.b = 0x13;
        color.a = 0x80;
        m_Work[work[hand]].SetColorAnimNormal(color, 1);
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
        m_Work[WORK_HAND_LIGHT].SetColorAnimSin(from, to, 3);
        m_Work[WORK_HAND_LIGHT].SetOffsetPosY(hand * HAND_LINE_H);
        SetDisp(WORK_HAND_LIGHT, true);
    }
}

void PokerGameId::SetMarkScale(u8 card, bool isMove) {
    if (card < CARD_NUM) {
        int work[CARD_NUM] = {WORK_MARK, WORK_MARK + 1, WORK_MARK + 2, WORK_MARK + 3, WORK_MARK + 4};
        if (isMove) {
            m_Work[work[card]].SetScaleAnimSin(0.6f, 1.0f, 12);
        } else {
            m_Work[work[card]].ResetScaleAnim();
        }
    }
}

void PokerGameId::SetMarkBlink(u8 card, bool isBlink) {
    if (card < CARD_NUM) {
        int work[CARD_NUM] = {WORK_MARK, WORK_MARK + 1, WORK_MARK + 2, WORK_MARK + 3, WORK_MARK + 4};
        if (isBlink) {
            COL from;
            COL to;
            from.r = from.g = from.b = from.a = 0x80;
            to.r = to.g = to.b = 0xFF;
            to.a = 0x80;
            m_Work[work[card]].SetColorAnimSin(from, to, 12);
        } else {
            m_Work[work[card]].ResetColorAnim();
        }
    }
}

void PokerGameId::SetOtType(u8 type) {
    m_Id.m_OtType = type;
}

void PokerGameId::SetMarkOffset(u8 card, int x, int y) {
    if (card < CARD_NUM) {
        int work[CARD_NUM] = {WORK_MARK, WORK_MARK + 1, WORK_MARK + 2, WORK_MARK + 3, WORK_MARK + 4};
        m_Work[work[card]].SetOffsetPosXY(x, y);
    }
}

PokerDoubleId::PokerDoubleId() : field_0x0000(0) {
}

void PokerDoubleId::Initialize() {
    m_Id.initialize((eIdData)PokerId::ID_DATA_NO, (eIdNo)PokerId::ID_NO_DOUBLE);
    m_Id.restartAnim();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    m_Work[WORK_BACK].SetDisp(false);
    m_Work[WORK_ASK_MESS].SetMessNo(MESS_ASK);
    m_Work[WORK_ASK_YES].SetMessNo(MESS_YES);
    m_Work[WORK_ASK_NO].SetMessNo(MESS_NO);
    SetDisp(WORK_ALL, false);
}

void PokerDoubleId::Release() {
    m_Id.release();
}

void PokerDoubleId::Move() {
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void PokerDoubleId::Trans() {
    m_Id.trans();
}

void PokerDoubleId::SetPrize(int prize) {
    m_Work[WORK_PRIZE_NO].SetNumber(prize);
}

void PokerDoubleId::SetDisp(int no, bool isDisp) {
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

void PokerDoubleId::SetHighState(u8 state) {
    switch (state) {
    case STATE_ON:
        SetDisp(WORK_HIGH_LIGHT, false);
        SetDisp(WORK_HIGH, true);
        break;
    case STATE_LIGHT:
        SetDisp(WORK_HIGH_LIGHT, true);
        SetDisp(WORK_HIGH, true);
        break;
    }
}

void PokerDoubleId::SetLowState(u8 state) {
    switch (state) {
    case STATE_ON:
        SetDisp(WORK_LOW_LIGHT, false);
        SetDisp(WORK_LOW, true);
        break;
    case STATE_LIGHT:
        SetDisp(WORK_LOW_LIGHT, true);
        SetDisp(WORK_LOW, true);
        break;
    }
}

void PokerDoubleId::SetHighBlink(bool isBlink) {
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
        m_Work[WORK_HIGH_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_HIGH_LIGHT].ResetColorAnim();
    }
}

void PokerDoubleId::SetLowBlink(bool isBlink) {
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
        m_Work[WORK_LOW_LIGHT].SetColorAnimSin(from, to, 3);
    } else {
        m_Work[WORK_LOW_LIGHT].ResetColorAnim();
    }
}

void PokerDoubleId::SetHighMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_HIGH_LIGHT].SetOffsetPosX(-300);
        SetDisp(WORK_HIGH_LIGHT, false);
        SetDisp(WORK_HIGH, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_HIGH_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_HIGH_LIGHT, false);
        SetDisp(WORK_HIGH, true);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_HIGH_LIGHT].SetMoveOffsetPosX(-300, 0, MOVE_FRAMES);
        SetDisp(WORK_HIGH_LIGHT, false);
        SetDisp(WORK_HIGH, true);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_HIGH_LIGHT].SetMoveOffsetPosX(0, -300, MOVE_FRAMES);
        break;
    }
}

void PokerDoubleId::SetLowMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_LOW_LIGHT].SetOffsetPosX(300);
        SetDisp(WORK_LOW_LIGHT, false);
        SetDisp(WORK_LOW, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_LOW_LIGHT].SetOffsetPosX(0);
        SetDisp(WORK_LOW_LIGHT, false);
        SetDisp(WORK_LOW, true);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_LOW_LIGHT].SetMoveOffsetPosX(300, 0, MOVE_FRAMES);
        SetDisp(WORK_LOW_LIGHT, false);
        SetDisp(WORK_LOW, true);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_LOW_LIGHT].SetMoveOffsetPosX(0, 300, MOVE_FRAMES);
        break;
    }
}

void PokerDoubleId::SetTitleMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_TITLE].SetOffsetPosY(-70);
        SetDisp(WORK_TITLE, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_TITLE].SetOffsetPosY(0);
        SetDisp(WORK_TITLE, true);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_TITLE].SetMoveOffsetPosY(-70, 0, MOVE_FRAMES);
        SetDisp(WORK_TITLE, true);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_TITLE].SetMoveOffsetPosY(0, -70, MOVE_FRAMES);
        SetDisp(WORK_TITLE, true);
        break;
    }
}

void PokerDoubleId::SetPrizeMove(u8 move) {
    switch (move) {
    case POKER_MOVE_OUT:
    default:
        m_Work[WORK_PRIZE_NAME].SetOffsetPosX(200);
        SetDisp(WORK_PRIZE_NAME, false);
        SetDisp(WORK_PRIZE_NO, false);
        break;
    case POKER_MOVE_STAY:
        m_Work[WORK_PRIZE_NAME].SetOffsetPosX(0);
        SetDisp(WORK_PRIZE_NAME, true);
        SetDisp(WORK_PRIZE_NO, true);
        break;
    case POKER_MOVE_IN:
        m_Work[WORK_PRIZE_NAME].SetMoveOffsetPosX(200, 0, MOVE_FRAMES);
        SetDisp(WORK_PRIZE_NAME, true);
        SetDisp(WORK_PRIZE_NO, true);
        break;
    case POKER_MOVE_AWAY:
        m_Work[WORK_PRIZE_NAME].SetMoveOffsetPosX(0, 200, MOVE_FRAMES);
        SetDisp(WORK_PRIZE_NAME, true);
        SetDisp(WORK_PRIZE_NO, true);
        break;
    }
}

void PokerDoubleId::SetResultMove(u8 result, u16 move) {
    if (result < RESULT_NUM) {
        int work[RESULT_NUM] = {WORK_WIN, WORK_LOSE, WORK_DRAW};
        for (u32 i = 0; i < RESULT_NUM; i++) {
            SetDisp(work[i], false);
        }
        switch (move) {
        case POKER_MOVE_OUT:
        default:
            m_Work[work[result]].SetOffsetPosX(-450);
            break;
        case POKER_MOVE_STAY:
            m_Work[work[result]].SetOffsetPosX(0);
            SetDisp(work[result], true);
            break;
        case POKER_MOVE_IN:
            m_Work[work[result]].SetMoveOffsetPosX(-450, 0, MOVE_FRAMES);
            SetDisp(work[result], true);
            break;
        case POKER_MOVE_AWAY:
            m_Work[work[result]].SetMoveOffsetPosX(0, 450, MOVE_FRAMES);
            SetDisp(work[result], true);
            break;
        case POKER_MOVE_FADE: {
            COL from;
            COL to;
            from.r = from.g = from.b = 0x80;
            from.a = 0;
            to.r = to.g = to.b = 0x80;
            to.a = 0x80;
            m_Work[work[result]].SetColorAnimNormal(from, to, 8);
            m_Work[work[result]].SetOffsetPosX(0);
            SetDisp(work[result], true);
            break;
        }
        }
    }
}

void PokerDoubleId::SetAskDisp(bool isDisp) {
    SetDisp(WORK_ASK, isDisp);
    SetDisp(WORK_ASK_MESS, isDisp);
    SetDisp(WORK_ASK_CURSOR, isDisp);
    SetDisp(WORK_ASK_YES, isDisp);
    SetDisp(WORK_ASK_NO, isDisp);
}

void PokerDoubleId::SetAskCursor(bool isYes) {
    int x;
    switch (Sys.m_Language) {
    case cSys::LANGUAGE_JP:
    default:
        x = isYes ? -97 : 18;
        break;
    case cSys::LANGUAGE_US:
    case cSys::LANGUAGE_EN:
    case cSys::LANGUAGE_FR:
    case cSys::LANGUAGE_GE:
    case cSys::LANGUAGE_IT:
    case cSys::LANGUAGE_SP:
        x = isYes ? -79 : 25;
        break;
    }
    m_Work[WORK_ASK_CURSOR].SetLocalPosX(x);
}

void PokerDoubleId::SetAskCursorMove(bool isMove) {
    if (isMove) {
        m_Work[WORK_ASK_CURSOR].SetMoveOffsetPosXSin(4, 8);
    } else {
        m_Work[WORK_ASK_CURSOR].ResetMoveOffsetPos();
    }
}

PokerId::PokerId() : field_0x2e50(0) {
}

void PokerId::Initialize() {
    char path[64];
    u32 *pData;
    IDManager->getLocalFileName(path, "idpoker", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (id != 0) {
        Dvd.CheckWait(id);
        IDSys->pManager->setIDData((eIdData)ID_DATA_NO, pData);
        m_Game.Initialize();
        m_Double.Initialize();
    }
}

void PokerId::Release() {
    m_Double.Release();
    m_Game.Release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_NO);
}

void PokerId::Move() {
    m_Game.Move();
    m_Double.Move();
}

void PokerId::Trans() {
    m_Double.Trans();
    m_Game.Trans();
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
}
