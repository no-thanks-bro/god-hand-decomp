#include <new>
#include "pad.h"
#include "bit.h"
#include "cCamera.h"
#include "sde_testmenu.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"
#include "vec.h"

f32 Diff_theta(f32 to, f32 from); /* GUESS: the name; to - from, between -PI and PI */

/* GUESS: the names. A record that is played in place of the first controller */
struct REPLAY {
    u8 (*m_pData)[32];    /* 0x00 */
    u8 field_0x04[0x3C];  /* 0x04 */
} __attribute__((aligned(64)));

static int ReplayNo;
static int ReplayNum;
static REPLAY Replay;

/* GUESS: the names. Set by move() after the arrangement of the buttons */
u64 KeyMask0 = 0;
u64 KeyMask1 = 0;
u64 KeyMask2 = 0;

/* the buttons for each bit of KEY_INFO, for the two arrangements */
u32 KeyTable[2][64] = {
    {
        PAD_CIRCLE, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        PAD_CIRCLE, PAD_START, PAD_START, PAD_START,
        PAD_UP, PAD_DOWN, PAD_RIGHT, PAD_LEFT,
        PAD_CIRCLE, PAD_CROSS, PAD_TRIANGLE, PAD_SQUARE,
        PAD_TRIANGLE, PAD_CROSS, PAD_SQUARE, PAD_CIRCLE,
        PAD_L1, PAD_L2, PAD_L3, PAD_START,
        PAD_R1, PAD_R2, PAD_R3, PAD_SELECT,
        PAD_RSTICK_UP, PAD_RSTICK_DOWN, PAD_RSTICK_LEFT, PAD_RSTICK_RIGHT,
        PAD_LSTICK_UP, PAD_LSTICK_DOWN, PAD_LSTICK_LEFT, PAD_LSTICK_RIGHT,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
    },
    {
        PAD_CIRCLE, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        PAD_CIRCLE, PAD_START, PAD_START, PAD_START,
        PAD_UP, PAD_DOWN, PAD_RIGHT, PAD_LEFT,
        PAD_CIRCLE | PAD_CROSS, PAD_TRIANGLE, PAD_SQUARE, PAD_CIRCLE,
        PAD_TRIANGLE, PAD_CROSS, PAD_SQUARE, PAD_CIRCLE,
        PAD_L1, PAD_L2, PAD_L3, PAD_START,
        PAD_R1, PAD_R2, PAD_R3, PAD_SELECT,
        PAD_RSTICK_UP, PAD_RSTICK_DOWN, PAD_RSTICK_LEFT, PAD_RSTICK_RIGHT,
        PAD_LSTICK_UP, PAD_LSTICK_DOWN, PAD_LSTICK_LEFT, PAD_LSTICK_RIGHT,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
    },
};

void classPAD_WORK::init() {
    while (!scePadInit(0)) {
        printf("NG:Pad_init\n");
    }
    if (!scePadPortOpen(0, 0, m_Buffer)) {
        printf("ERROR:scePadPortOpen1\n");
    }
    if (!scePadPortOpen(1, 0, m_Buffer2)) {
        printf("ERROR:scePadPortOpen2\n");
    }
    m_Setup.m_Step = PAD_SETUP::STEP_FIND;
    m_Setup.m_Flag = 0;
    m_Setup.m_Id = 0;
    m_Setup.m_Align[0] = 0;
    m_Setup.m_Align[1] = 1;
    m_Setup.m_Align[2] = m_Setup.m_Align[3] = m_Setup.m_Align[4] = m_Setup.m_Align[5] = 0xFF;
    m_ActOn = 1;
    int i = 6;
    while (i--) {
        m_Motor[i] = 0;
    }
}

