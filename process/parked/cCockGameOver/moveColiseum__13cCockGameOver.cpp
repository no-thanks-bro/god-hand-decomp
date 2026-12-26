/* 0x13db50, 95.65%, whole code right. COL is a union with a u32 and has no constructor (even an empty one puts it on the stack): that was the cause.
   Left: 0x00FFFFFF gets $s1, the pointer to m_ColiseumWork[1] $s2, the game has them the other way round, and `addiu $a0, $s7, 0x310` stands before `or $a1`
   in case 3. tools/permute.py came to 99.52% by turning the test in case 5 round (STEP_FADE == m_Step) and one more step; go on from there.
   Give each COL a name of its own when it lands. */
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
        {
        COL to;
        to.r = 0x80;
        to.g = 0x80;
        to.b = 0x80;
        to.a = 0x80;
        m_ColiseumWork[4].SetColorAnimNormal(to, 1);
        }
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
        {
        COL from;
        COL to;
        from.r = 0x80;
        from.g = 0x80;
        from.b = 0x80;
        from.a = 0x80;
        to.r = 0xD0;
        to.g = 0xD0;
        to.b = 0xD0;
        to.a = 0;
        m_ColiseumWork[4].SetColorAnimNormal(from, to, 15);
        }
        m_ColiseumWork[1].SetDisp(true);
        {
        COL from;
        COL to;
        from.r = 0;
        from.g = 0;
        from.b = 0;
        from.a = 0;
        to.r = 0x80;
        to.g = 0x80;
        to.b = 0x80;
        to.a = 0x80;
        m_ColiseumWork[1].SetColorAnimNormal(from, to, 6);
        }
        m_ColiseumTimer = 6;
        m_ColiseumStep++;
        break;
    case 4:
        if (m_ColiseumTimer == 0) {
            {
            COL from;
            COL to;
            from.r = 0x80;
            from.g = 0x80;
            from.b = 0x80;
            from.a = 0x80;
            to.r = 0xD0;
            to.g = 0xD0;
            to.b = 0xD0;
            to.a = 0x80;
            m_ColiseumWork[1].SetColorAnimSin(from, to, 6);
            }
            m_ColiseumStep++;
        } else {
            m_ColiseumTimer--;
        }
        break;
    case 5:
        if (m_Step == STEP_FADE) {
            m_ColiseumStep++;
        }
        break;
    case 6:
        m_ColiseumWork[3].SetDisp(true);
        {
        COL from;
        COL to;
        from.r = 0x80;
        from.g = 0x80;
        from.b = 0x80;
        from.a = 0;
        to.r = 0x80;
        to.g = 0x80;
        to.b = 0x80;
        to.a = 0x80;
        m_ColiseumWork[3].SetColorAnimNormal(from, to, 30);
        }
        m_ColiseumStep++;
        break;
    case 7:
        break;
    }
}
