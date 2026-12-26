#include "cCamera.h"
#include "include_asm.h"

f32 Adjust_theta(f32 angle);

INCLUDE_ASM(func_00135348);

INCLUDE_ASM(SphereTriangle__FRC4cVecfT0N20P4cVec);

INCLUDE_ASM(SphereSquare__FRC4cVecfT0N30P4cVec);

INCLUDE_ASM(func_00135EC8);

INCLUDE_ASM(func_00136030);

INCLUDE_ASM(func_001361A0);

INCLUDE_ASM(LineTriangle__FRC4cVecT0PC4cVecP4cVec);

INCLUDE_ASM(LineSquare__FRC4cVecT0PC4cVecT0P4cVec);

INCLUDE_ASM(func_00136640);

INCLUDE_ASM(ObbCheckObb__FRC4cObbT0Pf);

INCLUDE_ASM(ObbGetNearestPos__FRC4cVecRC4cObbR4cVec);

INCLUDE_ASM(func_001377E8);

INCLUDE_ASM(func_00137A48);

INCLUDE_ASM(func_00137AA0);

INCLUDE_ASM(SetData__15cAreaCamManagerUi);

INCLUDE_ASM(func_00137BB8);

INCLUDE_ASM(func_00137CB8);

INCLUDE_ASM(func_00137E70);

INCLUDE_ASM(func_00137F38);

INCLUDE_ASM(__7cCamera);

void cCamera::init() {
    reset();
}

void cCamera::setMode(eMode mode) {
}

INCLUDE_ASM(reset__7cCamera);

INCLUDE_ASM(calcRotation__C7cCameraRC4cVecT1);

INCLUDE_ASM(getScreenPos__C7cCameraRC4cVec);

void cCamera::resetVib() {
    m_VibAngleY = 0.0f;
    m_VibWidthY = 0.0f;
    m_VibDampY = 0.0f;
    m_VibSpeedY = 0.0f;
    m_VibTimeY = 0;
    m_VibAngleX = 0.0f;
    m_VibWidthX = 0.0f;
    m_VibDampX = 0.0f;
    m_VibSpeedX = 0.0f;
    m_VibTimeX = 0;
}

void cCamera::moveVib() {
    if (m_VibTimeY) {
        m_VibWidthY *= m_VibDampY;
        m_VibAngleY += m_VibSpeedY;
        m_VibAngleY = Adjust_theta(m_VibAngleY);
        m_VibTimeY--;
    }
    if (m_VibTimeX) {
        m_VibWidthX *= m_VibDampX;
        m_VibAngleX += m_VibSpeedX;
        m_VibAngleX = Adjust_theta(m_VibAngleX);
        m_VibTimeX--;
    }
}

void cCamera::move() {
    calc();
    moveVib();
    update();
}

INCLUDE_ASM(updateView__7cCamera);

INCLUDE_ASM(update__7cCamera);

INCLUDE_ASM(__tf7cCamera);

INCLUDE_ASM(calc__7cCamera);
