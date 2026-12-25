#ifndef COM43_H
#define COM43_H

#include "cOmScrfix.h"

class cOm43 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm43();
    virtual ~cOm43();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
