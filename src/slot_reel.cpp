#include <new>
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

void SlotReel1::move() {
    if (m_pObj == 0) {
        return;
    }
    switch (m_Step) {
    case STEP_INIT:
        m_Flag = 0;
        setSpeed(0.0f);
        m_StopAngle = 0.0f;
        for (int i = 0; i < LINE_NUM; i++) {
            m_StopPatt[i] = PATT_ANY;
            m_NgPatt[0][i] = PATT_ANY;
            m_NgPatt[1][i] = PATT_ANY;
            m_NgPatt[2][i] = PATT_ANY;
            m_ResultPatt[i] = PATT_ANY;
        }
        m_Timer = 30;
        bitOn(m_Flag, FLAG_READY);
        setStep(STEP_WAIT);
        break;
    case STEP_WAIT:
        break;
    case STEP_START:
        if (!countDown()) {
            addSpeed(0.5f * (PI / 180.0f), m_SpeedMax);
        } else {
            bitOn(m_Flag, FLAG_ROT);
            setStep(STEP_ROT);
        }
        break;
    case STEP_ROT:
        break;
    case STEP_STOP: {
        bitOff(m_Flag, FLAG_ROT);
        int no = (int)(getAngle() / (360.0f / PATT_MAX)) + 1;
        if (no >= PATT_MAX) {
            no -= PATT_MAX;
        }
        if (isStopPatt(1)) {
            bool isFound = false;
            int n = no;
            for (int i = 0; i <= m_SlipNum; i++) {
                int next = no + i;
                while (next >= PATT_MAX) {
                    next -= PATT_MAX;
                }
                if (m_Patt[next] == m_StopPatt[1]) {
                    n = next;
                    m_StopAngle = n * (360.0f / PATT_MAX);
                    isFound = true;
                    break;
                }
            }
            if (!isFound) {
                m_StopAngle = no * (360.0f / PATT_MAX);
            }
            setResult(n);
        } else if (isStopPatt(2)) {
            bool isFound = false;
            int n = no;
            for (int i = 0; i <= m_SlipNum; i++) {
                int last = n - 1;
                if (last < 0) {
                    last += PATT_MAX;
                } else if (last >= PATT_MAX) {
                    last -= PATT_MAX;
                }
                if (m_Patt[last] == m_StopPatt[2]) {
                    m_StopAngle = n * (360.0f / PATT_MAX);
                    isFound = true;
                    break;
                }
                n++;
                if (n >= PATT_MAX) {
                    n -= PATT_MAX;
                }
            }
            if (!isFound) {
                m_StopAngle = no * (360.0f / PATT_MAX);
                setResult(no);
            } else {
                setResult(n);
            }
        } else if (isStopPatt(0)) {
            bool isFound = false;
            int n = no;
            for (int i = 0; i <= m_SlipNum; i++) {
                if (m_Patt[addNo(n, 1)] == m_StopPatt[0]) {
                    m_StopAngle = n * (360.0f / PATT_MAX);
                    isFound = true;
                    break;
                }
                n++;
                if (n >= PATT_MAX) {
                    n -= PATT_MAX;
                }
            }
            if (!isFound) {
                m_StopAngle = no * (360.0f / PATT_MAX);
                setResult(no);
            } else {
                setResult(n);
            }
        } else if (!bitTest(m_Flag, FLAG_FREE)) {
            int n = no;
            while (1) {
                int isNg = false;
                int line = n + 1;
                if (line >= PATT_MAX) {
                    line -= PATT_MAX;
                }
                for (int i = 0; i < LINE_NUM; i++) {
                    if (m_Patt[line] == m_NgPatt[0][i]) {
                        isNg = true;
                        break;
                    }
                }
                if (isNg) {
                    n++;
                    if (n >= PATT_MAX) {
                        n -= PATT_MAX;
                    }
                    continue;
                }
                for (int i = 0; i < LINE_NUM; i++) {
                    if (m_Patt[n] == m_NgPatt[1][i]) {
                        isNg = true;
                        break;
                    }
                }
                if (isNg) {
                    n++;
                    if (n >= PATT_MAX) {
                        n -= PATT_MAX;
                    }
                    continue;
                }
                line = n - 1;
                if (line < 0) {
                    line += PATT_MAX;
                }
                for (int i = 0; i < LINE_NUM; i++) {
                    if (m_Patt[line] == m_NgPatt[2][i]) {
                        isNg = true;
                        break;
                    }
                }
                if (isNg) {
                    n++;
                    if (n >= PATT_MAX) {
                        n -= PATT_MAX;
                    }
                    continue;
                }
                break;
            }
            m_StopAngle = n * (360.0f / PATT_MAX);
            setResult(n);
        } else {
            int n = no;
            while (1) {
                int isNg = false;
                int line = n + 1;
                if (line >= PATT_MAX) {
                    line -= PATT_MAX;
                }
                for (int i = 0; i < LINE_NUM; i++) {
                    if (m_Patt[line] == m_NgPatt[0][i]) {
                        isNg = true;
                        break;
                    }
                }
                if (isNg) {
                    n++;
                    if (n >= PATT_MAX) {
                        n -= PATT_MAX;
                    }
                    continue;
                }
                for (int i = 0; i < LINE_NUM; i++) {
                    if (m_Patt[n] == m_NgPatt[1][i]) {
                        isNg = true;
                        break;
                    }
                }
                if (isNg) {
                    n++;
                    if (n >= PATT_MAX) {
                        n -= PATT_MAX;
                    }
                    continue;
                }
                line = n - 1;
                if (line < 0) {
                    line += PATT_MAX;
                }
                for (int i = 0; i < LINE_NUM; i++) {
                    if (m_Patt[line] == m_NgPatt[2][i]) {
                        isNg = true;
                        break;
                    }
                }
                if (isNg) {
                    n++;
                    if (n >= PATT_MAX) {
                        n -= PATT_MAX;
                    }
                    continue;
                }
                break;
            }
            m_StopAngle = n * (360.0f / PATT_MAX);
            setResult(n);
        }
        setStep(STEP_STOP_WAIT);
    }
    case STEP_STOP_WAIT:
        if (getAngleTo(m_StopAngle) <= m_Speed * (180.0f / PI)) {
            setSpeed(0.0f);
            m_pObj->m_Rot.x = Adjust_theta(m_StopAngle * (PI / 180.0f));
            m_pObj->setRotationOrder(4);
            m_pObj->calcParts();
            bitOn(m_Flag, FLAG_STOP);
            setStep(STEP_END);
        }
        break;
    case STEP_END:
        break;
    }
    updatePatt();
}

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

