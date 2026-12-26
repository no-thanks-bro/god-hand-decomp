/* 98%. The last block: v0 = 1 must stand in front of the stores of m_Rno0 and m_Rno2 and be shared by both paths; `return 1` in each path, after the switch, or both was tried. Next: the switch as a function of its own. */
int cEm00::setGotoAwayDanger() {
    if (!g_EmManage.CkDangerPos()) {
        return 0;
    }
    if (field_0x16c0 > 0.0f) {
        return 0;
    }
    cVec danger(g_EmManage.m_DangerPos);
    f32 length = capVu0MagnitudeSqXZ(danger, *m_pPos);
    if (length > 25.0f) {
        return 0;
    }
    switch (field_0x564) {
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM18:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        setRno(0, 109, 0, 0);
        break;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
    case OBJ_ID_EM6A:
        return 0;
    default: {
        cVec dir;
        cVec pos;
        if (length == 0.0f) {
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            length = 1.0f;
        } else {
            dir = *m_pPos - danger;
            dir.y = 0.0f;
            length = fpuSqrt(length);
        }
        f32 rate = 10.0f / length;
        dir.x *= rate;
        dir.z *= rate;
        pos = dir + *m_pPos;
        setGoto(pos, EM00_GOTO_AWAY_DANGER, 0, 60.0f);
        setRno(0, 19, 0, 1);
        break;
    }
    }
    return 1;
}
