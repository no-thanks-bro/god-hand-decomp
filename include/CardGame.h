/* What the two card games of the casino, BlackJack and Poker, have in common. */
#ifndef CARDGAME_H
#define CARDGAME_H

/* the pack, without the joker */
enum {
    PACK_SUIT_NUM = 4,
    PACK_NUMBER_NUM = 13,
    PACK_CARD_NUM = PACK_SUIT_NUM * PACK_NUMBER_NUM
};

enum {
    HAND_CARD_NUM = 5,             /* the most that one side can hold */
    TEST_CARD_NONE = PACK_CARD_NUM /* in the lists of cards that are always dealt: this one is not fixed */
};

/* gold */
enum {
    BET_UNIT = 100,
    PAY_UNIT = 10 /* so much of a prize is paid in each frame */
};

/* the sounds, of SE_BLK_2 */
enum {
    SE_CARD_MOVE = 0,
    SE_CARD_OPEN = 1
};

/* the music of a result, eBgmReqNo */
enum {
    BGM_CARD_LOSE = 0x28,
    BGM_CARD_WIN = 0x29
};

/* the pictures in the files of both games */
enum {
    CARD_GAME_TEX_BACK = 1 /* lies behind the numbers and buttons */
};

/* asks for the menu of the developer */
#define KEY_CARD_GAME_TEST 0x0000080000000000UL

#endif
