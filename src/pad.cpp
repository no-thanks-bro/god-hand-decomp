#include <new>
#include "pad.h"
#include "bit.h"
#include "cCamera.h"
#include "include_asm.h"
#include "math.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"

f32 Diff_theta(f32 to, f32 from); /* GUESS: the name; to - from, between -PI and PI */

/* GUESS: the names. Set by move() after the arrangement of the buttons */
u64 KeyMask0 = 0;
u64 KeyMask1 = 0;
u64 KeyMask2 = 0;

/* the buttons for each bit of KEY_INFO, for the two arrangements */
u32 KeyTable[2][64] = {
    {
        0x20, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x20, 0x800, 0x800, 0x800,
        0x1000, 0x4000, 0x2000, 0x8000,
        0x20, 0x40, 0x10, 0x80,
        0x10, 0x40, 0x80, 0x20,
        0x4, 0x1, 0x200, 0x800,
        0x8, 0x2, 0x400, 0x100,
        0x10000, 0x20000, 0x40000, 0x80000,
        0x100000, 0x200000, 0x400000, 0x800000,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
    },
    {
        0x20, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x20, 0x800, 0x800, 0x800,
        0x1000, 0x4000, 0x2000, 0x8000,
        0x60, 0x10, 0x80, 0x20,
        0x10, 0x40, 0x80, 0x20,
        0x4, 0x1, 0x200, 0x800,
        0x8, 0x2, 0x400, 0x100,
        0x10000, 0x20000, 0x40000, 0x80000,
        0x100000, 0x200000, 0x400000, 0x800000,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
        0x0, 0x0, 0x0, 0x0,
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
    m_Setup.m_Step = 0;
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

INCLUDE_ASM(move__13classPAD_WORK);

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
    bool isOut;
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

INCLUDE_ASM(setKey__13classPAD_WORKP8KEY_INFOP8PAD_INFO);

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

INCLUDE_ASM(setPad__13classPAD_WORKP8PAD_INFOi);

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

INCLUDE_ASM(replay__13classPAD_WORK);
