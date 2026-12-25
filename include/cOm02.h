#ifndef COM02_H
#define COM02_H

#include "cOmScrfix.h"

class cOm02 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOm02();
    virtual ~cOm02();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
