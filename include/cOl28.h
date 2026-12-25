#ifndef COL28_H
#define COL28_H

#include "cOmDoor.h"

class cOl28 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 1
    };

    cOl28();
    virtual ~cOl28();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
