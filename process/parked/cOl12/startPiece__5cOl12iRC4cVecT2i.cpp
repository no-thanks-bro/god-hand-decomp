/* startPiece__5cOl12iRC4cVecT2i: 77.8%, [code]: four `andi 0xFF` are missing, everything behind them is shifted.
   Common to the family (cOl12, cOl13, cOm07, cOm22, cOm23, cOm11, cOm46, cOm47): the draft is the whole function, only the inline functions are open.
   isInRange (include/cModel.h): the game keeps `andi 0xFF` on its result, and tests `no >= 0` with slti + bnez where the number comes from the table. Here the andi is gone.
   Next: isInRange first, this is the smallest function that shows it. */
#include <new>
#include "cOl12.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "rnd.h"

void cOl12::startPiece(int no, const cVec &speed, const cVec &rotSpeed, int) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    getParts(no)->calcWorldMtx(m_ModelFlag);
    cVec s = speed;
    cVec r = rotSpeed;
    s.x += fRand1_1() * 0.05f;
    s.y += fRand0_1() * 0.05f;
    s.z += fRand1_1() * 0.05f;
    r.x += fRand1_1() * 0.08f;
    r.y += fRand1_1() * 0.08f;
    r.z += fRand1_1() * 0.08f;
    m_Piece[no].start(&getParts(no)->m_Mtx, s, r, cVec(1.0f, 1.0f, 1.0f), -0.02f);
}
