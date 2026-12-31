#include "esp21.h"
#include "capVu0.h"
#include "dbEffErr.h"
#include "mtx.h"
#include "rnd.h"

int esp21::setup(tagEFF_PARAM *pParam) {
    m_Range = m_pEst->m_ParamF[0];
    m_Type = m_pEst->m_ParamI[0];
    m_Axis = m_pEst->m_ParamI[1];
    if (m_Type >= TYPE_NUM) {
        printEffErr(this, " esp21: I0[%d] invalid.", m_Type);
        return 0;
    }
    if (m_Type == TYPE_CIRCLE) {
        m_Num = (u8)m_pEst->m_ParamB[0] + 1;
    } else {
        m_Num = (u8)m_pEst->m_ParamB[0];
    }
    m_IsRandom = m_pEst->m_ParamB[1] != 0;
    m_HalfLine.set(m_pEst->m_ParamF[3], m_pEst->m_ParamF[4], m_pEst->m_ParamF[5], 1.0f);
    if (m_DetachFrame == -1) {
        m_StartPos = getLocalTranslation();
    } else {
        m_StartPos = getWorldTranslation();
    }
    if (m_IsRandom) {
        m_Seed = irand(&m_RandSeed);
    }
    if (m_Type == TYPE_LINE && m_Num == 0) {
        printEffErr(this, " esp21: c0[%d] is invalid!", m_Num);
        m_Num = 1;
    }
    return 1;
}

void esp21::update() {
    espBase::update();
}

void esp21::Trans() {
    if (m_Type == TYPE_CIRCLE) {
        if (m_Axis == AXIS_Y) {
            cVec pos = getLocalTranslation();
            cVec radius = pos - m_StartPos;
            cVec place;
            cMatrix mtx;
            u32 seed = m_Seed;
            f32 angle = 0.0f;
            if (m_IsRandom == true) {
                angle += fRand1_1(&seed) * PI;
            }
            cVec rot(0.0f, angle, 0.0f);
            f32 step = 2.0f * PI / m_Num;
            for (u32 i = 0; i < m_Num; i++) {
                MtxInitRotVec(mtx, rot, 0);
                mtx.m[3][1] = m_Range * fRand1_1(&seed);
                if (m_IsRandom == true) {
                    rot.y += fRand1_1(&seed) * PI;
                } else {
                    rot.y += step;
                }
                rot.y = Adjust_theta(rot.y);
                MtxApply(place.v, mtx.m, radius.v);
                place += m_StartPos;
                cVec next = place;
                setLocalTranslation(next);
                espBase::Trans();
            }
            cVec next = pos;
            setLocalTranslation(next);
        } else if (m_Axis == AXIS_Z) {
            cVec pos = getLocalTranslation();
            cVec radius = pos - m_StartPos;
            cVec place;
            cMatrix mtx;
            u32 seed = m_Seed;
            f32 angle = 0.0f;
            if (m_IsRandom == true) {
                angle += fRand1_1(&seed) * PI;
            }
            cVec rot(0.0f, getWorldRotation().y, angle);
            f32 step = 2.0f * PI / m_Num;
            for (u32 i = 0; i < m_Num; i++) {
                MtxInitRotVec(mtx, rot, 0);
                mtx.m[3][1] = m_Range * fRand1_1(&seed);
                if (m_IsRandom == true) {
                    rot.z += fRand1_1(&seed) * PI;
                } else {
                    rot.z += step;
                }
                rot.z = Adjust_theta(rot.z);
                MtxApply(place.v, mtx.m, radius.v);
                place += m_StartPos;
                cVec next = place;
                setLocalTranslation(next);
                espBase::Trans();
            }
            cVec next = pos;
            setLocalTranslation(next);
        }
    } else {
        cVec pos = getLocalTranslation();
        cVec place;
        cVec step;
        place = pos - m_HalfLine;
        step = m_HalfLine * 2.0f / m_Num;
        for (u32 i = 0; i < m_Num; i++) {
            place += step;
            cVec next = place;
            setLocalTranslation(next);
            espBase::Trans();
        }
        cVec next = pos;
        setLocalTranslation(next);
    }
}
