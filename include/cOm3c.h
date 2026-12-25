#ifndef COM3C_H
#define COM3C_H

#include "cOmScrfix.h"

class cOm3c : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm3c();
    virtual ~cOm3c();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
