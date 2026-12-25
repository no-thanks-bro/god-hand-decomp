#ifndef COM31_H
#define COM31_H

#include "cOmDoor.h"

class cOm31 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm31();
    virtual ~cOm31();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
