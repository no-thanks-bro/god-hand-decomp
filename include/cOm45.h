#ifndef COM45_H
#define COM45_H

#include "cOmScrfix.h"

class cOm45 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm45();
    virtual ~cOm45();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
