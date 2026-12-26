#include "esp15.h"
#include "cCamera.h"

int esp15::setup(tagEFF_PARAM *pParam) {
    return 1;
}

void esp15::update() {
    espBase::update();
}

void esp15::Trans() {
    cVec pos = getLocalTranslation();
    cVec world = getWorldTranslation();
    cVec screen = CamWork()->getScreenPos(world);
    if (screen.z > 0.0f) {
        m_Flag &= ~FLAG_DEPTH;
        setLocalTranslation(screen);
        espBase::Trans();
        m_Flag |= FLAG_DEPTH;
        setLocalTranslation(pos);
    }
}
