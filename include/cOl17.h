#ifndef COL17_H
#define COL17_H

#include "cOmScrfix.h"

class cOl17 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOl17();
    virtual ~cOl17();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
