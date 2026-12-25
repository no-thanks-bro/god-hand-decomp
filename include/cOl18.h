#ifndef COL18_H
#define COL18_H

#include "cOmScrfix.h"

class cOl18 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 18
    };

    cOl18();
    virtual ~cOl18();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
