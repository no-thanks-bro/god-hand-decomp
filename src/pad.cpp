#include <new>
#include "pad.h"
#include "bit.h"
#include "cCamera.h"
#include "sde_testmenu.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"
#include "turn.h"
#include "vec.h"


/* GUESS: the names. A record that is played in place of the first controller */
struct REPLAY {
    u8 (*m_pData)[PAD_DATA::SIZE]; /* 0x00 */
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
enum {
    KEY_TABLE_NUM = 64
};
u32 KeyTable[2][KEY_TABLE_NUM] = {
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
    }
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
    cSys *pSys = &Sys;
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
    setPad(&pSys->m_Pad[0], 1);
    setKey(&pSys->m_Key, &pSys->m_Pad[0]);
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
        setPad(&pSys->m_Pad[1], 0);
    } else {
        setPad(&pSys->m_Pad[1], 0);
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

void classPAD_WORK::setKey(KEY_INFO *pKey, PAD_INFO *pPad) {
    pKey->m_Rep = 0;
    pKey->m_Old = pKey->m_Now;
    pKey->m_StickOld = pKey->m_Stick;
    pKey->m_Now = 0;
    pKey->m_Onon = 0;
    pKey->m_Stick = 0;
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
    for (u32 i = 0; i < KEY_TABLE_NUM; i++) {
        if (pPad->m_On & *table) {
            pKey->m_Now |= bit;
        }
        if (pPad->m_Rep & *table) {
            pKey->m_Rep |= bit;
        }
        if (pPad->m_Onon & *table) {
            pKey->m_Onon |= bit;
        }
        table++;
        bit <<= 1;
    }
    if (pPad->m_Lx > 0) {
        pKey->m_Stick |= STICK_L_RIGHT;
    }
    if (pPad->m_Lx < 0) {
        pKey->m_Stick |= STICK_L_LEFT;
    }
    if (pPad->m_Ly > 0) {
        pKey->m_Stick |= STICK_L_UP;
    }
    if (pPad->m_Ly < 0) {
        pKey->m_Stick |= STICK_L_DOWN;
    }
    if (pPad->m_Rx > 0) {
        pKey->m_Stick |= STICK_R_RIGHT;
    }
    if (pPad->m_Rx < 0) {
        pKey->m_Stick |= STICK_R_LEFT;
    }
    if (pPad->m_Ry > 0) {
        pKey->m_Stick |= STICK_R_UP;
    }
    if (pPad->m_Ry < 0) {
        pKey->m_Stick |= STICK_R_DOWN;
    }
    pKey->m_Push = (pKey->m_Now ^ pKey->m_Old) & pKey->m_Now;
    pKey->m_Rel = (pKey->m_Now ^ pKey->m_Old) & pKey->m_Old;
    pKey->m_StickPush = (pKey->m_Stick ^ pKey->m_StickOld) & pKey->m_Stick;
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_KEY) && !flagTest(Sys.m_StopFlag[0], cSys::STOP_REPLAY)) {
        stopKey(pKey);
    } else if (flagTest(Sys.m_StopFlag[0], cSys::STOP_KEY_EVENT)) {
        stopKeyEvent(pKey);
    } else {
        pKey->m_On = pKey->m_Now;
        pKey->m_RawRx = pPad->m_RawRx;
        pKey->m_RawRy = pPad->m_RawRy;
        pKey->m_RawLx = pPad->m_RawLx;
        pKey->m_RawLy = pPad->m_RawLy;
        pKey->m_PressRight = pPad->m_PressRight;
        pKey->m_PressLeft = pPad->m_PressLeft;
        pKey->m_PressUp = pPad->m_PressUp;
        pKey->m_PressDown = pPad->m_PressDown;
        pKey->m_PressTriangle = pPad->m_PressTriangle;
        pKey->m_PressCircle = pPad->m_PressCircle;
        pKey->m_PressCross = pPad->m_PressCross;
        pKey->m_PressSquare = pPad->m_PressSquare;
        pKey->m_PressL1 = pPad->m_PressL1;
        pKey->m_PressR1 = pPad->m_PressR1;
        pKey->m_PressL2 = pPad->m_PressL2;
        pKey->m_PressR2 = pPad->m_PressR2;
        pKey->m_Lx = pPad->m_Lx;
        pKey->m_Ly = pPad->m_Ly;
        pKey->m_Rx = pPad->m_Rx;
        pKey->m_Ry = pPad->m_Ry;
        pKey->m_Angle = pPad->m_Angle;
        pKey->m_WorldAngle = pPad->m_WorldAngle;
        setTurn(pKey);
    }
}

