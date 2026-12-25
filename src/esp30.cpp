#include "esp30.h"

int esp30::setup(tagEFF_PARAM *pParam) {
    m_PartsNo = m_pEst->m_ParamB[0];
    if (!m_pObj) {
        return 0;
    }
    if (m_pEst->m_PartsNo < 0) {
        return 0;
    }
    if (!m_pObj->getParts(m_pEst->m_PartsNo)) {
        return 0;
    }
    return m_pObj->getParts(m_PartsNo) != 0;
}

void esp30::update() {
    espBase::update();
}

void esp30::Trans() {
    cVec pos = getWorldTranslation();
    cVec middle = getHalfWay() + getWorldTranslation();
    setWorldTranslation(middle);
    espBase::Trans();
    setWorldTranslation(pos);
}

cVec esp30::getHalfWay() {
    cVec half = ZeroVec;
    cVec from = m_pObj->getParts(m_pEst->m_PartsNo)->getWorldTranslation();
    cVec to = m_pObj->getParts(m_PartsNo)->getWorldTranslation();
    half.set((to.x - from.x) * 0.5f, (to.y - from.y) * 0.5f, (to.z - from.z) * 0.5f);
    return half;
}
