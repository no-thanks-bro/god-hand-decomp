#ifndef COM54_H
#define COM54_H

#include "cOmDoor.h"

class cOm54 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 1
    };

    cOm54();
    virtual ~cOm54();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
