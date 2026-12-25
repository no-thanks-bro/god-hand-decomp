#ifndef COM2A_H
#define COM2A_H

#include "cOmScrfix.h"

class cOm2a : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm2a();
    virtual ~cOm2a();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
