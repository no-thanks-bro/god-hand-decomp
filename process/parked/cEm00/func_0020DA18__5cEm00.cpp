/* 86%. Stuck: the 1 of `case 1` of field_0x17b8 is in $s1 and copied into the result (movn).
   Next: result = 1 first, then 0 when irand() is not 0. */
int cEm00::func_0020DA18() {
    pl00 *pPl = (pl00 *)Getplayer();
    int isOk;
    int num;
    u32 max;

    if (g_HeatSys.m_HeatMode) {
        return 0;
    }
    if (isDizzy()) {
        return 0;
    }
    if (field_0x3ac & 0x100) {
        return 0;
    }
    if (m_HpOld <= 0) {
        return 0;
    }
    if (field_0x1740 > 0.0f) {
        return 0;
    }
    if (pPl->func_0012C748()) {
        return 0;
    }
    if (bitCkTop(Sys.m_Flag58c, 144) || bitCkTop(Sys.m_Flag58c, 145)) {
        if (Sys.m_RoomNo == 0x45 && field_0x564 == OBJ_ID_EM50) {
            return 0;
        }
    }
    switch (m_pDamageTake->getNo46()) {
    case 28:
    case 44:
    case 48:
    case 54:
    case 82:
    case 85:
    default:
        isOk = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 14:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 43:
    case 45:
        switch (field_0x17b8) {
        case 0:
        default:
            isOk = 0;
            break;
        case 1:
            isOk = irand() % 6 == 0 ? 1 : 0;
            break;
        case 2:
            isOk = irand() % 4 == 0 ? 1 : 0;
            break;
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        switch (field_0x17b8) {
        case 0:
        default:
            isOk = 0;
            break;
        case 1:
            max = 10;
            switch (field_0x1867) {
            case 0:
                num = 1;
                break;
            case 1:
                num = 3;
                break;
            case 2:
                num = 7;
                break;
            case 3:
            case 4:
            default:
                num = 8;
                break;
            }
            isOk = irand() % max < num;
            break;
        case 2:
            max = 10;
            switch (field_0x1867) {
            case 0:
                num = 3;
                break;
            case 1:
                num = 5;
                break;
            case 2:
                num = 8;
                break;
            default:
                num = 9;
                break;
            }
            isOk = irand() % max < num;
            break;
        }
        break;
    }
    if (isOk) {
        setHp(m_HpOld);
        m_MutekiTime = 2.0f;
        field_0x17c4 = -1;
        field_0x17c8 = 0;
        field_0x1867 = 0;
        if (field_0x564 == OBJ_ID_EM60) {
            setRno(0, 10, 0, 0);
        } else {
            setRno(1, 9, 0, 0);
        }
        return 1;
    }
    return 0;
}
