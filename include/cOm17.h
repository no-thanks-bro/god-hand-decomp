#ifndef COM17_H
#define COM17_H

#include "cOmScrfix.h"

class cOm17 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm17();
    virtual ~cOm17();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
