/* Move__5cOl12: 96.4%, [regs], stack only: the copy inside cVec::operator* lies at 0x20 and its result at 0x30, in the game the other way round (6 places).
   Tried: a named result in a block of its own, operator* as a plain function. Next: another body of operator*(f32) (`cVec r; r = ...`, vu0 function with three operands).
   The table of the states is right: pointers to members of cOmBase, with casts. */
#include <new>
#include "cOl12.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "rnd.h"

void cOl12::Move() {
    if (moveBegin()) {
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOl12::R0_wait,
            (OM_FUNC)&cOl12::R0_damage,
            (OM_FUNC)&cOl12::R0_break,
            (OM_FUNC)&cOl12::R0_die
        };
        (this->*R0_func[m_Rno0])();
        for (int i = 0; i < PIECE_NUM; i++) {
            if (m_PartsNum == i) {
                break;
            }
            m_Piece[i].move(-1000.0f);
        }
        moveEnd();
    }
}
