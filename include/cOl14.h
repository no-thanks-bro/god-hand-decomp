#ifndef COL14_H
#define COL14_H

#include "cOmScrfix.h"

class cOl14 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOl14();
    virtual ~cOl14();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