void classPAD_WORK::move() {
    int id;
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        KeyMask0 = 1UL << 35;
        KeyMask1 = 1UL << 33;
        KeyMask2 = 1UL << 32;
    } else {
        KeyMask0 = 0x40;
        KeyMask1 = 0x10;
        KeyMask2 = 0x10;
    }
    cSys *sys = &Sys;
    m_State[0] = scePadGetState(0, 0);
    if (m_State[0] == scePadStateStable || m_State[0] == scePadStateFindCTP1) {
        if (m_Setup.m_Flag & PAD_SETUP::FLAG_READY) {
            if (m_Setup.m_Id != scePadInfoMode(0, 0, InfoModeCurID, 0)) {
                m_Setup.m_Flag = 0;
                m_Setup.m_Step = PAD_SETUP::STEP_FIND;
            }
            scePadRead(0, 0, m_Data.m_Byte);
        } else {
            switch (m_Setup.m_Step) {
            case PAD_SETUP::STEP_FIND:
                id = scePadInfoMode(0, 0, InfoModeCurID, 0);
                if (id == PAD_SETUP::ID_DIGITAL || id == PAD_SETUP::ID_ANALOG) {
                    m_Setup.m_Step = PAD_SETUP::STEP_MODE_CHECK;
                    m_Setup.m_Flag |= PAD_SETUP::FLAG_FOUND;
                    if (id == PAD_SETUP::ID_ANALOG) {
                        m_Setup.m_Flag |= PAD_SETUP::FLAG_ANALOG;
                    }
                }
                break;
            case PAD_SETUP::STEP_MODE_CHECK:
                if (scePadInfoMode(0, 0, InfoModeCurExID, 0) == 2) {
                    m_Setup.m_Flag |= PAD_SETUP::FLAG_MODE;
                }
                m_Setup.m_Step = PAD_SETUP::STEP_MODE_SET;
                break;
            case PAD_SETUP::STEP_MODE_SET:
                if (scePadSetMainMode(0, 0, 1, 3) == 1) {
                    m_Setup.m_Step = PAD_SETUP::STEP_MODE_WAIT;
                }
                break;
            case PAD_SETUP::STEP_MODE_WAIT:
                switch (scePadGetReqState(0, 0)) {
                case scePadReqStateFaild:
                    m_Setup.m_Step = PAD_SETUP::STEP_MODE_SET;
                    break;
                case scePadReqStateComplete:
                    m_Setup.m_Step = PAD_SETUP::STEP_ALIGN_SET;
                    m_Setup.m_Flag |= PAD_SETUP::FLAG_MODE_SET;
                    break;
                }
                break;
            case PAD_SETUP::STEP_ALIGN_SET:
                if (scePadSetActAlign(0, 0, m_Setup.m_Align)) {
                    m_Setup.m_Step = PAD_SETUP::STEP_ALIGN_WAIT;
                }
                break;
            case PAD_SETUP::STEP_ALIGN_WAIT:
                switch (scePadGetReqState(0, 0)) {
                case scePadReqStateFaild:
                    m_Setup.m_Step = PAD_SETUP::STEP_ALIGN_SET;
                    break;
                case scePadReqStateComplete:
                    m_Setup.m_Step = PAD_SETUP::STEP_PRESS_CHECK;
                    m_Setup.m_Flag |= PAD_SETUP::FLAG_ALIGN;
                    break;
                }
                break;
            case PAD_SETUP::STEP_PRESS_CHECK:
                if (scePadInfoMode(0, 0, InfoModeCurID, 0) == PAD_SETUP::ID_ANALOG) {
                    m_Setup.m_Flag |= PAD_SETUP::FLAG_ANALOG;
                }
                m_Setup.m_Step = PAD_SETUP::STEP_PRESS_SET;
                break;
            case PAD_SETUP::STEP_PRESS_SET:
                if (scePadInfoPressMode(0, 0)) {
                    if (scePadEnterPressMode(0, 0)) {
                        m_Setup.m_Step = PAD_SETUP::STEP_PRESS_WAIT;
                        m_Setup.m_Flag |= PAD_SETUP::FLAG_PRESS;
                    }
                } else {
                    m_Setup.m_Step = PAD_SETUP::STEP_END;
                }
                break;
            case PAD_SETUP::STEP_PRESS_WAIT:
                switch (scePadGetReqState(0, 0)) {
                case scePadReqStateFaild:
                    m_Setup.m_Step = PAD_SETUP::STEP_PRESS_SET;
                    break;
                case scePadReqStateComplete:
                    m_Setup.m_Step = PAD_SETUP::STEP_END;
                    break;
                }
                break;
            case PAD_SETUP::STEP_END:
                m_Setup.m_Flag |= PAD_SETUP::FLAG_READY;
                m_Setup.m_Id = scePadInfoMode(0, 0, InfoModeCurID, 0);
                m_Setup.m_Step = PAD_SETUP::STEP_FIND;
                break;
            }
            m_Data.m_Button = 0xFFFF;
        }
    } else {
        m_Data.m_Button = 0xFFFF;
        m_Data.m_Stick = 0x80808080;
        if (m_State[0] == scePadStateDiscon) {
            m_Setup.m_Flag = 0;
            m_Setup.m_Step = PAD_SETUP::STEP_FIND;
        }
    }
    if (!(m_Setup.m_Flag & PAD_SETUP::FLAG_ANALOG)) {
        m_Data.m_Stick = 0x80808080;
    }
    m_Data.m_Button = ~m_Data.m_Button;
    m_Data.m_Stick = ~m_Data.m_Stick;
    setPad(&sys->m_Pad[0], 1);
    setKey(&sys->m_Key, &sys->m_Pad[0]);
    m_State[1] = scePadGetState(1, 0);
    if (m_State[1] == scePadStateStable || m_State[1] == scePadStateFindCTP1) {
        if (m_Setup2.m_Flag & PAD_SETUP::FLAG_READY) {
            if (m_Setup2.m_Id != scePadInfoMode(1, 0, InfoModeCurID, 0)) {
                m_Setup2.m_Flag = 0;
                m_Setup2.m_Step = PAD_SETUP::STEP_FIND;
            }
            scePadRead(1, 0, m_Data2.m_Byte);
        } else {
            switch (m_Setup2.m_Step) {
            case PAD_SETUP::STEP_FIND:
                id = scePadInfoMode(1, 0, InfoModeCurID, 0);
                if (id == PAD_SETUP::ID_DIGITAL || id == PAD_SETUP::ID_ANALOG) {
                    m_Setup2.m_Step = PAD_SETUP::STEP_MODE_CHECK;
                    m_Setup2.m_Flag |= PAD_SETUP::FLAG_FOUND;
                    if (id == PAD_SETUP::ID_ANALOG) {
                        m_Setup2.m_Flag |= PAD_SETUP::FLAG_ANALOG;
                    }
                }
                break;
            case PAD_SETUP::STEP_MODE_CHECK:
                if (scePadInfoMode(1, 0, InfoModeCurExID, 0) == 2) {
                    m_Setup2.m_Flag |= PAD_SETUP::FLAG_MODE;
                }
                m_Setup2.m_Step = PAD_SETUP::STEP_MODE_SET;
                break;
            case PAD_SETUP::STEP_MODE_SET:
                if (scePadSetMainMode(1, 0, 1, 3) == 1) {
                    m_Setup2.m_Step = PAD_SETUP::STEP_MODE_WAIT;
                }
                break;
            case PAD_SETUP::STEP_MODE_WAIT:
                switch (scePadGetReqState(1, 0)) {
                case scePadReqStateFaild:
                    m_Setup2.m_Step = PAD_SETUP::STEP_MODE_SET;
                    break;
                case scePadReqStateComplete:
                    m_Setup2.m_Step = PAD_SETUP::STEP_ALIGN_SET;
                    m_Setup2.m_Flag |= PAD_SETUP::FLAG_MODE_SET;
                    break;
                }
                break;
            case PAD_SETUP::STEP_ALIGN_SET:
                if (scePadSetActAlign(1, 0, m_Setup2.m_Align)) {
                    m_Setup2.m_Step = PAD_SETUP::STEP_ALIGN_WAIT;
                }
                break;
            case PAD_SETUP::STEP_ALIGN_WAIT:
                switch (scePadGetReqState(1, 0)) {
                case scePadReqStateFaild:
                    m_Setup2.m_Step = PAD_SETUP::STEP_ALIGN_SET;
                    break;
                case scePadReqStateComplete:
                    m_Setup2.m_Step = PAD_SETUP::STEP_PRESS_CHECK;
                    m_Setup2.m_Flag |= PAD_SETUP::FLAG_ALIGN;
                    break;
                }
                break;
            case PAD_SETUP::STEP_PRESS_CHECK:
                if (scePadInfoMode(1, 0, InfoModeCurID, 0) == PAD_SETUP::ID_ANALOG) {
                    m_Setup2.m_Flag |= PAD_SETUP::FLAG_ANALOG;
                }
                m_Setup2.m_Step = PAD_SETUP::STEP_PRESS_SET;
                break;
            case PAD_SETUP::STEP_PRESS_SET:
                if (scePadInfoPressMode(1, 0)) {
                    if (scePadEnterPressMode(1, 0)) {
                        m_Setup2.m_Step = PAD_SETUP::STEP_PRESS_WAIT;
                        m_Setup2.m_Flag |= PAD_SETUP::FLAG_PRESS;
                    }
                } else {
                    m_Setup2.m_Step = PAD_SETUP::STEP_END;
                }
                break;
            case PAD_SETUP::STEP_PRESS_WAIT:
                switch (scePadGetReqState(1, 0)) {
                case scePadReqStateFaild:
                    m_Setup2.m_Step = PAD_SETUP::STEP_PRESS_SET;
                    break;
                case scePadReqStateComplete:
                    m_Setup2.m_Step = PAD_SETUP::STEP_END;
                    break;
                }
                break;
            case PAD_SETUP::STEP_END:
                m_Setup2.m_Flag |= PAD_SETUP::FLAG_READY;
                m_Setup2.m_Id = scePadInfoMode(1, 0, InfoModeCurID, 0);
                m_Setup2.m_Step = PAD_SETUP::STEP_FIND;
                break;
            }
            m_Data2.m_Button = 0xFFFF;
        }
    } else {
        m_Data2.m_Button = 0xFFFF;
        m_Data2.m_Stick = 0x80808080;
        if (m_State[1] == scePadStateDiscon) {
            m_Setup2.m_Flag = 0;
            m_Setup2.m_Step = PAD_SETUP::STEP_FIND;
        }
    }
    if (!(m_Setup2.m_Flag & PAD_SETUP::FLAG_ANALOG)) {
        m_Data2.m_Stick = 0x80808080;
    }
    scePadRead(1, 0, m_Data2.m_Byte);
    m_Data2.m_Button = ~m_Data2.m_Button;
    m_Data2.m_Stick = ~m_Data2.m_Stick;
    if (bitCk(Sys.m_StopFlag, cSys::STOP_PAD2)) { /* both branches do the same */
        setPad(&sys->m_Pad[1], 0);
    } else {
        setPad(&sys->m_Pad[1], 0);
    }
    moveAct();
}

