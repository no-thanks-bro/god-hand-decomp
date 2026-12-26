/* 92%. Stuck: the same as func_0020DCF0; at 35 the arm with state 27 is written out, the game jumps to that of the switch.
   Next: return in the first arm at 35. */
int cEm00::func_0020EF08() {

    Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI);
    if (m_pDamageTake->getNo46() == 30) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 31) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 33) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 32) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 34) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 35) {
        if (!(m_Flag & 0x1000000)) {
            if (m_pEm6b) {
                m_pEm6b->setMove_11();
            }
        } else {
            setRno(1, 27, 0, 0);
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 37) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 38) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 40) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 28) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 29) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 39) {
        if (!(m_Flag & 0x1000000)) {
            setRno(1, 26, 0, 0);
            return 1;
        }
        setRno(1, 27, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 44 || m_pDamageTake->getNo46() == 36) {
        return 1;
    }
    if ((m_Flag & FLAG_ARMOR) && m_Hp > 0 && !g_HeatSys.m_HeatMode) {
        return 1;
    }
    if (!(m_Flag & 0x1000000) && m_pEm6b && m_pEm6b->isAim()) {
        return 1;
    }
    if (field_0x3ac & 8) {
        return 1;
    }
    if (m_Hp <= 0) {
        setRno(1, 26, 0, 0);
        return 1;
    }
    if (m_Flag & 0x1000000) {
        switch (m_pDamageTake->getNo46()) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 21:
        case 22:
        case 23:
        case 24:
        case 27:
        case 44:
            setRno(1, 27, 0, 0);
            return 1;
        case 13:
            setRno(1, 27, 0, 2);
            return 1;
        default:
            setRno(1, 27, 0, 1);
            return 1;
        }
    }
    if (!isDizzy()) {
        func_0026F120();
        if (isDizzy()) {
            func_00270C78();
            return 1;
        }
    }
    switch (m_pDamageTake->getNo46()) {
    default:
        if (m_pEm6b) {
            m_pEm6b->setMove_11();
        }
        return 1;
    case 44:
        if (m_pEm6b) {
            m_pEm6b->setMove_11();
        }
        return 1;
    case 1:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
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
    case 28:
    case 42:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 82:
    case 83:
    case 84:
        if (m_pEm6b) {
            m_pEm6b->setMove_12();
        }
        return 1;
    }
}
