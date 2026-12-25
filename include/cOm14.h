#ifndef COM14_H
#define COM14_H

#include "cOmDoor.h"

class cOm14 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 1
    };

    cOm14();
    virtual ~cOm14();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
