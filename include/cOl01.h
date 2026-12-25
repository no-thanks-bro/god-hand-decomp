#ifndef COL01_H
#define COL01_H

#include "cOmScrfix.h"

class cOl01 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 9
    };

    cOl01();
    virtual ~cOl01();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreakEffect();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
