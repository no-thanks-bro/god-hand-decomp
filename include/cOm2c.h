#ifndef COM2C_H
#define COM2C_H

#include "cOmScrfix.h"

class cOm2c : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 7
    };

    cOm2c();
    virtual ~cOm2c();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
