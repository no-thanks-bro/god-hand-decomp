#ifndef COM3A_H
#define COM3A_H

#include "cOmScrfix.h"

class cOm3a : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 10
    };

    cOm3a();
    virtual ~cOm3a();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
