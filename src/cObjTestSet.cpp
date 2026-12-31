#include "cObjTestSet.h"
#include "Sys.h"
#include "bit.h"
#include "cCamera.h"
#include "motion.h"

int cObjTestSet::Initialize() {
    m_IsMotionSet = 0;
    m_TransFlag |= TRANS_LIGHT;
    m_BaseFlag |= BASE_NO_LIGHT_AREA;
    return 1;
}

void cObjTestSet::Move() {
    if (!bitCk(Sys.m_StopFlag, cSys::STOP_EFFECT)) {
        if (m_pMotion && !m_IsMotionSet) {
            changeMotion(this, (u32)m_pMotion, 0, 0, 1.0f, 0.0f, 0);
        }
        if (m_Arg & ARG_BILLBOARD) {
            m_Rot = CamWork()->m_Rot;
            setRotationOrder(4);
        }
        calcParts();
    }
}
