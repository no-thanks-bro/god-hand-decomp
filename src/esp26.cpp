#include <new>
#include "esp26.h"
#include "cCollisionScroll.h"

int esp26::setup(tagEFF_PARAM *pParam) {
    f32 depth = getParamOr(m_pEst->m_ParamF[2], 10.0f);
    leaveParent();
    cVec pos = getWorldTranslation();
    cVec from = pos;
    cVec to = pos;
    cVec ground;
    from.y += 1.0f;
    to.y -= depth + 1.0f;
    if (ChkLine(from, to, &ground, 0, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
        ground.y += m_pEst->m_ParamF[1];
    } else {
        ground = pos;
    }
    setLocalTranslation(ground);
    return 1;
}

void esp26::update() {
    espBase::update();
}
