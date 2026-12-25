/* setKey, 81%: ours keeps the address of Sys in a register, the game loads 0x56C, 0x594 and 0x5D8 by their own symbols (lui with the offset).
   Excluded: a member function of cSys for the bits. Next: Sys.m_Language through a helper that takes or returns a reference, as bitOn() does */
void classPAD_WORK::setKey(KEY_INFO *key, PAD_INFO *pad) {
    key->m_Rep = 0;
    key->m_Old = key->m_Now;
    key->m_StickOld = key->m_Stick;
    key->m_Now = 0;
    key->m_Onon = 0;
    key->m_Stick = 0;
    u32 *table;
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        table = KeyTable[0];
    } else {
        table = KeyTable[1];
    }
    if (bitCkTop(&Sys.m_Flag58c[2], cSys::NO594_KEY_TYPE_2)) {
        table = KeyTable[1];
    }
    u64 bit = 1;
    for (u32 i = 0; i < 64; i++) {
        if (pad->m_On & *table) {
            key->m_Now |= bit;
        }
        if (pad->m_Rep & *table) {
            key->m_Rep |= bit;
        }
        if (pad->m_Onon & *table) {
            key->m_Onon |= bit;
        }
        table++;
        bit <<= 1;
    }
    if (pad->m_Lx > 0) {
        key->m_Stick |= STICK_L_RIGHT;
    }
    if (pad->m_Lx < 0) {
        key->m_Stick |= STICK_L_LEFT;
    }
    if (pad->m_Ly > 0) {
        key->m_Stick |= STICK_L_UP;
    }
    if (pad->m_Ly < 0) {
        key->m_Stick |= STICK_L_DOWN;
    }
    if (pad->m_Rx > 0) {
        key->m_Stick |= STICK_R_RIGHT;
    }
    if (pad->m_Rx < 0) {
        key->m_Stick |= STICK_R_LEFT;
    }
    if (pad->m_Ry > 0) {
        key->m_Stick |= STICK_R_UP;
    }
    if (pad->m_Ry < 0) {
        key->m_Stick |= STICK_R_DOWN;
    }
    key->m_Push = (key->m_Now ^ key->m_Old) & key->m_Now;
    key->m_Rel = (key->m_Now ^ key->m_Old) & key->m_Old;
    key->m_StickPush = (key->m_Stick ^ key->m_StickOld) & key->m_Stick;
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_KEY) && !flagTest(Sys.m_StopFlag[0], cSys::STOP_REPLAY)) {
        stopKey(key);
    } else if (flagTest(Sys.m_StopFlag[0], cSys::STOP_KEY_EVENT)) {
        stopKeyEvent(key);
    } else {
        key->m_On = key->m_Now;
        key->m_RawRx = pad->m_RawRx;
        key->m_RawRy = pad->m_RawRy;
        key->m_RawLx = pad->m_RawLx;
        key->m_RawLy = pad->m_RawLy;
        key->m_PressRight = pad->m_PressRight;
        key->m_PressLeft = pad->m_PressLeft;
        key->m_PressUp = pad->m_PressUp;
        key->m_PressDown = pad->m_PressDown;
        key->m_PressTriangle = pad->m_PressTriangle;
        key->m_PressCircle = pad->m_PressCircle;
        key->m_PressCross = pad->m_PressCross;
        key->m_PressSquare = pad->m_PressSquare;
        key->m_PressL1 = pad->m_PressL1;
        key->m_PressR1 = pad->m_PressR1;
        key->m_PressL2 = pad->m_PressL2;
        key->m_PressR2 = pad->m_PressR2;
        key->m_Lx = pad->m_Lx;
        key->m_Ly = pad->m_Ly;
        key->m_Rx = pad->m_Rx;
        key->m_Ry = pad->m_Ry;
        key->m_Angle = pad->m_Angle;
        key->m_WorldAngle = pad->m_WorldAngle;
        setTurn(key);
    }
}
