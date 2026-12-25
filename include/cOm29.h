#ifndef COM29_H
#define COM29_H

#include "cOmScrfix.h"

class cOm29 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm29();
    virtual ~cOm29();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
