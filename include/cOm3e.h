#ifndef COM3E_H
#define COM3E_H

#include "cOmScrfix.h"

class cOm3e : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm3e();
    virtual ~cOm3e();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
