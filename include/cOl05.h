#ifndef COL05_H
#define COL05_H

#include "cOmScrfix.h"

class cOl05 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOl05();
    virtual ~cOl05();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreakEffect();
    virtual void callBreakSe();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
