/* 0x13db50, 25%. Calls, steps and members are right; open is only how a COL is built. The game keeps each COL in a register and sets its four bytes
   one after the other (and ~0xFF, or 0x80, and ~0xFF00, or 0x8000 ...), starting from a register that was never written. Excluded: a constructor with four u8
   (the bytes go through the stack), members `u32 r : 8` with a constructor, an inline function that returns a COL, plain assignments to a local,
   an initialiser list. Next idea: a union of a u32 and bit fields, or shifts and masks on a u32 in the setters; in case 3 one COL is a plain 0
   and another one comes from the stack (lw 0x0($sp)), so the one there has a constructor of its own or is shared by two calls. */
#include "cCockGameOver.h"

void cCockGameOver::moveColiseum() {
    switch (m_ColiseumStep) {
    case 0:
        m_ColiseumTimer = 8;
        m_ColiseumStep++;
        break;
    case 1:
        if (m_ColiseumTimer) {
            m_ColiseumTimer--;
            break;
        }
        m_ColiseumWork[4].SetColorAnimNormal(COL(0x80, 0x80, 0x80, 0x80), 1);
        m_ColiseumWork[4].SetDisp(true);
        m_ColiseumStep++;
        break;
    case 2:
        m_ColiseumTimer = 20;
        m_ColiseumWork[0].SetDisp(true);
        m_ColiseumWork[2].SetDisp(true);
        m_ColiseumWork[2].SetScaleXAnimNormal(1.0f, 0.0f, m_ColiseumTimer);
        m_ColiseumStep++;
        break;
    case 3:
        if (m_ColiseumTimer) {
            m_ColiseumTimer--;
            break;
        }
        m_ColiseumWork[4].SetColorAnimNormal(COL(0x80, 0x80, 0x80, 0x80), COL(0xD0, 0xD0, 0xD0, 0x80), 15);
        m_ColiseumWork[1].SetDisp(true);
        m_ColiseumWork[1].SetColorAnimNormal(COL(0, 0, 0, 0), COL(0x80, 0x80, 0x80, 0x80), 6);
        m_ColiseumTimer = 6;
        m_ColiseumStep++;
        break;
    case 4:
        if (m_ColiseumTimer) {
            m_ColiseumTimer--;
            break;
        }
        m_ColiseumWork[1].SetColorAnimSin(COL(0x80, 0x80, 0x80, 0x80), COL(0xD0, 0xD0, 0xD0, 0x80), 6);
        m_ColiseumStep++;
        break;
    case 5:
        if (m_Step == STEP_FADE) {
            m_ColiseumStep++;
        }
        break;
    case 6:
        m_ColiseumWork[3].SetDisp(true);
        m_ColiseumWork[3].SetColorAnimNormal(COL(0x80, 0x80, 0x80, 0), COL(0x80, 0x80, 0x80, 0x80), 30);
        m_ColiseumStep++;
        break;
    case 7:
        break;
    }
}