bool classPAD_WORK::isConnected(int port) {
    switch (port) {
    case 1:
        return m_Setup.m_Flag != 0;
    case 2:
        return m_Setup2.m_Flag != 0;
    }
    return false;
}

/* the middle of a stick gives 0 */
s8 stickValue(s8 value) {
    int limit = 0x3F;
    value += 0x80;
    int isOut;
    if (value < 0) {
        isOut = value < -limit;
    } else {
        isOut = value > limit;
    }
    if (!isOut) {
        value = 0;
    }
    return value;
}

void KeyStop() {
    bitOn(Sys.m_StopFlag[0], cSys::STOP_KEY);
    g_ps2.stopKey(&Sys.m_Key);
}

void classPAD_WORK::setKey(KEY_INFO *key, PAD_INFO *pad) {
    key->m_Rep = 0;
    key->m_Old = key->m_Now;
    key->m_StickOld = key->m_Stick;
    key->m_Now = 0;
    key->m_Onon = 0;
    key->m_Stick = 0;
    u32 *table;
    u64 bit = 1;
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        table = KeyTable[0];
    } else {
        table = KeyTable[1];
    }
    if (bitCkTop(&Sys.m_Flag58c[2], cSys::NO594_KEY_TYPE_2)) {
        table = KeyTable[1];
    }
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

