/* setPad, 98%: complete; it matches as it stands (361 of 361) when the asm of vu0InitVector() in vu0.h is not `volatile`.
   Only `cVec dir = target - pos` differs: the game takes the addresses of the result, target and pos first and sets the result to {0, 0, 0, 1} after them.
   Without `volatile` everywhere the constructors of cOmBase and cOl00 to cOl03 do not match any more, so it can only hold for the result of operator-.
   With `volatile` about 70 forms were tried. No form of operator- gives it, but this matches too (361 of 361), with nothing else changed:
   `cVec(const cVec &a, const cVec &b) { vu0InitVector(v); vu0SubVectorXYZ(v, a.v, b.v); }` and `inline const cVec &self(const cVec &a) { return a; }`,
   used as `cVec dir = self(cVec(target, pos));`. So a temporary made in the function itself, copied through a reference. Next: what natural source does that
   capVu0Atan2() and Adjust_theta() need a declaration */
void classPAD_WORK::setPad(PAD_INFO *pad, int port) {
    PAD_DATA none;
    memset(&none, 0, sizeof(none));
    none.m_Byte[4] = 0x80;
    none.m_Byte[5] = 0x80;
    none.m_Byte[6] = 0x80;
    none.m_Byte[7] = 0x80;
    PAD_DATA *data = &m_Data;
    if (port == 1) {
        replay();
    }
    if (port == 2) {
        data = &m_Data2;
    }
    if (port == 0) {
        data = &none;
    }
    pad->m_OnOld = pad->m_On;
    pad->m_On = (data->m_Byte[2] << 8) | data->m_Byte[3];
    if (pad->m_StickToCross) {
        if (!(pad->m_On & (PAD_LEFT | PAD_RIGHT))) {
            if (pad->m_RawLx > 0xB0) {
                pad->m_On |= PAD_LEFT;
            }
            if (pad->m_RawLx < 0x50) {
                pad->m_On |= PAD_RIGHT;
            }
        }
        if (!(pad->m_On & (PAD_UP | PAD_DOWN))) {
            if (pad->m_RawLy > 0xB0) {
                pad->m_On |= PAD_UP;
            }
            if (pad->m_RawLy < 0x50) {
                pad->m_On |= PAD_DOWN;
            }
        }
    }
    pad->m_Rx = stickValue(0xFF - data->m_Byte[4]);
    pad->m_Ry = stickValue(data->m_Byte[5]);
    if ((pad->m_Rx > 0x40 || pad->m_Rx < -0x40) && pad->m_Ry == 0) {
        pad->m_Ry = data->m_Byte[5] - 0x80;
    }
    if ((pad->m_Ry > 0x40 || pad->m_Ry < -0x30) && pad->m_Rx == 0) {
        pad->m_Rx = 0x7F - data->m_Byte[4];
    }
    pad->m_Lx = stickValue(0xFF - data->m_Byte[6]);
    pad->m_Ly = stickValue(data->m_Byte[7]);
    if ((pad->m_Lx > 0x40 || pad->m_Lx < -0x40) && pad->m_Ly == 0) {
        pad->m_Ly = data->m_Byte[7] - 0x80;
    }
    if ((pad->m_Ly > 0x40 || pad->m_Ly < -0x40) && pad->m_Lx == 0) {
        pad->m_Lx = 0x7F - data->m_Byte[6];
    }
    if (pad->m_Lx > 0x50) {
        pad->m_On |= PAD_LSTICK_RIGHT;
    }
    if (pad->m_Lx < -0x50) {
        pad->m_On |= PAD_LSTICK_LEFT;
    }
    if (pad->m_Ly > 0x50) {
        pad->m_On |= PAD_LSTICK_UP;
    }
    if (pad->m_Ly < -0x50) {
        pad->m_On |= PAD_LSTICK_DOWN;
    }
    if (pad->m_Rx > 0x50) {
        pad->m_On |= PAD_RSTICK_RIGHT;
    }
    if (pad->m_Rx < -0x50) {
        pad->m_On |= PAD_RSTICK_LEFT;
    }
    if (pad->m_Ry > 0x50) {
        pad->m_On |= PAD_RSTICK_UP;
    }
    if (pad->m_Ry < -0x50) {
        pad->m_On |= PAD_RSTICK_DOWN;
    }
    pad->m_Push = (pad->m_On ^ pad->m_OnOld) & pad->m_On;
    pad->m_Rel = (pad->m_On ^ pad->m_OnOld) & pad->m_OnOld;
    pad->m_RawRx = data->m_Byte[4];
    pad->m_RawRy = data->m_Byte[5];
    pad->m_RawLx = data->m_Byte[6];
    pad->m_RawLy = data->m_Byte[7];
    pad->m_PressRight = data->m_Byte[8];
    pad->m_PressLeft = data->m_Byte[9];
    pad->m_PressUp = data->m_Byte[10];
    pad->m_PressDown = data->m_Byte[11];
    pad->m_PressTriangle = data->m_Byte[12];
    pad->m_PressCircle = data->m_Byte[13];
    pad->m_PressCross = data->m_Byte[14];
    pad->m_PressSquare = data->m_Byte[15];
    pad->m_PressL1 = data->m_Byte[16];
    pad->m_PressR1 = data->m_Byte[17];
    pad->m_PressL2 = data->m_Byte[18];
    pad->m_PressR2 = data->m_Byte[19];
    pad->m_Connected = isConnected(port);
    pad->m_Angle = capVu0Atan2(-pad->m_Lx, pad->m_Ly);
    cVec target = CamWork()->m_Target;
    cVec pos = CamWork()->m_Pos;
    cVec dir = target - pos;
    pad->m_WorldAngle = Adjust_theta(pad->m_Angle + capVu0Atan2(dir.x, dir.z));
    int rate = 1;
    if (Sys.m_FrameRate == 1) {
        rate = 2;
    }
    for (int i = 31; i >= 0; i--) {
        if (pad->m_On & pad->m_Push & (1 << i)) {
            pad->m_RepTime[i] = rate * 10;
            bitOn(pad->m_Rep, i);
            pad->m_OnonTime[i] = rate * 6;
            bitOn(pad->m_Onon, i);
        } else if (pad->m_On & (1 << i)) {
            if (pad->m_RepTime[i]) {
                pad->m_RepTime[i]--;
                bitOff(pad->m_Rep, i);
            } else {
                pad->m_RepTime[i] = rate * 2;
                bitOn(pad->m_Rep, i);
            }
            if (pad->m_OnonTime[i]) {
                pad->m_OnonTime[i]--;
                bitOff(pad->m_Onon, i);
            } else {
                pad->m_OnonTime[i] = rate * 2;
                bitOn(pad->m_Onon, i);
            }
        } else {
            bitOff(pad->m_Rep, i);
            pad->m_RepTime[i] = 0;
            bitOff(pad->m_Onon, i);
            pad->m_OnonTime[i] = 0;
        }
    }
}
