#ifndef COM49_H
#define COM49_H

#include "cOmScrfix.h"

class cOm49 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 9
    };

    cOm49();
    virtual ~cOm49();
    virtual int Initialize();
    virtual void Move();
    virtual void setDamageEffect();
    virtual void setBreakEffect();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
