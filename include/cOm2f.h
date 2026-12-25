#ifndef COM2F_H
#define COM2F_H

#include "cOmScrfix.h"

class cOm2f : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 8
    };

    cOm2f();
    virtual ~cOm2f();
    virtual int Initialize();
    virtual void Move();
    virtual void callBreakSe();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
