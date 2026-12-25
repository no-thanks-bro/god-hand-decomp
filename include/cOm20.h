#ifndef COM20_H
#define COM20_H

#include "cOmScrfix.h"

class cOm20 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm20();
    virtual ~cOm20();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
