#include "esp29.h"
#include "cObj.h"
#include "mtx.h"
#include "rnd.h"

void esp29::getTargetPos(cVec &pos) {
    if (m_pTarget) {
        cMatrix mtx;
        MtxCopy(mtx, m_pTarget->getParts(m_TargetPartsNo)->m_Mtx);
        pos = mtx * m_TargetPos;
    } else {
        pos = m_TargetPos;
    }
}

int esp29::setup(tagEFF_PARAM *pParam) {
    m_StartPatNo = m_pEst->m_ParamB[0];
    s8 range = m_pEst->m_ParamB[1];
    if (range) {
        m_StartPatNo -= irand() % range;
        if (m_StartPatNo <= 0) {
            m_StartPatNo = 0;
        }
    }
    m_ShakePatNo = m_pEst->m_ParamB[2];
    m_ShakeSpeed = m_pEst->m_ParamB[3] * 0.025f;
    m_ShakeStart = m_pEst->m_ParamB[4] * 0.5f;
    field_0x2e0 = m_pEst->m_ParamB[11];
    if (pParam->m_pTarget) {
        m_pTarget = pParam->m_pTarget;
        m_TargetPartsNo = pParam->m_TargetPartsNo;
        m_TargetPos = pParam->m_TargetPos;
    } else {
        if (m_pObj && m_pEst->m_PartsNo >= 0) {
            m_pTarget = m_pObj;
            m_TargetPartsNo = m_pEst->m_PartsNo;
        }
        m_TargetPos.x = m_pEst->m_ParamF[0];
        m_TargetPos.y = m_pEst->m_ParamF[1];
        m_TargetPos.z = m_pEst->m_ParamF[2];
    }
    return 1;
}

void esp29::update() {
    if (m_StartPatNo == m_PatNo) {
        cVec target;
        getTargetPos(target);
        cVec pos = getLocalTranslation();
        cVec distance = target - pos;
        m_Distance = distance.magnitude();
    }
    espBase::update();
    if (m_StartPatNo < m_PatNo) {
        cVec target;
        getTargetPos(target);
        m_StartPatNo = (u8)m_pEst->m_ParamB[0];
        cVec distance;
        cVec pos = getLocalTranslation();
        distance = target - pos;
        int total = m_PatNum - m_StartPatNo;
        int left = m_PatNum - m_PatNo;
        f32 rate = (f32)left / (f32)total;
        rate = 1.0f - rate;
        rate = 1.0f - rate * rate;
        f32 length = m_Distance * rate;
        cVec dir = pos - target;
        dir = dir.normalize();
        if (m_ShakePatNo && m_ShakePatNo < m_PatNo) {
            pos += dir * ((m_PatNo - m_ShakePatNo) * m_ShakeSpeed + m_ShakeStart);
        } else {
            pos = target + dir * length;
        }
        setLocalTranslation(pos);
    }
}

esp29::~esp29() {
}
