#include <new>
#include "include_asm.h"
#include "slot_reel.h"
#include "bit.h"
#include "capVu0.h"
#include "vec.h"

SlotReel1::SlotReel1() {
    m_SpeedMax = 0.1342561f;
    m_Flag = 0;
    setStep(STEP_INIT);
}

void SlotReel1::initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum) {
    if (pObj && pPatt && pattNum <= PATT_MAX) {
        SlotReelBase::initialize(pObj, pPatt, pattNum);
    }
}

INCLUDE_ASM(move__9SlotReel1);

SlotReel2::SlotReel2() {
    m_SpeedMax = 0.1342561f;
    m_Flag = 0;
}

void SlotReel2::initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum) {
    if (pObj && pPatt && pattNum <= PATT_MAX) {
        SlotReelBase::initialize(pObj, pPatt, pattNum);
        setStep(STEP_INIT);
    }
}

INCLUDE_ASM(move__9SlotReel2);

SlotReelBase::SlotReelBase() {
    clearPatt();
    updatePatt();
}

void SlotReelBase::initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum) {
    if (pObj && pPatt && pattNum <= PATT_MAX) {
        m_PattNum = pattNum;
        m_pObj = pObj;
        for (int i = 0; i < m_PattNum; i++) {
            m_Patt[i] = pPatt[i];
        }
    }
}

bool SlotReelBase::getPos(cVec &pos) {
    if (m_pObj) {
        return false;
    }
    pos = *m_pObj->m_pPos;
    return true;
}

void SlotReelBase::clearPatt() {
    for (int i = 0; i < PATT_MAX; i++) {
        m_Patt[i] = PATT_ANY;
    }
}

/* which pictures can be seen now */
void SlotReelBase::updatePatt() {
    int no = (u32)(getAngle() / (360.0f / m_PattNum));
    if (no == m_PattNum - 1) {
        m_NextPatt = m_Patt[0];
    } else {
        m_NextPatt = m_Patt[no + 1];
    }
    m_NowPatt = m_Patt[no];
    if (no == 0) {
        m_LastPatt = m_Patt[m_PattNum - 1];
    } else {
        m_LastPatt = m_Patt[no - 1];
    }
}

void SlotReelBase::setSpeed(f32 speed) {
    if (m_pObj) {
        m_Speed = speed;
        m_pObj->setRotSpeed(cVec(speed, 0.0f, 0.0f));
    }
}

void SlotReelBase::addSpeed(f32 add, f32 max) {
    m_Speed += add;
    if (max > 0.0f) {
        if (m_Speed > max) {
            m_Speed = max;
        }
    } else {
        if (m_Speed < max) {
            m_Speed = max;
        }
    }
    setSpeed(m_Speed);
}

f32 SlotReelBase::getAngle() {
    if (m_pObj == 0) {
        return 0.0f;
    }
    f32 angle = m_pObj->m_Rot.x * (180.0f / PI);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    angle += 0.01f;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}
