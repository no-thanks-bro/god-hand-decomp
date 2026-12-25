#ifndef COM00_H
#define COM00_H

#include "cOmDoor.h"

class cOm00 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm00();
    virtual ~cOm00();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
