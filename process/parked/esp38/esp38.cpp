/* The whole file. update and Trans wait for the range check of cModel::getParts (isInRange): one andi is missing, the rest fits.
   setup: the game writes m_Depth and m_FadeStart in both arms of an if (bc1fl) and loads m_pEst again for each; if / else with a store in each arm: 36 of 37
   instructions, getParamOr: 32. Next idea: a volatile-free reload, m_pEst through an accessor. */
#include <new>
#include "esp38.h"
#include "cCollisionScroll.h"
#include "cObj.h"

int esp38::setup(tagEFF_PARAM *pParam) {
    m_Depth = getParamOr(m_pEst->m_ParamF[0], 30.0f);
    m_FadeStart = getParamOr(m_pEst->m_ParamF[3], 3.0f);
    m_FadeLength = m_pEst->m_ParamF[4] == 0.0f ? 40.0f : m_pEst->m_ParamF[3];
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
    cParts *pParts = m_pObj->getParts(m_PartsNo);
    cVec pos(pParts->m_Mtx.m[3][0], pParts->m_Mtx.m[3][1], pParts->m_Mtx.m[3][2]);
    cVec ground;
    cVec from = pos;
    cVec to = pos;
    from.y += 1.0f;
    to.y -= m_Depth + 1.0f;
    if (ChkLine(from, to, &ground, 0, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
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
