#ifndef COM81_H
#define COM81_H

#include "cOmScrfix.h"

class cOm81 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 9
    };

    cOm81();
    virtual ~cOm81();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
