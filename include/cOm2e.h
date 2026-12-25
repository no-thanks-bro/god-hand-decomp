#ifndef COM2E_H
#define COM2E_H

#include "cOmScrfix.h"

class cOm2e : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 12
    };

    cOm2e();
    virtual ~cOm2e();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
