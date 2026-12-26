/* 90%: the second absF needs `neg.s $f1, $f0` like the first one. Next: see ckClimbWall, there the variable is used again behind the test. */
/* 1: he jumps up to a higher place in front of him */
int cEm00::ckJumpUp() {
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        break;
    default:
        if ((Sys.m_FrameNo & 7) != (field_0x17d0 & 7)) {
            return 0;
        }
        break;
    }
    if (Sys.m_RoomNo != 0x100) {
        cVec pos;
        f32 angY;
        f32 ang;

        ang = Turn_dest(m_PosOld, m_Rot.y, field_0x16a0, PI);
        if (absF(ang) > PI / 6.0f) {
            return 0;
        }
        if (g_SceAt.getJumpUpPoint(*m_pPos, &pos, &angY) == 0 || (ang = Turn_dest_dir(m_Rot.y, angY, PI), absF(ang)) > PI / 4.0f) {
            return 0;
        }
        field_0x6d0 = pos;
        field_0x6e0 = angY;
        setRno(0, 116, 0, 0);
        return 1;
    }
    return 0;
}
