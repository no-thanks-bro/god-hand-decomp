#include <new>
#include "esp38.h"
#include "cCollisionScroll.h"
#include "cObj.h"

int esp38::setup(tagEFF_PARAM *pParam) {
    if (m_pEst->m_ParamF[0] == 0.0f) {
        m_Depth = 30.0f;
    } else {
        m_Depth = m_pEst->m_ParamF[0];
    }
    if (m_pEst->m_ParamF[3] == 0.0f) {
        m_FadeStart = 3.0f;
    } else {
        m_FadeStart = m_pEst->m_ParamF[3];
    }
    if (m_pEst->m_ParamF[4] == 0.0f) {
        m_FadeLength = 40.0f;
    } else {
        m_FadeLength = m_pEst->m_ParamF[3]; /* not m_ParamF[4], which is asked for above */
    }
    m_PartsNo = m_pEst->m_ParamB[0];
    return 1;
}

void esp38::update() {
    if (!m_pObj) {
        kill();
        return;
    }
    if (!m_pObj->getParts(m_PartsNo)) {
        kill();
        return;
    }
    setLocalTranslation(cVec(0.0f, 0.0f, 0.0f));
    espBase::update();
}

void esp38::Trans() {
    cVec pos = m_pObj->getParts(m_PartsNo)->getWorldTranslation();
    cVec ground;
    cVec from = pos;
    cVec to = pos;
    from.y += 1.0f;
    to.y -= m_Depth + 1.0f;
    if (ChkLine(from, to, &ground, 0, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
        ground.y += m_pEst->m_ParamF[1];
    }
    setLocalTranslation(ground);
    f32 height = pos.y - ground.y;
    f32 alpha = m_Color.a;
    f32 rate;
    if (height < m_FadeStart) {
        rate = 0.9f;
    } else {
        rate = 1.0f - (height - m_FadeStart) / m_FadeLength;
    }
    m_Color.a *= rate;
    espBase::Trans();
    m_Color.a = alpha;
}
