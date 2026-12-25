#ifndef COM37_H
#define COM37_H

#include "cOmScrfix.h"

class cOm37 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm37();
    virtual ~cOm37();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
