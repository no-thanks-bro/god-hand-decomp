#ifndef COM0D_H
#define COM0D_H

#include "cOmScrfix.h"

class cOm0d : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm0d();
    virtual ~cOm0d();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
