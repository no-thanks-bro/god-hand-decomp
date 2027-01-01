/* The playing cards that lie around; the player can collect them. */
#ifndef COMTRUMP_H
#define COMTRUMP_H

#include "types.h"
#include "cOmBase.h"

class cOmTrump : public cOmBase {
public:
    enum eSuitId { /* GUESS: the names; the objects OBJ_ID_OME4 to OBJ_ID_OME8 in order, OME4 is the joker */
        SUIT_0,
        SUIT_1,
        SUIT_2,
        SUIT_3,
        SUIT_JOKER,
        SUIT_NONE
    };
    enum eNumberId { /* 0 to 13: the picture of the card */
        NUMBER_ACE = 0,
        NUMBER_2 = 1, /* and so on up to the ten */
        NUMBER_10 = 9,
        NUMBER_JACK = 10,
        NUMBER_QUEEN = 11,
        NUMBER_KING = 12,
        NUMBER_NONE = 14
    };

    cOmTrump();
    virtual ~cOmTrump();
    int Initialize(eNumberId number); /* 0: the object is no card */
    virtual void Move();

    eSuitId m_SuitId;     /* 0x600 */
    eNumberId m_NumberId; /* 0x604 */
    int field_0x608;      /* 0x608 */
    /* size 0x610 */
};

#endif
