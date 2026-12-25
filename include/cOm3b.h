#ifndef COM3B_H
#define COM3B_H

#include "cOmScrfix.h"

class cOm3b : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm3b();
    virtual ~cOm3b();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
