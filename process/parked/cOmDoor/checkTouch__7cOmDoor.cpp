/* checkTouch__7cOmDoor, 60% (48 of 55). The game makes each range test to 0 or 1 in $a2 ("slti; bnez; a2 = 0; slti; a2 = v0") and compares that with a 1 in $a3; ours becomes one unsigned compare.
   Excluded: results bool, int, u8; a local for the result; an early return; the limits as parameters (then slt with registers and movn); const references.
   The game has no "andi 0xFF", so it is not isInRange of range.h as it stands. Next idea: a function of cObj that tests the group of its own m_Id. */
/* GUESS: the names of these two */
inline bool isPlId(int id) {
    return id >= 0x100 && id < 0x1FF;
}
inline bool isEmId(int id) {
    return id >= 0x200 && id < 0x300;
}

void cOmDoor::checkTouch() {
    if (m_pObjColl) {
        cObj **list = m_pObjColl->m_pTouchObj;
        if (list[0]) {
            u32 num = m_pObjColl->m_TouchNum;
            for (u32 i = 0; i < num; i++) {
                int id = list[i]->m_Id;
                if (isPlId(id) == true || isEmId(id) == true) {
                    m_TouchCount++;
                    m_pTouchObj = list[i];
                    break;
                }
            }
        } else {
            m_pTouchObj = 0;
            m_TouchCount = 0;
        }
        m_pObjColl->clearTouch();
    } else {
        m_pTouchObj = 0;
        m_TouchCount = 0;
    }
}
