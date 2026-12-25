#ifndef COL04_H
#define COL04_H

#include "cOmScrfix.h"

class cOl04 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOl04();
    virtual ~cOl04();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreakEffect();
    virtual void callBreakSe();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
