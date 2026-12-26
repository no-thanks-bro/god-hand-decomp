/* 90.2% (123 for 120). The first test (checkFall, field_0x1734) jumps straight to the block m_MutekiTime = 5.0f that ends the default case;
   ours keeps a part of its own copy. Excluded: the switch inside the if, the default case turned round, two ifs. */
void cEm00::setNextAfterDamage() {
    if (m_Hp <= 0) {
        if (m_Flag2 & 0x100000) {
            m_Rno0 = 2;
            m_Rno1 = 2;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
            m_Rno0 = 2;
            m_Rno1 = 3;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else if (func_0025FE30(0x1000000, 0)) {
            m_Rno0 = 2;
            m_Rno1 = 2;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else {
            m_Rno0 = 2;
            m_Rno1 = 1;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        return;
    }
    if (ckR700Area()) {
        return;
    }
    if (checkFall() || field_0x1734 > 0.0f) {
        m_MutekiTime = 5.0f;
        m_Rno0 = 1;
        m_Rno1 = 20;
        m_Rno2 = 0;
        m_Rno3 = 0;
        return;
    }
    switch (field_0x564) {
    default:
        if (field_0x17c1 && !func_0026F1D8() && m_TgtDistSq < 2.5f * 2.5f && (irand() & 3)) {
            m_MutekiTime = 5.0f;
            m_Rno0 = 1;
            m_Rno1 = 20;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else {
            m_Rno0 = 1;
            m_Rno1 = 13;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case OBJ_ID_EM23:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
        m_Rno0 = 1;
        m_Rno1 = 13;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        if (func_0026F1D8()) {
            m_Rno0 = 1;
            m_Rno1 = 13;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else {
            m_Rno0 = 1;
            m_Rno1 = 14;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}
