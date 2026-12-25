#ifndef COM1A_H
#define COM1A_H

#include "cOmScrfix.h"

class cOm1a : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 4
    };

    cOm1a();
    virtual ~cOm1a();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
