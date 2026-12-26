/* 89.5% (38 of 38). The original has two blocks `return 0`, the second one behind the good case for the life of field_0x568; ours are merged.
   Excluded: one condition, nested ifs, one return per test, a result variable. */
int cEm00::ckR403Pair() {
    if (!isKind(OBJ_ID_EM1C) || Sys.m_RoomNo != 0x403 || field_0x1748 > 0.0f || g_EmManage.field_0x56c == 0 || g_EmManage.field_0x56c->m_Hp <= 0 ||
        g_EmManage.field_0x568 == 0) {
        return 0;
    }
    if (g_EmManage.field_0x568->m_Hp > 0) {
        m_Rno0 = 0;
        m_Rno1 = 0x7A;
        m_Rno2 = 0;
        m_Rno3 = 0;
        return 1;
    }
    return 0;
}
