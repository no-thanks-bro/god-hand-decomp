#ifndef COM2B_H
#define COM2B_H

#include "cOmScrfix.h"

class cOm2b : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm2b();
    virtual ~cOm2b();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
