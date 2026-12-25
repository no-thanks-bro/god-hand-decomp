#ifndef COL23_H
#define COL23_H

#include "cOmDoor.h"

class cOl23 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 1
    };

    cOl23();
    virtual ~cOl23();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
