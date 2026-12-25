#include <new>
#include "cOl20.h"
#include "bit.h"

cOl20::cOl20() {
}

cOl20::~cOl20() {
}

int cOl20::Initialize() {
    cOmBase::Initialize();

    cVec size(1.75f, 3.1f, 0.2f);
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

void cOl20::Move() {
    cOmDoor::Move();
}
