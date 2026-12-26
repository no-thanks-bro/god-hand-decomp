/* 82.5%, 57 of 57 instructions: the compares of the switch are the same, but the original puts the branch for the kinds above 0x260 in front of the one below.
   Tried: 0x260 as a label of the same block and as one of its own. Next: a `default` with the rest of the function inside of the switch, or two conditions. */
int cEm00::checkFall() {
    if (Sys.m_RoomNo != 0x200 && Sys.m_RoomNo != 0x204) {
        return 0;
    }
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
        return 0;
    case OBJ_ID_EM60:
        return 0;
    }
    if (m_FallTime > 0.0f) {
        return 0;
    }
    if (g_SceAt.isHitFall(*m_pPos, &field_0x6c0) == 1) {
        m_FallTime = 300.0f;
        return 1;
    }
    return 0;
}
