#ifndef COM12_H
#define COM12_H

#include "cOmScrfix.h"

class cOm12 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm12();
    virtual ~cOm12();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
