#ifndef COM40_H
#define COM40_H

#include "cOmScrfix.h"

class cOm40 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm40();
    virtual ~cOm40();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
