#include "cCockGetPoint.h"

/* the way of a number: its height at some frames */
static const f32 PointHeight[] = {5.0f, -10.0f, 0.0f, 0.0f, -20.0f};
static const u16 PointFrame[] = {0, 3, 6, 25, 35};

void cCockGetPoint::systemInit() {
    for (u16 i = 0; i < POINT_NUM; i++) {
        m_PointID[i].initialize(ID_DATA_COMMON, ID_NO_GET_POINT);
        m_PointID[i].setScale(0.00724635f);
        m_PointID[i].setOtNo(1);
    }
}

void cCockGetPoint::roomInit() {
    for (u16 i = 0; i < POINT_NUM; i++) {
        m_PointID[i].restartAnim();
        m_PointID[i].setAnim(1);
    }
    for (u16 i = 0; i < POINT_NUM; i++) {
        m_Count[i] = COUNT_NONE;
    }
}

void cCockGetPoint::move() {
    for (u16 i = 0; i < POINT_NUM; i++) {
        if (m_Count[i] == COUNT_NONE) {
            continue;
        }
        u16 no;
        for (no = 0; no < WORK_NUM; no++) {
            m_pWork[no] = m_PointID[i].getIDWork(no);
        }
        cIDWork *pWork = m_pWork[0];
        for (no = 0; no < ARRAY_NUM(PointFrame) - 1; no++) {
            if (m_Count[i] < PointFrame[no]) {
                break;
            }
        }
        pWork->m_Y += (PointHeight[no + 1] - PointHeight[no]) / (f32)(PointFrame[no + 1] - PointFrame[no]);
        m_PointID[i].move();
        m_Count[i]++;
    }
}

void cCockGetPoint::trans() {
    for (u16 i = 0; i < POINT_NUM; i++) {
        if (m_Count[i] != COUNT_NONE) {
            m_PointID[i].trans();
            if (m_Count[i] >= COUNT_MAX) {
                m_Count[i] = COUNT_NONE;
            }
        }
    }
}

void cCockGetPoint::setData(cVec pos, u16 num, s16 otNo) {
}
