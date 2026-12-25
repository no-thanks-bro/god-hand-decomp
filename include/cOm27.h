#ifndef COM27_H
#define COM27_H

#include "cOmScrfix.h"

class cOm27 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm27();
    virtual ~cOm27();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
