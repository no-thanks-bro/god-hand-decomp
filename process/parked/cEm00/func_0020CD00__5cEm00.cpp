/* 83%. Stuck: the inner part: $s2 holds the 1 of the first case of field_0x17b9 (12, 13, 15) and is copied into the result; ours needs no $s2.
   Next: the test `irand() % 32 == 3` as an inline with two returns, or the result set to 1 before the test. */
int cEm00::func_0020CD00() {
    pl00 *pPl = (pl00 *)Getplayer();
    int isOk;

    if (!(m_Flag2 & FLAG2_SUNGLASS_OFF)) {
        if (g_HeatSys.m_HeatMode) {
            return 0;
        }
        if (pPl->func_0012C748()) {
            return 0;
        }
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
    if (m_PlayerAngAbs > PI * 0.75f) {
        return 0;
    }
    if (m_MotionSpeed < 1.0f) {
        return 0;
    }
    if (field_0x1740 > 0.0f) {
        return 0;
    }
    if (field_0x3ac & 8) {
        return 0;
    }
    if (field_0x3ac & 0x20) {
        return 0;
    }
    if (field_0x3ac & 4) {
        return 0;
    }
    switch (m_pDamageTake->getNo46()) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 12:
    case 13:
    case 14:
    case 15:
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
        break;
    case 28:
    case 44:
    case 48:
    case 54:
    case 82:
    case 85:
    default:
        return 0;
    }
    switch (field_0x564) {
    default:
        switch (m_pDamageTake->getNo46()) {
        default:
            switch (field_0x17b9) {
            case 0:
            default:
                isOk = 0;
                break;
            case 1:
                if (CoreSave.getGameLevel() < 2) {
                    isOk = 0;
                } else {
                    isOk = irand() % 32 == 3 ? 1 : 0;
                }
                break;
            case 2:
            case 3:
                if (CoreSave.getGameLevel() < 2) {
                    isOk = irand() % 32 == 3 ? 1 : 0;
                } else {
                    isOk = irand() % 16 == 3 ? 1 : 0;
                }
                break;
            }
            break;
        case 12:
        case 13:
        case 15:
            switch (field_0x17b9) {
            case 0:
            default:
                isOk = 0;
                break;
            case 1:
                if (CoreSave.getGameLevel() < 2) {
                    isOk = 0;
                } else {
                    isOk = irand() % 32 == 3 ? 1 : 0;
                }
                break;
            case 2:
                if (CoreSave.getGameLevel() < 2) {
                    isOk = irand() % 32 == 3 ? 1 : 0;
                } else {
                    isOk = irand() % 16 == 3 ? 1 : 0;
                }
                break;
            case 3:
                if (CoreSave.getGameLevel() < 2) {
                    isOk = irand() % 8 == 3 ? 1 : 0;
                } else {
                    isOk = irand() % 3 == 2 ? 1 : 0;
                }
                break;
            }
            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                isOk = 1;
            }
            break;
        case 21:
        case 22:
        case 23:
        case 24:
        case 27:
            switch (field_0x17b9) {
            case 0:
            default:
                isOk = 0;
                break;
            case 1:
                if (CoreSave.getGameLevel() < 2) {
                    isOk = 0;
                } else {
                    isOk = irand() % 8 == 3 ? 1 : 0;
                }
                break;
            case 2:
            case 3:
                isOk = irand() % 4 == 3 ? 1 : 0;
                break;
            }
            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                isOk = 1;
            }
            break;
        case 28:
        case 44:
        case 48:
        case 54:
        case 82:
        case 85:
            isOk = 0;
            break;
        }
        if (isOk) {
            setHp(m_HpOld);
            field_0x17c4 = -1;
            field_0x17c8 = 0;
            setRno(0, 10, 0, 0);
            return 1;
        }
        return 0;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        if (irand() % 8 == 3) {
            setHp(m_HpOld);
            field_0x17c4 = -1;
            field_0x17c8 = 0;
            setRno(0, 18, 0, 1);
            return 1;
        }
        return 0;
    }
}
