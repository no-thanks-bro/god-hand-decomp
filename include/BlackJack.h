/* The game of black jack in the casino; only what the room uses so far. */
#ifndef BLACKJACK_H
#define BLACKJACK_H

#include "types.h"
#include "vec.h"

/* GUESS: where this class ends; what of the game stands on the screen */
class BlackJackId {
public:
    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_END = 0 /* the player has left the table */
    };

    void Move();
    void Trans();
    void SetDefaultDisp();

    u8 field_0x0000[0x1800]; /* 0x0000 */
    u32 m_Flag;              /* 0x1800 */
    u8 field_0x1804[0x1C];   /* 0x1804 */
};

class BlackJack : public BlackJackId {
public:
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
    void SetBlackJackCamera(cVec pos, cVec at);
    void ClearBlackJackCamera();

    u8 field_0x1820[0x20];   /* 0x1820 */
    /* size 0x1840 */
};

#endif
