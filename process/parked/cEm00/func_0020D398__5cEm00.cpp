/* 98%. Stuck: the `return 0` behind the test of func_0012C748 stands there in the game (beqzl over it) and both exits of the first switch
   (0x20d4d4, 0x20d514) jump back to it; ours leaves by a branch to the end and has one instruction more behind 0x17C.
   Excluded: both first tests exchanged, both joined by ||. `if (irand() % 4 == 0) { isOk = 1; } else { isOk = 0; }` gave the register of the 1.
   Next: the places of the returns in the first switch (`default:` first, the body of 9, 10, 26 last). */
int cEm00::func_0020D398() {
    int isOk = 0;
    int no3 = 0;
    pl00 *pPl = (pl00 *)Getplayer();

    if (field_0x1740 > 0.0f) {
        return 0;
    }
    if (pPl->func_0012C748()) {
        return 0;
    }
    if (!(m_Flag2 & 0x40000)) {
        if (field_0x564 == OBJ_ID_EM56 || field_0x564 == OBJ_ID_EM7E) {
            if (m_Rno0 == 0 && m_Rno1 == 0x70) {
                return 0;
            }
        }
        if (m_PlayerAngAbs > PI / 2.0f) {
            return 0;
        }
        if (field_0x3ac & 0x100) {
            return 0;
        }
    }
    if (isDizzy()) {
        return 0;
    }
    if (m_HpOld <= 0) {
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
    if (m_Flag & FLAG_ARMOR) {
        return 0;
    }
    switch (m_pDamageTake->getNo46()) {
    case 9:
    case 10:
    case 26:
        if (field_0x17ba < 2) {
            return 0;
        }
        break;
    case 2:
    case 5:
    case 6:
    case 7:
        no3 = 1;
        if (field_0x17ba != 3) {
            return 0;
        }
        break;
    case 1:
    case 3:
    case 4:
    case 8:
    case 14:
    case 17:
    case 18:
    case 25:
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
    if (!(m_Flag2 & FLAG2_SUNGLASS_OFF)) {
        if (g_HeatSys.m_HeatMode) {
            return 0;
        }
    }
    switch (field_0x17ba) {
    case 0:
    default:
        if (CoreSave.getGameLevel() < 2) {
            return 0;
        }
        if (field_0x17b9 >= 2) {
            if ((m_pDamageTake->getNo46() == 45 && fRand0_1() < 0.2f) || fRand0_1() < 0.2f) {
                switch (field_0x564) {
                default:
                    setHp(m_HpOld);
                    field_0x17c4 = -1;
                    field_0x17c8 = 0;
                    setRno(0, 10, 0, 0);
                    return 1;
                case OBJ_ID_EM20:
                case OBJ_ID_EM21:
                case OBJ_ID_EM22:
                    setHp(m_HpOld);
                    field_0x17c4 = -1;
                    field_0x17c8 = 0;
                    setRno(0, 18, 0, 1);
                    return 1;
                }
            }
        }
        break;
    case 1:
        if (CoreSave.getGameLevel() < 2) {
            return 0;
        }
        if (irand() % 4 == 0) {
            isOk = 1;
        } else {
            isOk = 0;
        }
        if (m_pDamageTake->getNo46() == 45) {
            if (fRand0_1() < 0.2f) {
                switch (field_0x17b9) {
                case 0:
                    break;
                case 1:
                case 2:
                case 3:
                    switch (field_0x564) {
                    default:
                        setHp(m_HpOld);
                        field_0x17c4 = -1;
                        field_0x17c8 = 0;
                        setRno(0, 10, 0, 0);
                        return 1;
                    case OBJ_ID_EM20:
                    case OBJ_ID_EM21:
                    case OBJ_ID_EM22:
                        setHp(m_HpOld);
                        field_0x17c4 = -1;
                        field_0x17c8 = 0;
                        setRno(0, 18, 0, 1);
                        return 1;
                    }
                }
            }
            if (irand() % 4 == 0) {
                isOk = 1;
            }
        }
        break;
    case 2:
        if (CoreSave.getGameLevel() < 2) {
            return 0;
        }
        if (irand() % 4 == 0) {
            isOk = 1;
        } else {
            isOk = 0;
        }
        if (m_pDamageTake->getNo46() == 45) {
            if (fRand0_1() < 0.2f) {
                switch (field_0x17b9) {
                case 0:
                    break;
                case 1:
                case 2:
                case 3:
                    switch (field_0x564) {
                    default:
                        setHp(m_HpOld);
                        field_0x17c4 = -1;
                        field_0x17c8 = 0;
                        setRno(0, 10, 0, 0);
                        return 1;
                    case OBJ_ID_EM20:
                    case OBJ_ID_EM21:
                    case OBJ_ID_EM22:
                        setHp(m_HpOld);
                        field_0x17c4 = -1;
                        field_0x17c8 = 0;
                        setRno(0, 18, 0, 1);
                        return 1;
                    }
                }
            }
            isOk = 1;
        }
        break;
    case 3:
        if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
            isOk = 1;
            if (fRand0_1() < 0.15f) {
                setRno(0, 10, 0, 0);
                return 1;
            }
        }
        if (irand() % 4 == 0) {
            isOk = 1;
        }
        if (m_pDamageTake->getNo46() == 45) {
            isOk = 1;
            if (fRand0_1() < 0.25f) {
                setRno(0, 10, 0, 0);
                return 1;
            }
        }
        if (m_Flag2 & 0x40000) {
            if (fRand0_1() < 0.1f) {
                setRno(0, 10, 0, 0);
                return 1;
            }
            isOk = 1;
        }
        break;
    }
    if (isOk) {
        setHp(m_HpOld);
        m_MutekiTime = 2.0f;
        field_0x17c4 = -1;
        field_0x17c8 = 0;
        setRno(0, 0x70, 0, no3);
        return 1;
    }
    return 0;
}
