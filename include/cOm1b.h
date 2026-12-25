#ifndef COM1B_H
#define COM1B_H

#include "cOmScrfix.h"

class cOm1b : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm1b();
    virtual ~cOm1b();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
