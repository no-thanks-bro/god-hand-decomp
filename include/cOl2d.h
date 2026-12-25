#ifndef COL2D_H
#define COL2D_H

#include "cOmDoor.h"

class cOl2d : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 1
    };

    cOl2d();
    virtual ~cOl2d();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
