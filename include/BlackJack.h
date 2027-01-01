/* The game of black jack in the casino. */
#ifndef BLACKJACK_H
#define BLACKJACK_H

#include "CardGame.h"
#include "cIDBase.h"
#include "CustomIDWork.h"
#include "types.h"
#include "vec.h"

class cCamera;
class cOmTrump;

/* What of the game stands on the screen: the buttons, the numbers and the results. GUESS: all names but Move, Trans and SetDefaultDisp */
class BlackJackId {
public:
    enum {
        ID_DATA_NO = 19, /* eIdData of the file */
        WORK_NUM = 45,
        WORK_ALL = WORK_NUM, /* SetDisp: all but WORK_BACK */
        MOVE_FRAMES = 10,
        RESULT_FRAMES = 20
    };

    /* m_Work */
    enum {
        WORK_BACK = 0, /* the whole picture behind the rest, Trans draws it */
        WORK_BET_NAME = 1,
        WORK_BET_NO = 2,
        WORK_GOLD_NAME = 3,
        WORK_GOLD_NO = 4,
        WORK_STAND_LIGHT = 5,
        WORK_STAND = 6,
        WORK_HIT_LIGHT = 7,
        WORK_HIT = 8,
        WORK_MAX_BET_LIGHT = 9,
        WORK_MAX_BET = 10,
        WORK_BET_LIGHT = 11,
        WORK_BET = 12,
        WORK_DEAL_LIGHT = 13,
        WORK_DEAL = 14,
        WORK_DEAL_OFF = 15,
        WORK_DOUBLE_LIGHT = 16,
        WORK_DOUBLE = 17,
        WORK_DOUBLE_OFF = 18,
        WORK_BOARD = 19, /* a dark board in the middle, not used */
        WORK_WIN = 20,
        WORK_LOSE = 21,
        WORK_DRAW = 22,
        WORK_BLACK_JACK = 23,
        WORK_FIVE_CARD = 24,
        WORK_TITLE = 25,
        WORK_DEALER_POINT_NAME = 26,
        WORK_DEALER_POINT = 27,
        WORK_PLAYER_POINT_NAME = 28,
        WORK_PLAYER_POINT = 29,
        WORK_FILTER = 30, /* darkens the table under a result */
        WORK_DEALER_BUST = 31,
        WORK_PLAYER_BUST = 32,
        WORK_EXIT_LIGHT = 33,
        WORK_EXIT = 34,
        WORK_BET_OFF = 35,
        WORK_MAX_BET_OFF = 36,
        WORK_DEALER_BLACK_JACK = 37, /* these have two parts each */
        WORK_DEALER_FIVE_CARD = 39,
        WORK_PLAYER_BLACK_JACK = 41,
        WORK_PLAYER_FIVE_CARD = 43
    };

    /* a button */
    enum {
        STATE_LIGHT, /* the cursor is on it */
        STATE_ON,
        STATE_OFF    /* it cannot be chosen */
    };

    /* the way of a button or a result over the screen */
    enum {
        MOVE_OUT,
        MOVE_STAY,
        MOVE_IN,
        MOVE_AWAY,
        MOVE_IN_OFF,          /* a button that cannot be chosen */
        MOVE_FADE = MOVE_IN_OFF /* a result appears where it stands */
    };

    /* SetFilter */
    enum {
        FILTER_OFF,
        FILTER_IN,
        FILTER_AWAY
    };

    enum {
        LAYER_FRONT = 3 /* in front of WORK_FILTER */
    };

    BlackJackId();
    void Initialize();
    void Release();
    void Move();
    void Trans();
    void SetDisp(int no, bool isDisp);
    void SetDefaultDisp();
    void SetBetState(u8 state);
    void SetMaxBetState(u8 state);
    void SetDealState(u8 state);
    void SetExitDisp(bool isLight);
    void SetHitDisp(bool isLight);
    void SetStandDisp(bool isLight);
    void SetDoubleState(u8 state);
    void SetBet(int bet);
    void SetGold(int gold);
    void SetBetBlink(bool isBlink);
    void SetMaxBetBlink(bool isBlink);
    void SetDealBlink(bool isBlink);
    void SetExitBlink(bool isBlink);
    void SetHitBlink(bool isBlink);
    void SetStandBlink(bool isBlink);
    void SetDoubleBlink(bool isBlink);
    void SetBetMove(u16 move);
    void SetMaxBetMove(u16 move);
    void SetDealMove(u16 move);
    void SetExitMove(u16 move);
    void SetHitMove(u16 move);
    void SetStandMove(u16 move);
    void SetDoubleMove(u16 move);
    void SetWinMove(u16 move);
    void SetLoseMove(u16 move);
    void SetDrawMove(u16 move);
    void SetBlackJackMove(u16 move);
    void SetFiveCardMove(u16 move);
    void SetPlayerPointDisp(bool isDisp);
    void SetDealerPointDisp(bool isDisp);
    void SetDealerPoint(int point);
    void SetPlayerPoint(int point);
    void SetFilter(u8 state);
    void SetPlayerBustDisp(bool isDisp);
    void SetPlayerBlackJackDisp(bool isDisp);
    void SetPlayerFiveCardDisp(bool isDisp);
    void SetDealerBustDisp(bool isDisp);
    void SetDealerBlackJackDisp(bool isDisp);
    void SetDealerFiveCardDisp(bool isDisp);
    void SetBetFront(bool isFront);
    void SetGoldFront(bool isFront);

