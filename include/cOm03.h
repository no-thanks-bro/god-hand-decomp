#ifndef COM03_H
#define COM03_H

#include "cOmScrfix.h"

class cOm03 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 10
    };

    cOm03();
    virtual ~cOm03();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
