#ifndef COM33_H
#define COM33_H

#include "cOmDoor.h"

class cOm33 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm33();
    virtual ~cOm33();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
