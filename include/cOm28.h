#ifndef COM28_H
#define COM28_H

#include "cOmScrfix.h"

class cOm28 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm28();
    virtual ~cOm28();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
