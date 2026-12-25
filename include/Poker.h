/* The game of poker in the casino; only what the room uses so far. */
#ifndef POKER_H
#define POKER_H

#include "types.h"
#include "vec.h"

/* GUESS: where this class ends; what of the game stands on the screen */
class PokerId {
public:
    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_END = 0 /* the player has left the table */
    };

    void Move();
    void Trans();

    u8 field_0x0000[0x3020]; /* 0x0000 */
    u32 m_Flag;              /* 0x3020 */
    u8 field_0x3024[0x1C];   /* 0x3024 */
};

class Poker : public PokerId {
public:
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
    void SetPokerCamera(cVec pos, cVec at);
    void ClearPokerCamera();

    u8 field_0x3040[0x20];   /* 0x3040 */
    /* size 0x3060 */
};

#endif
