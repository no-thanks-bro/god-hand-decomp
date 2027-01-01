/* The game of poker in the casino. */
#ifndef POKER_H
#define POKER_H

#include "CardGame.h"
#include "cOmTrump.h"
#include "PokerId.h"
#include "types.h"
#include "vec.h"

class cCamera;

/* a card of the pack. GUESS: the name of the class */
class PokerCard {
public:
    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_IN_PACK = 0,
        FLAG_HOLD = 1, /* the player keeps it */
        FLAG_HAND = 2, /* it is a part of the hand */
        FLAG_OPEN = 3,
        FLAG_MOVE = 4  /* it is being turned */
    };

    PokerCard();
    void Open(bool isMove);
    void OpenMove();
    void Close(bool isMove);
    void CloseMove();
    int GetNumber() { return m_pObj->m_NumberId; }

    cOmTrump *m_pObj; /* 0x0 */
    u32 m_Flag;       /* 0x4 */
    /* size 0x8 */
};

class Poker : public PokerId {
public:
    enum {
        HAND_MOVE_FRAMES = 10, /* from the pack to its place */
        CARD_AWAY_FRAMES = 15,
        STRAIGHT_NUM = 10, /* the straights there are, the last one begins with the ten */
        DOUBLE_MAX = 2     /* after so many wins the player gets the gold without a question */
    };

    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_END = 0,     /* the player has left the table */
        FLAG_TEST = 1,    /* the menu of the developer, which is empty now */
        FLAG_DOUBLE = 2,  /* the player goes on for twice as much */
        FLAG_MAX_BET = 3, /* the cursor begins at the largest bet again */
        FLAG_CHEAT = 4    /* the second card is one that loses; never set */
    };

    /* m_Step */
    enum {
        STEP_START,
        STEP_BET, /* the cursor is on a button */
        STEP_MAX_BET,
        STEP_DEAL,
        STEP_EXIT,
        STEP_DEAL_CARD,
        STEP_HOLD, /* the player chooses the cards to keep */
        STEP_CHANGE_CARD,
        STEP_JUDGE,
        STEP_WIN,
        STEP_LOSE,
        STEP_CLEAR_CARD,
        STEP_DOUBLE_START,
        STEP_DOUBLE_CARD,
        STEP_DOUBLE_SELECT,
        STEP_DOUBLE_OPEN,
        STEP_DOUBLE_JUDGE,
        STEP_DOUBLE_WIN,
        STEP_DOUBLE_LOSE,
        STEP_DOUBLE_DRAW,
        STEP_DOUBLE_END,
        STEP_END
    };

    /* m_SubStep in a button: StepBet, StepMaxBet, StepDeal, StepExit */
    enum {
        SUB_BUTTON_INIT,
        SUB_BUTTON_SELECT
    };
    /* m_SubStep in StepDealCard */
    enum {
        SUB_DEAL_INIT,
        SUB_DEAL_START,
        SUB_DEAL_MOVE_0,
        SUB_DEAL_MOVE_1,
        SUB_DEAL_MOVE_2,
        SUB_DEAL_MOVE_3,
        SUB_DEAL_MOVE_4,
        SUB_DEAL_OPEN,
        SUB_DEAL_OPEN_WAIT,
        SUB_DEAL_END
    };
    /* m_SubStep in StepHold */
    enum {
        SUB_HOLD_INIT,
        SUB_HOLD_SELECT,
        SUB_HOLD_DEAL
    };
    /* m_SubStep in StepChangeCard: only the cards that the player does not keep */
    enum {
        SUB_CHANGE_INIT,
        SUB_CHANGE_AWAY,
        SUB_CHANGE_DRAW,
        SUB_CHANGE_START_0,
        SUB_CHANGE_MOVE_0,
        SUB_CHANGE_START_1,
        SUB_CHANGE_MOVE_1,
        SUB_CHANGE_START_2,
        SUB_CHANGE_MOVE_2,
        SUB_CHANGE_START_3,
        SUB_CHANGE_MOVE_3,
        SUB_CHANGE_START_4,
        SUB_CHANGE_MOVE_4,
        SUB_CHANGE_OPEN,
        SUB_CHANGE_OPEN_WAIT
    };
    /* m_SubStep in StepWin */
    enum {
        SUB_WIN_INIT,
        SUB_WIN_RESULT,
        SUB_WIN_RESULT_WAIT,
        SUB_WIN_ASK_INIT,
        SUB_WIN_ASK,
        SUB_WIN_SELECT,
        SUB_WIN_RESULT_AWAY,
        SUB_WIN_DOUBLE,
        SUB_WIN_PAY_INIT,
        SUB_WIN_PAY
    };
    /* m_SubStep in StepLose */
    enum {
        SUB_LOSE_INIT,
        SUB_LOSE_RESULT,
        SUB_LOSE_RESULT_AWAY,
        SUB_LOSE_END
    };
    /* m_SubStep in StepClearCard */
    enum {
        SUB_CLEAR_INIT,
        SUB_CLEAR_START,
        SUB_CLEAR_AWAY,
        SUB_CLEAR_HIDE,
        SUB_CLEAR_END
    };
    /* m_SubStep in StepDoubleStart */
    enum {
        SUB_DOUBLE_START_INIT,
        SUB_DOUBLE_START_AWAY,
        SUB_DOUBLE_START_IN
    };
    /* m_SubStep in StepDoubleCard and StepDoubleOpen: the first and the second card */
    enum {
        SUB_DOUBLE_CARD_INIT,
        SUB_DOUBLE_CARD_DRAW,
        SUB_DOUBLE_CARD_START,
        SUB_DOUBLE_CARD_MOVE,
        SUB_DOUBLE_CARD_OPEN,
        SUB_DOUBLE_CARD_OPEN_WAIT,
        SUB_DOUBLE_CARD_END
    };
    /* m_SubStep in StepDoubleSelect */
    enum {
        SUB_DOUBLE_SELECT_INIT,
        SUB_DOUBLE_SELECT_KEY,
        SUB_DOUBLE_SELECT_END
    };
    /* m_SubStep in StepDoubleWin */
    enum {
        SUB_DOUBLE_WIN_INIT,
        SUB_DOUBLE_WIN_RESULT,
        SUB_DOUBLE_WIN_COUNT,
        SUB_DOUBLE_WIN_ASK,
        SUB_DOUBLE_WIN_ASK_WAIT,
        SUB_DOUBLE_WIN_SELECT,
        SUB_DOUBLE_WIN_CARD_START,
        SUB_DOUBLE_WIN_CARD_AWAY,
        SUB_DOUBLE_WIN_PAY,
        SUB_DOUBLE_WIN_END
    };
    /* m_SubStep in StepDoubleLose */
    enum {
        SUB_DOUBLE_LOSE_INIT,
        SUB_DOUBLE_LOSE_RESULT,
        SUB_DOUBLE_LOSE_END
    };
    /* m_SubStep in StepDoubleDraw */
    enum {
        SUB_DOUBLE_DRAW_INIT,
        SUB_DOUBLE_DRAW_RESULT,
        SUB_DOUBLE_DRAW_ASK,
        SUB_DOUBLE_DRAW_ASK_WAIT,
        SUB_DOUBLE_DRAW_SELECT,
        SUB_DOUBLE_DRAW_CARD_START,
        SUB_DOUBLE_DRAW_CARD_AWAY,
        SUB_DOUBLE_DRAW_PAY,
        SUB_DOUBLE_DRAW_END
    };
    /* m_SubStep in StepDoubleEnd */
    enum {
        SUB_DOUBLE_END_INIT,
        SUB_DOUBLE_END_CARD_START,
        SUB_DOUBLE_END_CARD_AWAY,
        SUB_DOUBLE_END_IN,
        SUB_DOUBLE_END_END
    };
    /* GetHand */
    enum {
        HAND_ROYAL_STRAIGHT_FLUSH,
        HAND_STRAIGHT_FLUSH,
        HAND_FOUR_CARD,
        HAND_FULL_HOUSE,
        HAND_FLUSH,
        HAND_STRAIGHT,
        HAND_THREE_CARD,
        HAND_TWO_PAIR,
        HAND_ONE_PAIR, /* from here on the player loses */
        HAND_NONE
    };

    /* so many times the bet is the prize of a hand */
    enum {
        RATE_ROYAL_STRAIGHT_FLUSH = 50,
        RATE_STRAIGHT_FLUSH = 20,
        RATE_FOUR_CARD = 15,
        RATE_FULL_HOUSE = 10,
        RATE_FLUSH = 8,
        RATE_STRAIGHT = 8,
        RATE_THREE_CARD = 3,
        RATE_TWO_PAIR = 2
    };

    /* m_Select */
    enum {
        SELECT_YES, /* the question if the player goes on */
        SELECT_NO,
        SELECT_HIGH = 0, /* StepDoubleSelect */
        SELECT_LOW = 1
    };

    /* PokerGameId::SetOtType */
    enum {
        OT_TYPE_BEHIND = 0, /* the cards fly over the picture */
        OT_TYPE_FRONT = 6
    };

    /* the four tables, in the order in which they stand in the room */
    enum ePokerType {
        POKER_TYPE_0,
        POKER_TYPE_1,
        POKER_TYPE_2,
        POKER_TYPE_3
    };

    Poker();
    void Initialize(ePokerType type);
    void Release();
    void SetDefaultDisp();
    void Main();
    void StepStart();
    void StepBet();
    void StepMaxBet();
    void StepDeal();
    void StepExit();
    void StepDealCard();
    void StepHold();
    void StepChangeCard();
    void StepJudge();
    void StepWin();
    void StepLose();
    void StepClearCard();
    void StepDoubleStart();
    void StepDoubleCard();
    void StepDoubleSelect();
    void StepDoubleOpen();
    void StepDoubleJudge();
    void StepDoubleWin();
    void StepDoubleLose();
    void StepDoubleDraw();
    void StepDoubleEnd();
    void StepEnd();
    void SetPokerCamera(cVec pos, cVec at);
    void ClearPokerCamera();
    void DrawCard(PokerCard **ppCard);
    void ResetCard();
    void GetSuitNum(u16 *pNum0, u16 *pNum1, u16 *pNum2, u16 *pNum3);
    /* the different numbers of the cards, sorted, and how many there are of each */
    void GetNumberNum(u16 *pNo0, u16 *pNum0, u16 *pNo1, u16 *pNum1, u16 *pNo2, u16 *pNum2,
                      u16 *pNo3, u16 *pNum3, u16 *pNo4, u16 *pNum4);
    bool IsRoyalStraightFlush();
    bool IsStraightFlush();
    bool IsFourCard();
    bool IsFullHouse();
    bool IsFlush();
    bool IsStraight();
    bool IsThreeCard();
    bool IsTwoPair();
    bool IsOnePair();
    int GetHand();
    void TestMain();
    int GetRandom(int min, int max);

    void SetStep(int step) {
        m_SubStep = 0;
        m_Step = step;
    }
    bool IsWaitEnd() {
        if (m_Wait == 0) {
            return true;
        }
        m_Wait--;
        return false;
    }
    void ResetPrizeTable() {
        m_Game.SetPrize(HAND_ROYAL_STRAIGHT_FLUSH, RATE_ROYAL_STRAIGHT_FLUSH);
        m_Game.SetPrize(HAND_STRAIGHT_FLUSH, RATE_STRAIGHT_FLUSH);
        m_Game.SetPrize(HAND_FOUR_CARD, RATE_FOUR_CARD);
        m_Game.SetPrize(HAND_FULL_HOUSE, RATE_FULL_HOUSE);
        m_Game.SetPrize(HAND_FLUSH, RATE_FLUSH);
        m_Game.SetPrize(HAND_STRAIGHT, RATE_STRAIGHT);
        m_Game.SetPrize(HAND_THREE_CARD, RATE_THREE_CARD);
        m_Game.SetPrize(HAND_TWO_PAIR, RATE_TWO_PAIR);
    }
    void SetPrizeTable() {
        m_Game.SetPrize(HAND_ROYAL_STRAIGHT_FLUSH, m_Bet ? m_Bet * RATE_ROYAL_STRAIGHT_FLUSH : RATE_ROYAL_STRAIGHT_FLUSH);
        m_Game.SetPrize(HAND_STRAIGHT_FLUSH, m_Bet ? m_Bet * RATE_STRAIGHT_FLUSH : RATE_STRAIGHT_FLUSH);
        m_Game.SetPrize(HAND_FOUR_CARD, m_Bet ? m_Bet * RATE_FOUR_CARD : RATE_FOUR_CARD);
        m_Game.SetPrize(HAND_FULL_HOUSE, m_Bet ? m_Bet * RATE_FULL_HOUSE : RATE_FULL_HOUSE);
        m_Game.SetPrize(HAND_FLUSH, m_Bet ? m_Bet * RATE_FLUSH : RATE_FLUSH);
        m_Game.SetPrize(HAND_STRAIGHT, m_Bet ? m_Bet * RATE_STRAIGHT : RATE_STRAIGHT);
        m_Game.SetPrize(HAND_THREE_CARD, m_Bet ? m_Bet * RATE_THREE_CARD : RATE_THREE_CARD);
        m_Game.SetPrize(HAND_TWO_PAIR, m_Bet ? m_Bet * RATE_TWO_PAIR : RATE_TWO_PAIR);
    }

    int m_Type;                        /* 0x2E60 ePokerType */
    PokerCard m_Card[PACK_CARD_NUM];   /* 0x2E64 */
    PokerCard *m_pCard[HAND_CARD_NUM]; /* 0x3004 the cards of the player */
    PokerCard field_0x3018;            /* 0x3018 not used */
    u32 m_Flag;                        /* 0x3020 */
    u8 m_Step;                         /* 0x3024 */
    u8 m_SubStep;                      /* 0x3025 */
    int m_Wait;                        /* 0x3028 */
    int m_Timer;                       /* 0x302C */
    int m_MaxBet;                      /* 0x3030 */
    int m_Bet;                         /* 0x3034 */
    int m_Prize;                       /* 0x3038 */
    int m_Cursor;                      /* 0x303C the card on which it stands */
    int m_Select;                      /* 0x3040 */
    bool m_IsHigh;                     /* 0x3044 the player says that the next card is higher */
    u8 m_DoubleNum;                    /* 0x3045 how often the player has won twice as much */
    int m_Hand;                        /* 0x3048 GetHand() */
    cCamera *m_pCamera;                /* 0x304C */
    u8 field_0x3050;                   /* 0x3050 */
    s16 m_TestCard[HAND_CARD_NUM];     /* 0x3052 cards that are always dealt, or TEST_CARD_NONE */
    /* size 0x3060 */
};

#endif
