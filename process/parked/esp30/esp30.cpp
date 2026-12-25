/* The whole file. setup waits for the range check of cModel::getParts (isInRange). getHalfWay (0x2f5588, behind the type function: an inline function of the
   class that the compiler did not put into Trans) is put into Trans by ours: its body has to be larger or of another form; Trans fits apart from that. */
#include "esp30.h"

int esp30::setup(tagEFF_PARAM *pParam) {
    m_PartsNo = m_pEst->m_ParamB[0];
    if (m_pObj && m_pObj->getParts(m_pEst->m_PartsNo)) {
        return m_pObj->getParts(m_PartsNo) != 0;
    }
    return 0;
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
