#ifndef COM41_H
#define COM41_H

#include "cOmScrfix.h"

class cOm41 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm41();
    virtual ~cOm41();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
