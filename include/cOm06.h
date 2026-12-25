#ifndef COM06_H
#define COM06_H

#include "cOmScrfix.h"

class cOm06 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOm06();
    virtual ~cOm06();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
