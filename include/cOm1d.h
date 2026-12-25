#ifndef COM1D_H
#define COM1D_H

#include "cOmScrfix.h"

class cOm1d : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm1d();
    virtual ~cOm1d();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
