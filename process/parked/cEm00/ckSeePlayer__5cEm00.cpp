/* 90%. The block that sets the flag has to stay in front of the one that clears it, shared with the four kinds; ours puts it behind. Tried: the cases first and last, a bool, break against return. */
int cEm00::ckSeePlayer() {
    switch (field_0x564) {
    default: {
        cVec from;
        cVec to;
        from = *m_pPos;
        from.y += 1.0f;
        to = *Getplayer()->m_pPos;
        to.y += 1.0f;
        if (ChkLine(from, to, 0, 0, 1, 0x10, 0, 0, 0, 0, 0, 0, true) != 1) {
            m_Flag |= FLAG_SEE_PLAYER;
            return 1;
        }
        m_Flag &= ~FLAG_SEE_PLAYER;
        return 0;
    }
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
        m_Flag |= FLAG_SEE_PLAYER;
        return 1;
    }
}
