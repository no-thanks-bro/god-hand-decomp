#ifndef COL20_H
#define COL20_H

#include "cOmDoor.h"

class cOl20 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 1
    };

    cOl20();
    virtual ~cOl20();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
