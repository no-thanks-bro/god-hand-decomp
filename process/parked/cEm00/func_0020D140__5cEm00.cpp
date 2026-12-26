/* 87%. Stuck: the result of the level switch is in $a2, needs one instruction less: `beqz field_0x17bb` without a value of its own.
   Next: field_0x17bb tested by `if` in place of the switch; field_0x17c1 taken off in the test. */
int cEm00::func_0020D140() {
    int num;
    int isOk;

    if (((pl00 *)Getplayer())->func_0012C748()) {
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
    case 12:
    case 14:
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
    case 43:
        switch (field_0x17bb) {
        case 0:
            return 0;
        case 1:
            break;
        default:
            return 0;
        }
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
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            num = irand() % 4 + 5;
            break;
        case 2:
            num = irand() % 4 + 4;
            break;
        case 3:
        case 4:
            num = irand() % 4 + 3;
            break;
        case 5:
            num = irand() % 4 + 2;
            break;
        }
        field_0x17bf++;
        if (field_0x17bf > 100) {
            field_0x17bf = 100;
        }
        if (field_0x17c1) {
            num -= 2;
        }
        if (field_0x17bf >= num) {
            isOk = 1;
            if (m_PlayerAngAbs > PI / 2.0f) {
                isOk = 0;
            }
            if (irand() % 4) {
                isOk = 0;
            }
            if (isOk) {
                setHp(m_HpOld);
                setGuard(1);
                field_0x17c8 = 0;
                field_0x17c4 = -1;
                field_0x17bf = irand() % 3;
                return 1;
            }
        }
        return 0;
    case 28:
    case 44:
    case 48:
    case 54:
    case 82:
    case 85:
    default:
        return 0;
    }
}
