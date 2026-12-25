#ifndef COL02_H
#define COL02_H

#include "cOmScrfix.h"

class cOl02 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 9
    };

    cOl02();
    virtual ~cOl02();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreakEffect();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
