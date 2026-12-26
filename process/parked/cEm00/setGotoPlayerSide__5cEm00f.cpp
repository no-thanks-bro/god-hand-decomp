/* 88.4%, 181 of 181 instructions: `this` gets $s2, needs $s0; the original makes the addresses of `from` and `to` together before the first ChkLine and keeps both.
   Tried: set(), then single members (much better). Next: the vectors as `*m_pPos + v` or an inline helper for one line of sight, permute.py was not run. */
int cEm00::setGotoPlayerSide(f32 distance) {
    cMatrix mtx;
    cVec from;
    cVec to;
    MtxInitRotY(mtx, Getplayer()->m_Rot.y);
    from.x = 0.0f;
    from.y = 0.5f;
    from.z = 0.0f;
    from *= mtx;
    from += *Getplayer()->m_pPos;
    to.x = 0.0f;
    to.y = 0.5f;
    to.z = distance + 0.5f;
    to *= mtx;
    to += *Getplayer()->m_pPos;
    if (ChkLine(from, to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, true)) {
        from.x = 0.0f;
        from.y = 0.5f;
        from.z = 0.0f;
        from *= mtx;
        from += *Getplayer()->m_pPos;
        to.x = distance + 0.5f;
        to.y = 0.5f;
        to.z = distance + 0.5f;
        to *= mtx;
        to += *Getplayer()->m_pPos;
        if (ChkLine(from, to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, true)) {
            from.x = 0.0f;
            from.y = 0.5f;
            from.z = 0.0f;
            from *= mtx;
            from += *Getplayer()->m_pPos;
            to.x = -distance - 0.5f;
            to.y = 0.5f;
            to.z = distance + 0.5f;
            to *= mtx;
            to += *Getplayer()->m_pPos;
            if (ChkLine(from, to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, true)) {
                return 0;
            }
        }
    }
    field_0x16e0 = 0;
    m_Flag2 |= FLAG2_GOTO_PL_SIDE;
    setGoto(to, EM00_GOTO_PL_SIDE, 1, 120.0f);
    return 1;
}
