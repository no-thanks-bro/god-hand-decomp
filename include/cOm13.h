#ifndef COM13_H
#define COM13_H

#include "cOmDoor.h"

class cOm13 : public cOmDoor
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm13();
    virtual ~cOm13();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x650 */
};

#endif
