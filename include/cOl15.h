#ifndef COL15_H
#define COL15_H

#include "cOmScrfix.h"

class cOl15 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOl15();
    virtual ~cOl15();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
