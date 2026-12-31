#include "cOmSub.h"
#include "cEmManage.h"
#include "cObj.h"
#include "fpu.h"
#include "include_asm.h"
#include "rnd.h"

int cOmSub::move() {
    if (!m_pParts) {
        return 0;
    }
    typedef u32 (cOmSub::*FUNC)(); /* u32: the compiler does not accept a table with the type of the functions themselves */
    FUNC func[] = { (FUNC)&cOmSub::move1, (FUNC)&cOmSub::move2, (FUNC)&cOmSub::move3 };
    return (this->*func[m_Type])();
}

int cOmSub::move1() {
    m_Count += g_EmManage.GetSpeedRate();
    cVec vibPos;
    cVec vibAng;
    getVibration(vibPos, vibAng);
    switch (m_Step) {
    case STEP_INIT: {
        f32 all = m_RateBegin + m_RateEnd;
        if (all > 1.0f) {
            m_RateBegin /= all;
            m_RateEnd /= all;
        }
        f32 sum = m_RateBegin + m_RateEnd;
        m_Time1 = m_Time0 * m_RateBegin;
        m_Time3 = m_Time0 * m_RateEnd;
        m_Time2 = m_Time0 - (m_Time1 + m_Time3);
        f32 rate = (1.0f - sum) / ((1.0f - sum) + sum * 0.5f);

        cVec evenPos;
        cVec allPos;
        vecSub(m_EndPos, m_StartPos, allPos);
        vecScale(allPos, rate, evenPos);
        cVec evenAng;
        cVec allAng;
        vecSub(m_EndAng, m_StartAng, allAng);
        vecScale(allAng, rate, evenAng);

        cVec restPos;
        cVec beginPos;
        cVec endPos;
        if (sum > 0.0f) {
            vecSub(allPos, evenPos, restPos);
            vecScale(restPos, m_RateBegin / sum, beginPos);
            vecSub(restPos, beginPos, endPos);
        } else {
            beginPos.set(0.0f, 0.0f, 0.0f);
            endPos.set(0.0f, 0.0f, 0.0f);
        }
        cVec restAng;
        cVec beginAng;
        cVec endAng;
        if (sum > 0.0f) {
            vecSub(allAng, evenAng, restAng);
            vecScale(restAng, m_RateBegin / sum, beginAng);
            vecSub(restAng, beginAng, endAng);
        } else {
            beginAng.set(0.0f, 0.0f, 0.0f);
            endAng.set(0.0f, 0.0f, 0.0f);
        }

        if (m_Time1 > 0.0f) {
            vecScale(beginPos, 2.0f / (m_Time1 * m_Time1), m_AccelPos);
            vecScale(beginAng, 2.0f / (m_Time1 * m_Time1), m_AccelAng);
        } else {
            m_AccelPos.set(0.0f, 0.0f, 0.0f);
            m_AccelAng.set(0.0f, 0.0f, 0.0f);
        }
        if (m_Time3 > 0.0f) {
            vecScale(endPos, -2.0f / (m_Time3 * m_Time3), m_BrakePos);
            vecScale(endAng, -2.0f / (m_Time3 * m_Time3), m_BrakeAng);
        } else {
            m_BrakePos.set(0.0f, 0.0f, 0.0f);
            m_BrakeAng.set(0.0f, 0.0f, 0.0f);
        }
        if (m_Time2 > 0.0f) {
            vecScale(evenPos, 1.0f / m_Time2, m_SpeedPos);
            vecScale(evenAng, 1.0f / m_Time2, m_SpeedAng);
        } else {
            vecScale(m_AccelPos, m_Time1, m_SpeedPos);
            vecScale(m_AccelAng, m_Time1, m_SpeedAng);
        }
        m_Count = 1.0f;
        m_Step++;
    }
    case STEP_BEGIN:
        if (m_Count <= m_Time1) {
            cVec pos;
            cVec ang;
            f32 way = m_Count * m_Count * 0.5f;
            vecScale(m_AccelPos, way, pos);
            vecScale(m_AccelAng, way, ang);
            vecAdd(pos, vibPos, pos);
            vecAdd(ang, vibAng, ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            break;
        }
        m_Step++;
    case STEP_EVEN_INIT:
        m_Step++;
    case STEP_EVEN:
        if (m_Count <= m_Time1 + m_Time2) {
            cVec pos;
            cVec ang;
            f32 way = m_Time1 * m_Time1 * 0.5f;
            vecScale(m_AccelPos, way, pos);
            vecScale(m_AccelAng, way, ang);
            cVec add;
            f32 time = m_Count - m_Time1;
            vecScale(m_SpeedPos, time, add);
            vecAdd(pos, add, pos);
            vecScale(m_SpeedAng, time, add);
            vecAdd(ang, add, ang);
            vecAdd(pos, vibPos, pos);
            vecAdd(ang, vibAng, ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            break;
        }
        m_Step++;
    case STEP_BRAKE_INIT:
        m_Step++;
    case STEP_BRAKE:
        if (m_Count <= m_Time1 + m_Time2 + m_Time3) {
            cVec pos;
            cVec ang;
            f32 way = m_Time1 * m_Time1 * 0.5f;
            vecScale(m_AccelPos, way, pos);
            vecScale(m_AccelAng, way, ang);
            cVec add;
            cVec even;
            f32 time = m_Count - (m_Time1 + m_Time2);
            vecScale(m_SpeedPos, m_Time2, add);
            vecAdd(pos, add, pos);
            vecScale(m_SpeedPos, time, even);
            vecScale(m_BrakePos, time * time * 0.5f, add);
            vecAdd(pos, even, pos);
            vecAdd(pos, add, pos);
            vecScale(m_SpeedAng, m_Time2, add);
            vecAdd(ang, add, ang);
            vecScale(m_SpeedAng, time, even);
            vecScale(m_BrakeAng, time * time * 0.5f, add);
            vecAdd(ang, even, ang);
            vecAdd(ang, add, ang);
            vecAdd(pos, vibPos, pos);
            vecAdd(ang, vibAng, ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            break;
        }
        m_Step++;
    case STEP_FINISH:
        movePosTo(m_EndPos);
        moveAngTo(m_EndAng);
        m_Step++;
    case STEP_END:
        return 0;
    }
    return 1;
}

int cOmSub::move2() {
    return 1;
}

int cOmSub::move3() {
    m_Count += 1.0f;
    cVec move;
    f32 rate = g_EmManage.GetSpeedRate();
    switch (m_Step) {
    case STEP3_INIT:
        if (m_Reverse == 1) {
            vecScale(m_AccelPos, -1.0f, m_AccelPos);
        }
        m_Count = 1.0f;
        m_Step++;
    case STEP3_FALL:
        vecScale(m_AccelPos, rate, move);
        vecAdd(m_SpeedPos, move, m_SpeedPos);
        vecScale(m_SpeedPos, rate, move);
        if (m_Flag & FLAG_GROUND) {
            if (m_AccelPos.y > 0.0f) {
                if (m_pPos->y + move.y < m_EndPos.y) {
                    addPos(move);
                    return 1;
                }
            } else {
                if (m_pPos->y + move.y > m_EndPos.y) {
                    addPos(move);
                    return 1;
                }
            }
            move = m_SpeedPos;
            move.y -= m_pPos->y + m_SpeedPos.y - m_EndPos.y;
            addPos(move);
            m_SpeedPos.y *= -m_BounceRate;
            if (fpuAbs(m_SpeedPos.y) > fpuAbs(m_AccelPos.y)) {
                return 1;
            }
        }
        m_Step++;
    case STEP3_FINISH:
        if (m_Flag & FLAG_GROUND) {
            vecSub(*m_pPos, m_StartPos, move);
            move.y = m_EndPos.y - m_StartPos.y;
        }
        setStartPos();
        addPos(move);
        m_Step++;
    case STEP3_END:
        return 0;
    }
    return 1;
}

void cOmSub::initMove1_pos(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end) {
    setObj(obj, parts);
    setMove1_pos(time, move, begin, end);
}

void cOmSub::setMove1_pos(u32 time, const cVec &move, f32 begin, f32 end) {
    setMove1(time, move, m_BaseAng, FLAG_KEEP_ANG, begin, end);
}

void cOmSub::initMove1_ang(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end, u32 flag) {
    flag |= FLAG_KEEP_POS;
    setObj(obj, parts);
    setMove1_ang(time, move, begin, end, flag);
}

void cOmSub::setMove1_ang(u32 time, const cVec &move, f32 begin, f32 end, u32 flag) {
    setMove1(time, m_BasePos, move, flag | FLAG_KEEP_POS, begin, end);
}

void cOmSub::setMove1(u32 time, const cVec &movePos, const cVec &moveAng, u32 flag, f32 begin, f32 end) {
    m_Flag = flag;
    m_Type = TYPE_1;
    m_Step = STEP_INIT;
    m_Time0 = time;
    m_MovePos = movePos;
    m_MoveAng = moveAng;
    m_RateBeginOrg = begin;
    m_RateEndOrg = end;
    m_RateBegin = begin;
    m_RateEnd = end;
    calcStartEnd();
    setStartPos();
    setReverse(false);
}

void cOmSub::initMove3_y(cObj *obj, int parts, const cVec &speed, f32 accel, f32 height, f32 bounce) {
    setObj(obj, parts);
    setMove3_y(speed, accel, height, bounce);
}

void cOmSub::setMove3_y(const cVec &speed, f32 accel, f32 height, f32 bounce) {
    m_Type = TYPE_3;
    m_Flag = FLAG_GROUND;
    m_Step = STEP3_INIT;
    m_MovePos.set(0.0f, height, 0.0f);
    m_AccelPos.set(0.0f, accel, 0.0f);
    m_SpeedPos = speed;
    m_BounceRate = bounce;
    calcStartEnd();
    setStartPos();
}

void cOmSub::getVibration(cVec &pos, cVec &ang) {
    if (m_Flag & FLAG_VIBRATION) {
        pos = m_MovePos;
        ang = m_MoveAng;
        if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
            pos = pos.normalize();
        }
        if (ang.x != 0.0f || ang.y != 0.0f || ang.z != 0.0f) {
            ang = ang.normalize();
        }
        pos = pos * 0.01f;
        ang = ang * (PI / 180.0f);
        if (m_Count <= m_VibBegin) {
            pos = pos * (fRand1_1() * m_VibRateBegin);
            ang = ang * (fRand1_1() * m_VibRateBegin);
        } else if (m_Count > m_Time0 - m_VibEnd) {
            pos = pos * (fRand1_1() * m_VibRateEnd);
            ang = ang * (fRand1_1() * m_VibRateEnd);
        } else {
            pos = pos * (fRand1_1() * m_VibRate);
            ang = ang * (fRand1_1() * m_VibRate);
        }
    } else {
        pos.set(0.0f, 0.0f, 0.0f);
        ang.set(0.0f, 0.0f, 0.0f);
    }
}

void cOmSub::calcStartEnd() {
    if (m_Reverse == 1) {
        vecAdd(m_BasePos, m_MovePos, m_StartPos);
        vecAdd(m_BaseAng, m_MoveAng, m_StartAng);
        m_EndPos = m_BasePos;
        m_EndAng = m_BaseAng;
    } else {
        m_StartPos = m_BasePos;
        m_StartAng = m_BaseAng;
        vecAdd(m_BasePos, m_MovePos, m_EndPos);
        vecAdd(m_BaseAng, m_MoveAng, m_EndAng);
    }
}

void cOmSub::setStartPos() {
    movePosTo(m_StartPos);
    moveAngTo(m_StartAng);
}

void cOmSub::setEndPos() {
    movePosTo(m_EndPos);
    moveAngTo(m_EndAng);
}

void cOmSub::setReverse(bool on) {
    if (on == true) {
        m_Reverse = 1;
    } else {
        m_Reverse = 0;
    }
    m_Step = STEP_INIT;
    if (on == true) {
        m_RateBegin = m_RateEndOrg;
        m_RateEnd = m_RateBeginOrg;
    } else {
        m_RateBegin = m_RateBeginOrg;
        m_RateEnd = m_RateEndOrg;
    }
    calcStartEnd();
    setStartPos();
    if (m_pObj) {
        m_pObj->calcParts();
        for (u32 i = 0; i < 8; i++) {
            if (m_pChild[i]) {
                m_pChild[i]->calcParts();
            }
        }
    }
}

void cOmSub::setVibration(u32 begin, u32 end, f32 rateBegin, f32 rate, f32 rateEnd) {
    m_Flag |= FLAG_VIBRATION;
    m_VibBegin = itof(begin);
    m_VibEnd = itof(end);
    m_VibRateBegin = rateBegin;
    m_VibRate = rate;
    m_VibRateEnd = rateEnd;
}