int classPAD_WORK::setTurn(KEY_INFO *key) {
    key->m_Turn = 0;
    if (key->m_Lx != 0 || key->m_Ly != 0) {
        f32 angle = Diff_theta(key->m_AngleOld, key->m_Angle);
        if (angle > 0.7853982f || angle < -0.7853982f) {
            key->m_Turn += 2;
        }
        if (angle > 1.5707964f || angle < -1.5707964f) {
            key->m_Turn += 2;
        }
        if (angle > 2.3561945f || angle < -2.3561945f) {
            key->m_Turn += 4;
        }
    }
    key->m_AngleOld = key->m_Angle;
    return key->m_Turn;
}

void classPAD_WORK::stopKey(KEY_INFO *key) {
    key->m_Rep &= KEY_MASK_SYSTEM;
    key->m_Onon &= KEY_MASK_SYSTEM;
    key->m_On = key->m_Now & KEY_MASK_SYSTEM;
    key->m_Push &= KEY_MASK_SYSTEM;
    key->m_Rel &= KEY_MASK_SYSTEM;
    key->m_RawRx = 0x80;
    key->m_RawRy = 0x80;
    key->m_RawLx = 0x80;
    key->m_RawLy = 0x80;
    key->m_PressRight = 0;
    key->m_PressLeft = 0;
    key->m_PressUp = 0;
    key->m_PressDown = 0;
    key->m_PressTriangle = 0;
    key->m_PressCircle = 0;
    key->m_PressCross = 0;
    key->m_PressSquare = 0;
    key->m_PressL1 = 0;
    key->m_PressR1 = 0;
    key->m_PressL2 = 0;
    key->m_PressR2 = 0;
    key->m_Lx = 0;
    key->m_Ly = 0;
    key->m_Rx = 0;
    key->m_Ry = 0;
}

