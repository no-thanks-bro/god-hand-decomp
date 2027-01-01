#include <new>
#include "cOmbf.h"
#include "cSnd.h"
#include "rnd.h"

static void (cOmbf::*R0_func[])() = {
    &cOmbf::R0_move,
    &cOmbf::R0_die
};

cOmbf::cOmbf() {
}

cOmbf::~cOmbf() {
}

int cOmbf::Initialize() {
    cOmBase::Initialize();
    return 1;
}

void cOmbf::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOmbf::R0_move() {
    switch (m_Rno2) {
    case MOVE_INIT:
        m_StateTimer = 14;
        m_Rno2++;
    case MOVE_SINK:
        m_pPos->y -= 0.1f;
        if (m_StateTimer == 0) {
            m_Rno2++;
        } else {
            m_StateTimer--;
        }
        break;
    case MOVE_JUMP_INIT:
        m_StateTimer = 30;
        m_SeTimer = 15;
        Snd.SeCall(SE_BLK_CORE, 272, *this, 0, 0, 0, 0);
        m_MotionPosDiff.x = fRand1_1() * 0.2f;
        m_MotionPosDiff.y = 0.1f;
        m_MotionPosDiff.z = -0.1f;
        m_Rno2++;
    case MOVE_JUMP:
        addNullSpeedDir(m_Rot.y, 1.0f);
        m_Rot.x += RAD(-10.0f);
        m_MotionPosDiff -= 0.02f;
        if (m_StateTimer < 15) {
            m_Color.w -= 0.1f;
            m_ModelFlag |= MODEL_FADE;
            if (m_Color.w <= 0.15f) {
                m_Color.w = 0.0f;
                m_ModelFlag |= 2;
                m_ModelFlag &= ~MODEL_FADE;
            }
        }
        if (m_SeTimer != 0 && --m_SeTimer == 0) {
            Snd.SeCall(SE_BLK_CORE, 50, *this, 0, 0, 0, 0);
        }
        if (m_StateTimer != 0) {
            m_StateTimer--;
        } else {
            m_Rno2 = 0;
            m_Rno0 = R0_DIE;
        }
        break;
    }
}

void cOmbf::R0_die() {
    dieCommon();
}
