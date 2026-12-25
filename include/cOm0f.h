#ifndef COM0F_H
#define COM0F_H

#include "cOmDoor.h"

class cOm0f : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm0f();
    virtual ~cOm0f();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