void classPAD_WORK::stopKeyEvent(KEY_INFO *key) {
    key->m_Rep &= KEY_MASK_SYSTEM;
    key->m_Onon &= KEY_MASK_SYSTEM;
    key->m_On = key->m_Now & KEY_MASK_SYSTEM;
    key->m_Push &= KEY_MASK_SYSTEM;
    key->m_Rel &= KEY_MASK_SYSTEM;
    key->m_RawRx = 0x80;
    key->m_RawRy = 0x80;
    key->m_RawLx = 0x80;
    key->m_RawLy = 0x80;
    key->m_PressRight = 0;
    key->m_PressLeft = 0;
    key->m_PressUp = 0;
    key->m_PressDown = 0;
    key->m_PressTriangle = 0;
    key->m_PressCircle = 0;
    key->m_PressCross = 0;
    key->m_PressSquare = 0;
    key->m_PressL1 = 0;
    key->m_PressR1 = 0;
    key->m_PressL2 = 0;
    key->m_PressR2 = 0;
    key->m_Lx = 0;
    key->m_Ly = 0;
    key->m_Rx = 0;
    key->m_Ry = 0;
}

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

void classPAD_WORK::Pad_act_set(u32 act, u32 time) {
    PAD_ACT *p = m_Act;
    u32 i = 0;
    while (p->m_Flag) {
        i++;
        p++;
        if (i >= ACT_NUM) {
            return;
        }
    }
    p->m_Flag = act >> 24;
    p->m_Power = act >> 16;
    p->m_Start = act >> 8;
    p->m_End = act;
    p->m_Time = time >> 16;
    p->m_Delay = time + 1;
    p->m_Step = 0;
    p->m_Sum = 0;
}

