#ifndef COM3D_H
#define COM3D_H

#include "cOmScrfix.h"

class cOm3d : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 4
    };

    cOm3d();
    virtual ~cOm3d();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
