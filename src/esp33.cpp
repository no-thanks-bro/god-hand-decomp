#include "esp33.h"
#include "cCamera.h"

int esp33::setup(tagEFF_PARAM *pParam) {
    m_StartPos = getWorldTranslation();
    m_Rate = (u8)m_pEst->m_ParamB[0] * 0.01f;
    return 1;
}

void esp33::update() {
    cVec camera = CamWork()->m_Pos;
    cVec distance = camera - m_StartPos;
    cVec pos = m_StartPos + distance * m_Rate;
    pos.y = m_StartPos.y;
    setLocalTranslation(pos);
    espBase::update();
}
