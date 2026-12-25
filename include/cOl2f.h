#ifndef COL2F_H
#define COL2F_H

#include "cOmScrfix.h"

class cOl2f : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOl2f();
    virtual ~cOl2f();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
