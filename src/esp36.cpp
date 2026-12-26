#include <new>
#include "esp36.h"
#include "cObj.h"
#include "include_asm.h"

esp36::esp36() {
}

esp36::~esp36() {
}

/* the place in the world that lies at offset from the node */
static cVec getOffsetTranslation(cNode *pNode, const cVec &offset) {
    cVec local = pNode->getLocalTranslation();
    cVec next = local + offset;
    pNode->setLocalTranslation(next);
    cVec pos = pNode->getWorldTranslation();
    pNode->setLocalTranslation(local);
    return pos;
}

INCLUDE_ASM(setup__5esp36P12tagEFF_PARAM);

void esp36::update() {
    espStrip::update();
    if (m_FollowRate == 1.0f) {
        for (int i = m_PointNum - 1; i > 0; i--) {
            m_pPoint[i] = m_pPoint[i - 1];
            m_pPoint2[i] = m_pPoint2[i - 1];
        }
    } else {
        for (int i = m_PointNum - 1; i > 0; i--) {
            m_pPoint[i] = m_pPoint[i] + (m_pPoint[i - 1] - m_pPoint[i]) * m_FollowRate;
            m_pPoint2[i] = m_pPoint2[i] + (m_pPoint2[i - 1] - m_pPoint2[i]) * m_FollowRate;
        }
    }
    m_pPoint[0] = getWorldTranslation();
    if (m_IsToObj == 0) {
        m_pPoint2[0] = getOffsetTranslation(this, m_Offset);
    } else if (m_PartsNo >= 0) {
        m_pPoint2[0] = m_pObj->getParts(m_PartsNo)->getWorldTranslation();
    } else {
        m_pPoint2[0] = m_pObj->cParts::getWorldTranslation();
    }
    if (!(m_Flag & FLAG_DEPTH)) {
        for (int i = 0; i < m_PointNum - 1; i++) {
            m_pPoint[i].z = 65520.0f;
            m_pPoint2[i].z = 65520.0f;
        }
    }
}
