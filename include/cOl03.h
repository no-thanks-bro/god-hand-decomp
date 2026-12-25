#ifndef COL03_H
#define COL03_H

#include "cOmScrfix.h"

class cOl03 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOl03();
    virtual ~cOl03();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreakEffect();
    virtual void callBreakSe();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