    int field_0x0000;              /* 0x0000 */
    cIDBase m_Id;                  /* 0x0010 */
    CustomIDWork m_Work[WORK_NUM]; /* 0x0060 */
    /* size 0x1630 */
};

/* a card of the pack. GUESS: the name of the class */
class BlackJackCard {
public:
    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_IN_PACK = 0,
        FLAG_OPEN = 1,
        FLAG_MOVE = 2 /* it is being turned */
    };

    BlackJackCard();
    void Open(bool isMove);
    void OpenMove();
    void Close(bool isMove);
    void CloseMove();

    cOmTrump *m_pObj; /* 0x0 */
    u32 m_Flag;       /* 0x4 */
    /* size 0x8 */
};

class BlackJack : public BlackJackId {
public:
    enum {
        CARD_RANDOM = 0xFFFF,   /* DrawCard */
        START_CARD_NUM = 2,
        DEALER_CARD_HIDDEN = 1, /* the card of the dealer that lies on its face at first */
        MOVE_FRAMES = 20,
        POINT_MAX = 21,
        POINT_BUST = 22,
        POINT_DEALER_STOP = 17,
        POINT_PICTURE = 10,     /* jack, queen and king */
        POINT_ACE = 11,
        POINT_ACE_LOW = 1      /* where POINT_ACE would be too much */
    };

    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_END = 0, /* the player has left the table */
        FLAG_TEST = 1, /* the menu of the developer, which is empty now */
        FLAG_CAN_DOUBLE = 2,
        FLAG_MAX_BET = 3 /* the cursor begins at the largest bet again */
    };

    /* m_Step */
    enum {
        STEP_START,
        STEP_BET, /* the cursor is on a button */
        STEP_MAX_BET,
        STEP_DEAL,
        STEP_EXIT,
        STEP_DEAL_CARD,
        STEP_HIT, /* the cursor is on a button */
        STEP_STAND,
        STEP_DOUBLE,
        STEP_HIT_CARD,
        STEP_DEALER,
        STEP_DOUBLE_CARD,
        STEP_DEALER_OPEN, /* not used */
        STEP_JUDGE,
        STEP_WIN,
        STEP_LOSE,
        STEP_DRAW,
        STEP_BLACK_JACK,
        STEP_FIVE_CARD,
        STEP_CLEAR_CARD,
        STEP_END
    };

    /* m_SubStep in a button: StepBet to StepExit, StepHit, StepStand, StepDouble */
    enum {
        SUB_BUTTON_INIT,
        SUB_BUTTON_SELECT
    };
    /* m_SubStep in StepDealCard: two cards for each side */
    enum {
        SUB_DEAL_INIT,
        SUB_DEAL_AWAY,
        SUB_DEAL_IN,
        SUB_DEAL_START,
        SUB_DEAL_PLAYER_0,
        SUB_DEAL_DEALER_0,
        SUB_DEAL_PLAYER_1,
        SUB_DEAL_DEALER_1,
        SUB_DEAL_END
    };
    /* m_SubStep in StepHitCard, StepDoubleCard */
    enum {
        SUB_HIT_CARD_INIT,
        SUB_HIT_CARD_START,
        SUB_HIT_CARD_MOVE,
        SUB_HIT_CARD_END
    };
    /* m_SubStep in StepDealer */
    enum {
        SUB_DEALER_INIT,
        SUB_DEALER_WAIT,
        SUB_DEALER_OPEN,
        SUB_DEALER_OPEN_WAIT,
        SUB_DEALER_DRAW,
        SUB_DEALER_MOVE
    };
    /* m_SubStep in StepDealerOpen */
    enum {
        SUB_DEALER_OPEN_INIT,
        SUB_DEALER_OPEN_OPEN,
        SUB_DEALER_OPEN_OPEN_WAIT,
        SUB_DEALER_OPEN_END
    };
    /* m_SubStep in StepWin, StepDraw, StepBlackJack, StepFiveCard */
    enum {
        SUB_WIN_INIT,
        SUB_WIN_FILTER,
        SUB_WIN_RESULT,
        SUB_WIN_RESULT_WAIT,
        SUB_WIN_KEY_WAIT,
        SUB_WIN_PAY,
        SUB_WIN_RESULT_AWAY,
        SUB_WIN_FILTER_AWAY,
        SUB_WIN_FILTER_WAIT,
        SUB_WIN_END
    };
    /* m_SubStep in StepLose */
    enum {
        SUB_LOSE_INIT,
        SUB_LOSE_FILTER,
        SUB_LOSE_RESULT,
        SUB_LOSE_RESULT_WAIT,
        SUB_LOSE_RESULT_AWAY,
        SUB_LOSE_FILTER_AWAY,
        SUB_LOSE_FILTER_WAIT,
        SUB_LOSE_END
    };
    /* m_SubStep in StepClearCard */
    enum {
        SUB_CLEAR_INIT,
        SUB_CLEAR_AWAY,
        SUB_CLEAR_IN,
        SUB_CLEAR_WAIT,
        SUB_CLEAR_END
    };
    /* what stands beside the cards of a side */
    enum {
        HAND_NONE,
        HAND_POINT,
        HAND_BUST,
        HAND_BLACK_JACK,
        HAND_FIVE_CARD
    };

    /* the four tables, in the order in which they stand in the room */
    enum eBlackJackType {
        BLACK_JACK_TYPE_0,
        BLACK_JACK_TYPE_1,
        BLACK_JACK_TYPE_2,
        BLACK_JACK_TYPE_3
    };

    BlackJack();
    void Initialize(eBlackJackType type);
    void Release();
    void Main();
    void StepStart();
    void StepBet();
    void StepMaxBet();
    void StepDeal();
    void StepExit();
    void StepDealCard();
    void StepHit();
    void StepStand();
    void StepDouble();
    void StepHitCard();
    void StepDealer();
    void StepDoubleCard();
    void StepDealerOpen();
    void StepJudge();
    void StepWin();
    void StepLose();
    void StepDraw();
    void StepBlackJack();
    void StepFiveCard();
    void StepClearCard();
    void StepEnd();
    void SetBlackJackCamera(cVec pos, cVec at);
    void ClearBlackJackCamera();
    void DrawCard(BlackJackCard **ppCard, u16 no); /* no: CARD_RANDOM or 0 to PACK_CARD_NUM - 1 */
    void ResetCard();
    int GetPlayerPoint();
    int GetDealerPoint();
    bool IsPlayerBlackJack();
    bool IsDealerBlackJack();
    bool IsPlayerFiveCard();
    bool IsDealerFiveCard();
    void SetPlayerHandDisp(u8 hand);
    void SetDealerHandDisp(u8 hand);
    void TestMain();

    void SetStep(int step) {
        m_SubStep = 0;
        m_Step = step;
    }
    /* a place in m_pPlayerCard or m_pDealerCard */
    static BlackJackCard *&GetCard(BlackJackCard **ppCard, int no) {
        return ppCard[no];
    }

    /* what m_TestPlayerCard and m_TestDealerCard hold where no card is chosen */
    static int GetTestCardNone() {
        return TEST_CARD_NONE;
    }

    static bool IsBust(int point) {
        return point >= POINT_BUST;
    }

    int m_Type;                                  /* 0x1630 eBlackJackType */
    BlackJackCard m_Card[PACK_CARD_NUM];         /* 0x1634 */
    BlackJackCard *m_pPlayerCard[HAND_CARD_NUM]; /* 0x17D4 */
    BlackJackCard *m_pDealerCard[HAND_CARD_NUM]; /* 0x17E8 */
    u16 m_PlayerCardNum;                         /* 0x17FC */
    u16 m_DealerCardNum;                         /* 0x17FE */
    u32 m_Flag;                                  /* 0x1800 */
    int m_Step;                                  /* 0x1804 */
    u32 m_SubStep;                               /* 0x1808 */
    int m_Timer;                                 /* 0x180C */
    int m_MaxBet;                                /* 0x1810 */
    int m_Bet;                                   /* 0x1814 */
    int m_Prize;                                 /* 0x1818 */
    cCamera *m_pCamera;                          /* 0x181C */
    u8 field_0x1820;                             /* 0x1820 */
    s16 m_TestPlayerCard[HAND_CARD_NUM];         /* 0x1822 cards that are always dealt, or TEST_CARD_NONE */
    s16 m_TestDealerCard[HAND_CARD_NUM];         /* 0x182C */
    /* size 0x1840 */
};

#endif
