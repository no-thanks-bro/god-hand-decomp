#include "cCockEmBar.h"

void cCockEmBar::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_EM_BAR_BOSS);
    m_NormalID.initialize(ID_DATA_COMMON, ID_NO_EM_BAR_NORMAL);
    m_DevilID.initialize(ID_DATA_COMMON, ID_NO_EM_BAR_DEVIL);
    m_Em23ID.initialize(ID_DATA_COMMON, ID_NO_EM_BAR_EM23);
    m_Em09ID.initialize(ID_DATA_COMMON, ID_NO_EM_BAR_EM09);
}

void cCockEmBar::roomInit() {
    m_ID.resetAnim();
    m_NormalID.resetAnim();
    m_DevilID.resetAnim();
    m_Em23ID.resetAnim();
    m_Em09ID.resetAnim();
}

void cCockEmBar::move() {
    m_ID.addAnimCount();
    m_NormalID.addAnimCount();
    m_DevilID.addAnimCount();
    m_Em23ID.addAnimCount();
    m_Em09ID.addAnimCount();
}

void cCockEmBar::trans() {
}
