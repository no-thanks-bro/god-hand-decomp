#ifndef COM1C_H
#define COM1C_H

#include "cOmScrfix.h"

class cOm1c : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm1c();
    virtual ~cOm1c();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
