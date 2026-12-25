#include <new>
#include "cOl2d.h"
#include "bit.h"

cOl2d::cOl2d() {
}

cOl2d::~cOl2d() {
}

int cOl2d::Initialize() {
    cOmBase::Initialize();

    cVec size(1.66f, 4.47f, 0.2f);
    cVec ofs(size.x * -0.5f, 0.0f, 0.0f); /* not used */

    initHp(this, 1);
    m_Size = size;
    setObjCollision();
    m_PieceNum = PIECE_NUM;
    m_pPiece = m_Piece;
    cOmDoor::Initialize();
    bitOn(m_OmFlag, OM_FLAG_NO_DAMAGE);
    return 1;
}

void cOl2d::Move() {
    cOmDoor::Move();
}
