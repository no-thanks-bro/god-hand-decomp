#include <new>
#include "cOm54.h"
#include "bit.h"

cOm54::cOm54() {
}

cOm54::~cOm54() {
}

int cOm54::Initialize() {
    cOmBase::Initialize();

    cVec size(2.5f, 3.7f, 0.2f);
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

void cOm54::Move() {
    cOmDoor::Move();
}
