/* What of the game of poker stands on the screen. GUESS: all names but PokerId, its Move and its Trans */
#ifndef POKERID_H
#define POKERID_H

#include "cIDBase.h"
#include "CustomIDWork.h"
#include "types.h"

/* a button */
enum {
    POKER_STATE_LIGHT, /* the cursor is on it */
    POKER_STATE_ON,
    POKER_STATE_OFF    /* it cannot be chosen */
};

/* the way of a button or a result over the screen */
enum {
    POKER_MOVE_OUT,
    POKER_MOVE_STAY,
    POKER_MOVE_IN,
    POKER_MOVE_AWAY,
    POKER_MOVE_FADE /* a result appears where it stands */
};

/* the bets, the five cards and the hands */
class PokerGameId {
public:
    enum {
        WORK_NUM = 77,
        WORK_ALL = WORK_NUM, /* SetDisp: all but WORK_BACK */
        CARD_NUM = 5,
        PRIZE_NUM = 8,       /* the hands that win */
        HAND_LIGHT_NONE = 0xFF,
        HAND_LINE_H = 17,
        MOVE_FRAMES = 10
    };

    /* m_Work */
    enum {
        WORK_BACK = 0,         /* the whole picture behind the rest, PokerId::Trans draws it */
        WORK_TITLE = 1,
        WORK_PACK = 2,         /* the back of the uppermost card */
        WORK_BET_LIGHT = 3,
        WORK_BET = 4,
        WORK_BET_OFF = 5,
        WORK_MAX_BET_LIGHT = 6,
        WORK_MAX_BET = 7,
        WORK_MAX_BET_OFF = 8,
        WORK_DEAL_LIGHT = 9,
        WORK_DEAL = 10,
        WORK_DEAL_OFF = 11,
        WORK_EXIT_LIGHT = 12,
        WORK_EXIT = 13,
        WORK_EXIT_OFF = 14,
        WORK_GOLD_NAME = 15,
        WORK_GOLD_NO = 16,
        WORK_BET_NAME = 17,
        WORK_BET_NO = 18,
        WORK_TABLE = 19,       /* the hands and what they win */
        WORK_HAND_NAME = 20,   /* to 27 */
        WORK_HAND_LIGHT = 28,  /* lies on a line of the table */
        WORK_PRIZE = 29,       /* to 36 */
        WORK_PRIZE_OFF = 37,   /* to 44, while nothing is set */
        WORK_CURSOR = 45,      /* the hand that points to a card */
        WORK_CURSOR_FRAME = 46,
        WORK_CARD_FRAME = 47,  /* to 51, red, not used */
        WORK_HOLD_LIGHT = 52,  /* to 61, two for each card */
        WORK_RESULT = 62,
        WORK_RESULT_HAND = 63, /* to 70 */
        WORK_RESULT_PRIZE = 71,
        WORK_MARK = 72         /* to 76, on the cards that make the hand */
    };

    /* SetHoldState */
    enum {
        HOLD_NONE,
        HOLD_OFF,
        HOLD_ON
    };

    PokerGameId();
    void Initialize();
    void Release();
    void Move();
    void Trans();
    void SetBet(int bet);
    void SetGold(int gold);
    void SetDisp(int no, bool isDisp);
    void SetDefaultDisp();
    void SetPrizeOffDisp(bool isDisp);
    void SetPrize(u16 hand, int prize);
    void SetResultPrize(int prize);
    void SetBetState(u8 state);
    void SetMaxBetState(u8 state);
    void SetDealState(u8 state);
    void SetExitState(u8 state);
    void SetMarkDisp(u8 card, bool isDisp);
    void SetCardFrameDisp(u8 card, bool isDisp);
    void SetBetBlink(bool isBlink);
    void SetMaxBetBlink(bool isBlink);
    void SetDealBlink(bool isBlink);
    void SetExitBlink(bool isBlink);
    void SetHoldState(u8 card, u8 state);
    void SetCursorDisp(u8 card, bool isDisp);
    void SetCursorMove(bool isMove);
    void SetBetMove(u8 move);
    void SetMaxBetMove(u8 move);
    void SetDealMove(u8 move);
    void SetExitMove(u8 move);
    void SetTitleMove(u8 move);
    void SetBetNoMove(u8 move);
    void SetResultMove(u8 hand, u8 move);
    void SetTableMove(u8 move);
    void SetHandLight(u8 hand);
    void SetMarkScale(u8 card, bool isMove);
    void SetMarkBlink(u8 card, bool isBlink);
    void SetOtType(u8 type);
    void SetMarkOffset(u8 card, int x, int y);

    int field_0x0000;              /* 0x0000 */
    cIDBase m_Id;                  /* 0x0010 */
    CustomIDWork m_Work[WORK_NUM]; /* 0x0060 */
    /* size 0x25B0 */
};

/* the game for twice as much: is the next card higher or lower */
class PokerDoubleId {
public:
    enum {
        WORK_NUM = 17,
        WORK_ALL = WORK_NUM,
        RESULT_NUM = 3,
        MOVE_FRAMES = 10
    };

    /* m_Work */
    enum {
        WORK_BACK = 0,
        WORK_TITLE = 1,
        WORK_HIGH_LIGHT = 2, /* high and low: the picture says big and small */
        WORK_HIGH = 3,
        WORK_LOW_LIGHT = 4,
        WORK_LOW = 5,
        WORK_ASK = 6, /* the question if the player goes on */
        WORK_ASK_MESS = 7,
        WORK_ASK_CURSOR = 8,
        WORK_ASK_YES = 9,
        WORK_ASK_NO = 10,
        WORK_WIN = 11,
        WORK_LOSE = 12,
        WORK_DRAW = 13,
        WORK_PRIZE_NAME = 14,
        WORK_PRIZE_NO = 15
    };

    /* SetHighState, SetLowState */
    enum {
        STATE_ON,
        STATE_LIGHT
    };

    /* SetResultMove */
    enum {
        RESULT_WIN,
        RESULT_LOSE,
        RESULT_DRAW
    };

    /* the texts of the question */
    enum {
        MESS_ASK = 0x1000,
        MESS_YES = 0x1001,
        MESS_NO = 0x1002
    };

    PokerDoubleId();
    void Initialize();
    void Release();
    void Move();
    void Trans();
    void SetPrize(int prize);
    void SetDisp(int no, bool isDisp);
    void SetHighState(u8 state);
    void SetLowState(u8 state);
    void SetHighBlink(bool isBlink);
    void SetLowBlink(bool isBlink);
    void SetHighMove(u8 move);
    void SetLowMove(u8 move);
    void SetTitleMove(u8 move);
    void SetPrizeMove(u8 move);
    void SetResultMove(u8 result, u16 move);
    void SetAskDisp(bool isDisp);
    void SetAskCursor(bool isYes);
    void SetAskCursorMove(bool isMove);

    int field_0x0000;              /* 0x0000 */
    cIDBase m_Id;                  /* 0x0010 */
    CustomIDWork m_Work[WORK_NUM]; /* 0x0060 */
    /* size 0x8A0 */
};

class PokerId {
public:
    enum {
        ID_DATA_NO = 18, /* eIdData of the file */
        ID_NO_GAME = 0,  /* eIdNo, the two groups in it */
        ID_NO_DOUBLE = 1
    };

    PokerId();
    void Initialize();
    void Release();
    void Move();
    void Trans();

    PokerGameId m_Game;     /* 0x0000 */
    PokerDoubleId m_Double; /* 0x25B0 */
    int field_0x2e50;       /* 0x2E50 */
    /* size 0x2E60 */
};

#endif