void SlotReel2::move() {
    if (m_pObj == 0) {
        return;
    }
    switch (m_Step) {
    case STEP_INIT:
        m_Flag = 0;
        setSpeed(0.0f);
        m_StopPatt = PATT_ANY;
        m_StopLine = 0;
        m_NgPatt[0] = PATT_ANY;
        m_NgPatt[1] = PATT_ANY;
        m_NgPatt[2] = PATT_ANY;
        m_ResultPatt[0] = PATT_ANY;
        m_ResultPatt[1] = PATT_ANY;
        m_ResultPatt[2] = PATT_ANY;
        bitOn(m_Flag, FLAG_READY);
        m_Timer = 30;
        setStep(STEP_WAIT);
        break;
    case STEP_WAIT:
        break;
    case STEP_START:
        if (countDown()) {
            bitOn(m_Flag, FLAG_ROT);
            setStep(STEP_ROT);
        } else {
            addSpeed(0.5f * (PI / 180.0f), m_SpeedMax);
        }
        break;
    case STEP_ROT:
        break;
    case STEP_STOP: {
        bitOff(m_Flag, FLAG_ROT);
        int no = addNo((int)(getAngle() / (360.0f / PATT_MAX)), 1);
        if (m_StopPatt != PATT_ANY) {
            switch (m_StopLine) {
            case 0:
                while (m_Patt[addNo(no, 1)] != m_StopPatt) {
                    no++;
                    if (no >= PATT_MAX) {
                        no -= PATT_MAX;
                    }
                }
                break;
            case 1:
                while (!isStopPatt(no)) {
                    no++;
                    if (no >= PATT_MAX) {
                        no -= PATT_MAX;
                    }
                }
                break;
            case 2:
                while (m_Patt[subNo(no, 1)] != m_StopPatt) {
                    no++;
                    if (no >= PATT_MAX) {
                        no -= PATT_MAX;
                    }
                }
                break;
            }
            m_StopAngle = no * (360.0f / PATT_MAX);
        } else {
            while (isNgPatt(addNo(no, 1)) || isNgPatt(addNo(no, 0)) || isNgPatt(subNo(no, 1))) {
                no++;
                if (no >= PATT_MAX) {
                    no -= PATT_MAX;
                }
            }
            m_StopAngle = no * (360.0f / PATT_MAX);
        }
        m_ResultPatt[0] = m_Patt[addNo(no, 1)];
        m_ResultPatt[1] = m_Patt[no];
        m_ResultPatt[2] = m_Patt[subNo(no, 1)];
    }
    case STEP_STOP_WAIT:
        if (getAngleTo(m_StopAngle) <= m_Speed * (180.0f / PI)) {
            setSpeed(0.0f);
            m_pObj->m_Rot.x = Adjust_theta(m_StopAngle * (PI / 180.0f));
            m_pObj->setRotationOrder(4);
            m_pObj->calcParts();
            bitOn(m_Flag, FLAG_STOP);
            setStep(STEP_END);
        }
        break;
    case STEP_END:
        break;
    }
    updatePatt();
}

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