int classPAD_WORK::setTurn(KEY_INFO *pKey) {
    pKey->m_Turn = 0;
    if (pKey->m_Lx != 0 || pKey->m_Ly != 0) {
        f32 angle = Diff_theta(pKey->m_AngleOld, pKey->m_Angle);
        if (angle > PI / 4.0f || angle < -PI / 4.0f) {
            pKey->m_Turn += 2;
        }
        if (angle > PI / 2.0f || angle < -PI / 2.0f) {
            pKey->m_Turn += 2;
        }
        if (angle > RAD(135.0f) || angle < -RAD(135.0f)) {
            pKey->m_Turn += 4;
        }
    }
    pKey->m_AngleOld = pKey->m_Angle;
    return pKey->m_Turn;
}

void classPAD_WORK::stopKey(KEY_INFO *pKey) {
    pKey->m_Rep &= KEY_MASK_SYSTEM;
    pKey->m_Onon &= KEY_MASK_SYSTEM;
    pKey->m_On = pKey->m_Now & KEY_MASK_SYSTEM;
    pKey->m_Push &= KEY_MASK_SYSTEM;
    pKey->m_Rel &= KEY_MASK_SYSTEM;
    pKey->m_RawRx = 0x80;
    pKey->m_RawRy = 0x80;
    pKey->m_RawLx = 0x80;
    pKey->m_RawLy = 0x80;
    pKey->m_PressRight = 0;
    pKey->m_PressLeft = 0;
    pKey->m_PressUp = 0;
    pKey->m_PressDown = 0;
    pKey->m_PressTriangle = 0;
    pKey->m_PressCircle = 0;
    pKey->m_PressCross = 0;
    pKey->m_PressSquare = 0;
    pKey->m_PressL1 = 0;
    pKey->m_PressR1 = 0;
    pKey->m_PressL2 = 0;
    pKey->m_PressR2 = 0;
    pKey->m_Lx = 0;
    pKey->m_Ly = 0;
    pKey->m_Rx = 0;
    pKey->m_Ry = 0;
}

void classPAD_WORK::stopKeyEvent(KEY_INFO *pKey) {
    pKey->m_Rep &= KEY_MASK_SYSTEM;
    pKey->m_Onon &= KEY_MASK_SYSTEM;
    pKey->m_On = pKey->m_Now & KEY_MASK_SYSTEM;
    pKey->m_Push &= KEY_MASK_SYSTEM;
    pKey->m_Rel &= KEY_MASK_SYSTEM;
    pKey->m_RawRx = 0x80;
    pKey->m_RawRy = 0x80;
    pKey->m_RawLx = 0x80;
    pKey->m_RawLy = 0x80;
    pKey->m_PressRight = 0;
    pKey->m_PressLeft = 0;
    pKey->m_PressUp = 0;
    pKey->m_PressDown = 0;
    pKey->m_PressTriangle = 0;
    pKey->m_PressCircle = 0;
    pKey->m_PressCross = 0;
    pKey->m_PressSquare = 0;
    pKey->m_PressL1 = 0;
    pKey->m_PressR1 = 0;
    pKey->m_PressL2 = 0;
    pKey->m_PressR2 = 0;
    pKey->m_Lx = 0;
    pKey->m_Ly = 0;
    pKey->m_Rx = 0;
    pKey->m_Ry = 0;
}