void classPAD_WORK::moveAct() {
    PAD_ACT *p = m_Act;
    u32 i = 0;
    m_Motor[0] = 0;
    m_Motor[1] = 0;
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_VIB) || !m_ActOn) {
        Pad_act_all_stop();
    } else if (!bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_VIB)) {
        for (; i < ACT_NUM; i++, p++) {
            if (p->m_Flag & (PAD_ACT::FLAG_SMALL | PAD_ACT::FLAG_LARGE)) {
                if (p->m_Delay) {
                    p->m_Delay--;
                } else if (p->m_Time) {
                    moveAct(i);
                    p->m_Time--;
                } else {
                    stopAct(i);
                }
            }
        }
    }
    if (!bitCkTop(&Sys.m_Flag584, cSys::NO584_INTERRUPT)) {
        scePadSetActDirect(0, 0, m_Motor);
    }
}

void classPAD_WORK::moveAct(u32 no) {
    PAD_ACT *p = &m_Act[no];
    if (p->m_Flag & PAD_ACT::FLAG_SMALL) {
        m_Motor[0] = 1;
    }
    if (p->m_Flag & PAD_ACT::FLAG_FADE) {
        p->m_Power = p->m_Start;
        p->m_Step = ((p->m_Start - p->m_End) * 16) / p->m_Time;
        p->m_Flag &= PAD_ACT::FLAG_SMALL | PAD_ACT::FLAG_LARGE;
        p->m_Sum = 0;
    }
    if (p->m_Flag & PAD_ACT::FLAG_LARGE) {
        if (p->m_Sum) {
            p->m_Power = (p->m_Start * 16 - p->m_Sum) / 16;
        }
        if (m_Motor[1] < p->m_Power) {
            m_Motor[1] = p->m_Power;
        }
    }
    if (p->m_Step) {
        p->m_Sum += p->m_Step;
    }
}

void classPAD_WORK::stopAct(u32 no) {
    m_Act[no].m_Flag = 0;
}

void classPAD_WORK::Pad_act_all_stop() {
    PAD_ACT *p = m_Act;
    int i = ACT_NUM;
    while (i--) {
        p->m_Flag = 0;
        p++;
    }
}

/* Shows the buttons of a player on the screen. GUESS: nothing calls this function, all that is left of it in the game is its text */
void dispKey(const KEY_INFO *key) {
    DebugPrintf(0, 0, 0, "ON   %08X", (u32)key->m_On);
    DebugPrintf(0, 1, 0, "PUSH %08X", (u32)key->m_Push);
    DebugPrintf(0, 2, 0, "REL  %08X", (u32)key->m_Rel);
    DebugPrintf(0, 3, 0, "ONON %08X", (u32)key->m_Onon);
    DebugPrintf(0, 4, 0, "REP  %08X", (u32)key->m_Rep);
}

/* Plays the record from its beginning. GUESS: nothing calls this function, all that is left of it in the game is its last instruction */
void startReplay() {
    ReplayNo = 0;
}

void classPAD_WORK::replay() {
    if (flagTest(Sys.m_StopFlag[0], cSys::STOP_REPLAY)) {
        for (int i = 0; i < 32; i++) {
            m_Data.m_Byte[i] = Replay.m_pData[ReplayNo][i];
        }
        ReplayNo++;
        if (ReplayNo >= ReplayNum) {
            bitOff(Sys.m_StopFlag[0], cSys::STOP_REPLAY);
        }
    }
}
