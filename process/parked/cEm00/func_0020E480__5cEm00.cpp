/* 84%. Stuck: the same as func_0020DCF0; the arms of 30 keep their own stores of m_Rno2, ours joins them with the others.
   Next: `return 1` once behind the if of 30 and 35, not joined with 37. */
int cEm00::func_0020E480() {
    pl00 *pPl = (pl00 *)Getplayer();
    cObjBase *pHitObj = m_pDamageTake->m_pHitObj;
    cParts *pParts;

    Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI);
    if (m_pDamageTake->getNo46() == 30) {
        if (m_Hp > 0) {
            setRno(1, 5, 0, 0);
        } else {
            setRno(2, 2, 0, 0);
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 31) {
        setRno(1, 11, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 33) {
        setRno(1, 19, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 32) {
        setRno(1, 11, 0, 1);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 34) {
        startShake();
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 35) {
        if (irand() % 2) {
            setRno(1, 0, 0, 1);
        } else {
            setRno(1, 1, 0, 1);
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 37) {
        if (m_Hp > 0) {
            setRno(1, 11, 0, 1);
        } else {
            setRno(2, 2, 0, 0);
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 38) {
        setRno(1, 11, 0, 1);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 40) {
        addStun(999);
        if (m_Hp <= 0) {
            if (m_HpOld < 2) {
                setRno(1, 3, 0, 0);
                return 1;
            }
            m_Hp = 1;
        }
        setRno(1, 1, 0, 1);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 28) {
        m_MutekiTime = 15.0f;
        if (m_Hp <= 0) {
            setRno(2, 2, 0, 0);
        } else {
            setRno(1, 8, 0, 2);
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 29) {
        setRno(1, 4, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 39) {
        setRno(1, 3, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 36 || m_pDamageTake->getNo46() == 44) {
        field_0x17a4 = 0;
        m_MutekiTime = 3.0f;
        if (irand() % 2) {
            setRno(1, 0, 0, 1);
        } else {
            setRno(1, 1, 0, 1);
        }
        return 1;
    }
    if ((m_Flag & FLAG_ARMOR) && m_Hp > 0 && !g_HeatSys.m_HeatMode) {
        startShake();
        return 1;
    }
    if (field_0x3ac & 8) {
        if (m_Hp <= 0) {
            setRno(2, 2, 0, 0);
            return 1;
        }
        startShake();
        return 1;
    }
    if (m_Hp <= 0) {
        setRno(2, 2, 0, 0);
        return 1;
    }
    if ((field_0x3ac & 0x24) || (m_Flag & 0x20)) {
        startShake();
        return 1;
    }
    if (m_Flag & FLAG_GUARD) {
        if (g_HeatSys.m_HeatMode || pPl->func_0012C748()) {
            Snd.SeCall(SE_BLK_0, 1, *this, 0, 0, 0, 0);
            field_0x1740 = 60.0f;
            pParts = getParts(4);
            if (pParts) {
                cMatrix mtx;
                cVec pos;

                MtxInitRotY(mtx, m_Rot.y);
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.2f;
                pos *= mtx;
                pos += *pParts->m_pPos;
                SetEffectPos(eEffDataType_0, (eEffId)0x4C, 0, pos, 1.0f, -1);
            }
            CoreSave.addGameLevelPoint(100);
            setRno(1, 18, 0, 0);
            return 1;
        }
        switch (m_pDamageTake->getNo46()) {
        default:
            if (pHitObj) {
                if (absF(Turn_dest(*m_pPos, m_Rot.y, *pHitObj->m_pPos, PI)) > PI / 2.0f) {
                    break;
                }
            }
            if (m_PlayerAngAbs < PI / 2.0f) {
                if (m_Flag2 & FLAG2_COUNTER) {
                    setHp(m_HpOld);
                    m_Flag2 |= FLAG2_COUNTER_HIT;
                    return 1;
                }
                if (m_GuardTime > 0.0f) {
                    if (CoreSave.getGameLevel() >= 3 && fRand0_1() <= 0.5f) {
                        m_GuardTime = 0.0f;
                    }
                    setHp(m_HpOld);
                    setGuard(1);
                    field_0x17c8 = 0;
                    field_0x17c4 = -1;
                    field_0x17bf = irand() % 3;
                    return 0;
                }
                setHp(m_HpOld);
                setRno(0, ACT_GUARD_HIT, 0, 0);
                return 1;
            }
            break;
        case 9:
        case 28:
        case 48:
        case 82:
            setRno(1, 8, 0, 2);
            return 1;
        case 85:
            setRno(1, 3, 0, 2);
            return 1;
        case 45:
        case 50:
        case 52:
            Snd.SeCall(SE_BLK_0, 1, *this, 0, 0, 0, 0);
            field_0x1740 = 60.0f;
            pParts = getParts(4);
            if (pParts) {
                cMatrix mtx;
                cVec pos;

                MtxInitRotY(mtx, m_Rot.y);
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.2f;
                pos *= mtx;
                pos += *pParts->m_pPos;
                SetEffectPos(eEffDataType_0, (eEffId)0x4C, 0, pos, 1.0f, -1);
            }
            CoreSave.addGameLevelPoint(100);
            setRno(1, 18, 0, 0);
            return 1;
        case 51:
        case 53:
            switch (field_0x564) {
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                setRno(1, 4, 0, 0);
                break;
            default:
                setRno(1, 3, 0, 0);
                break;
            }
            return 1;
        }
    }
    if (func_0020D138()) {
        return 1;
    }
    if (func_0020CAC8(0)) {
        return 0;
    }
    if (func_0020CD00()) {
        return 0;
    }
    if (func_0020D140()) {
        return 0;
    }
    if (func_0020D398()) {
        return 0;
    }
    switch (m_pDamageTake->getNo46()) {
    default:
        if (g_HeatSys.m_HeatMode || isDizzy() || (field_0x3ac & 0x100)) {
            setRno(1, 1, 0, 0);
        } else {
            setRno(1, 0, 0, 0);
        }
        return 1;
    case 44:
        field_0x17a4 = 0;
        if (irand() % 2) {
            setRno(1, 0, 0, 1);
        } else {
            setRno(1, 1, 0, 1);
        }
        return 1;
    case 1:
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
        if (g_HeatSys.m_HeatMode || isDizzy() || (field_0x3ac & 0x100)) {
            setRno(1, 1, 0, 0);
        } else {
            setRno(1, 1, 0, 0);
        }
        return 1;
    case 13:
        setRno(1, 4, 0, 0);
        return 1;
    case 9:
    case 11:
    case 28:
    case 48:
    case 82:
        field_0x17a4 = 0;
        setRno(1, 8, 0, 2);
        return 1;
    case 20:
    case 83:
        setRno(1, 19, 0, 0);
        return 1;
    case 42:
    case 46:
    case 47:
    case 49:
    case 50:
    case 52:
    case 54:
        field_0x17a4 = 0;
        setRno(1, 1, 0, 0);
        return 1;
    case 51:
    case 53:
        setRno(1, 3, 0, 0);
        return 1;
    case 84:
        m_Scale.y = 0.3f;
        m_Hp = 0;
        setRno(1, 19, 0, 0);
        return 1;
    }
}