void classPAD_WORK::setPad(PAD_INFO *pPad, int port) {
    PAD_DATA none;
    memset(&none, 0, sizeof(none));
    none.m_Byte[4] = 0x80;
    none.m_Byte[5] = 0x80;
    none.m_Byte[6] = 0x80;
    none.m_Byte[7] = 0x80;
    PAD_DATA *pData = &m_Data;
    if (port == 1) {
        replay();
    }
    if (port == 2) {
        pData = &m_Data2;
    }
    if (port == 0) {
        pData = &none;
    }
    pPad->m_OnOld = pPad->m_On;
    pPad->m_On = (pData->m_Byte[2] << 8) | pData->m_Byte[3];
    if (pPad->m_StickToCross) {
        if (!(pPad->m_On & (PAD_LEFT | PAD_RIGHT))) {
            if (pPad->m_RawLx > 0xB0) {
                pPad->m_On |= PAD_LEFT;
            }
            if (pPad->m_RawLx < 0x50) {
                pPad->m_On |= PAD_RIGHT;
            }
        }
        if (!(pPad->m_On & (PAD_UP | PAD_DOWN))) {
            if (pPad->m_RawLy > 0xB0) {
                pPad->m_On |= PAD_UP;
            }
            if (pPad->m_RawLy < 0x50) {
                pPad->m_On |= PAD_DOWN;
            }
        }
    }
    pPad->m_Rx = stickValue(0xFF - pData->m_Byte[4]);
    pPad->m_Ry = stickValue(pData->m_Byte[5]);
    if ((pPad->m_Rx > 0x40 || pPad->m_Rx < -0x40) && pPad->m_Ry == 0) {
        pPad->m_Ry = pData->m_Byte[5] - 0x80;
    }
    if ((pPad->m_Ry > 0x40 || pPad->m_Ry < -0x30) && pPad->m_Rx == 0) {
        pPad->m_Rx = 0x7F - pData->m_Byte[4];
    }
    pPad->m_Lx = stickValue(0xFF - pData->m_Byte[6]);
    pPad->m_Ly = stickValue(pData->m_Byte[7]);
    if ((pPad->m_Lx > 0x40 || pPad->m_Lx < -0x40) && pPad->m_Ly == 0) {
        pPad->m_Ly = pData->m_Byte[7] - 0x80;
    }
    if ((pPad->m_Ly > 0x40 || pPad->m_Ly < -0x40) && pPad->m_Lx == 0) {
        pPad->m_Lx = 0x7F - pData->m_Byte[6];
    }
    if (pPad->m_Lx > 0x50) {
        pPad->m_On |= PAD_LSTICK_RIGHT;
    }
    if (pPad->m_Lx < -0x50) {
        pPad->m_On |= PAD_LSTICK_LEFT;
    }
    if (pPad->m_Ly > 0x50) {
        pPad->m_On |= PAD_LSTICK_UP;
    }
    if (pPad->m_Ly < -0x50) {
        pPad->m_On |= PAD_LSTICK_DOWN;
    }
    if (pPad->m_Rx > 0x50) {
        pPad->m_On |= PAD_RSTICK_RIGHT;
    }
    if (pPad->m_Rx < -0x50) {
        pPad->m_On |= PAD_RSTICK_LEFT;
    }
    if (pPad->m_Ry > 0x50) {
        pPad->m_On |= PAD_RSTICK_UP;
    }
    if (pPad->m_Ry < -0x50) {
        pPad->m_On |= PAD_RSTICK_DOWN;
    }
    pPad->m_Push = (pPad->m_On ^ pPad->m_OnOld) & pPad->m_On;
    pPad->m_Rel = (pPad->m_On ^ pPad->m_OnOld) & pPad->m_OnOld;
    pPad->m_RawRx = pData->m_Byte[4];
    pPad->m_RawRy = pData->m_Byte[5];
    pPad->m_RawLx = pData->m_Byte[6];
    pPad->m_RawLy = pData->m_Byte[7];
    pPad->m_PressRight = pData->m_Byte[8];
    pPad->m_PressLeft = pData->m_Byte[9];
    pPad->m_PressUp = pData->m_Byte[10];
    pPad->m_PressDown = pData->m_Byte[11];
    pPad->m_PressTriangle = pData->m_Byte[12];
    pPad->m_PressCircle = pData->m_Byte[13];
    pPad->m_PressCross = pData->m_Byte[14];
    pPad->m_PressSquare = pData->m_Byte[15];
    pPad->m_PressL1 = pData->m_Byte[16];
    pPad->m_PressR1 = pData->m_Byte[17];
    pPad->m_PressL2 = pData->m_Byte[18];
    pPad->m_PressR2 = pData->m_Byte[19];
    pPad->m_Connected = isConnected(port);
    pPad->m_Angle = capVu0Atan2(-pPad->m_Lx, pPad->m_Ly);
    cVec target = CamWork()->m_Target;
    cVec pos = CamWork()->m_Pos;
    cVec dir = target - pos;
    pPad->m_WorldAngle = Adjust_theta(pPad->m_Angle + capVu0Atan2(dir.x, dir.z));
    int rate = 1;
    if (Sys.m_FrameRate == 1) {
        rate = 2;
    }
    for (int i = 31; i >= 0; i--) {
        if (pPad->m_On & pPad->m_Push & (1 << i)) {
            pPad->m_RepTime[i] = rate * 10;
            bitOn(pPad->m_Rep, i);
            pPad->m_OnonTime[i] = rate * 6;
            bitOn(pPad->m_Onon, i);
        } else if (pPad->m_On & (1 << i)) {
            if (pPad->m_RepTime[i]) {
                pPad->m_RepTime[i]--;
                bitOff(pPad->m_Rep, i);
            } else {
                pPad->m_RepTime[i] = rate * 2;
                bitOn(pPad->m_Rep, i);
            }
            if (pPad->m_OnonTime[i]) {
                pPad->m_OnonTime[i]--;
                bitOff(pPad->m_Onon, i);
            } else {
                pPad->m_OnonTime[i] = rate * 2;
                bitOn(pPad->m_Onon, i);
            }
        } else {
            bitOff(pPad->m_Rep, i);
            pPad->m_RepTime[i] = 0;
            bitOff(pPad->m_Onon, i);
            pPad->m_OnonTime[i] = 0;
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
void dispKey(const KEY_INFO *pKey) {
    DebugPrintf(0, 0, 0, "ON   %08X", (u32)pKey->m_On);
    DebugPrintf(0, 1, 0, "PUSH %08X", (u32)pKey->m_Push);
    DebugPrintf(0, 2, 0, "REL  %08X", (u32)pKey->m_Rel);
    DebugPrintf(0, 3, 0, "ONON %08X", (u32)pKey->m_Onon);
    DebugPrintf(0, 4, 0, "REP  %08X", (u32)pKey->m_Rep);
}

/* Plays the record from its beginning. GUESS: nothing calls this function, all that is left of it in the game is its last instruction */
void startReplay() {
    ReplayNo = 0;
}

void classPAD_WORK::replay() {
    if (flagTest(Sys.m_StopFlag[0], cSys::STOP_REPLAY)) {
        for (int i = 0; i < PAD_DATA::SIZE; i++) {
            m_Data.m_Byte[i] = Replay.m_pData[ReplayNo][i];
        }
        ReplayNo++;
        if (ReplayNo >= ReplayNum) {
            bitOff(Sys.m_StopFlag[0], cSys::STOP_REPLAY);
        }
    }
}
