#ifndef COL00_H
#define COL00_H

#include "cOmScrfix.h"

class cOl00 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOl00();
    virtual ~cOl00();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreakEffect();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
