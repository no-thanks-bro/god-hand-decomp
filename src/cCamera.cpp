#include "cCamera.h"
#include "display.h"
#include "libvu0.h"
#include "mtx.h"

cCamera::cCamera() {
    m_ScreenMtx.setUnit();
    m_ClipMtx.setUnit();
    m_ClipMtx2.setUnit();
    m_ClipMtxWide.setUnit();
    m_ProjMtx.setUnit();
    m_ViewMtx.setUnit();
    m_ParentMtx.setUnit();
    cCamera::reset();
}

void cCamera::init() {
    reset();
}

void cCamera::setMode(eMode mode) {
}

void cCamera::reset() {
    m_Target = cVec(0.0f, 0.0f, 0.0f);
    m_Pos = cVec(2.8f, 2.1f, 2.8f);
    m_Rot = calcRotation(m_Pos, m_Target);
    cMatrix mtx; /* not used */
    MtxInitRotVec(mtx, m_Rot, 4);
    m_Up = cVec(0.0f, 1.0f, 0.0f);
    m_Fov = 31.0f;
    field_0x1c0 = 0;
    resetVib();
}

cVec cCamera::calcRotation(const cVec &from, const cVec &to) const {
    cVec dir = from - to;
    cVec rot;
    if (dir.x == 0.0f && dir.z == 0.0f) {
        rot.y = 0.0f;
    } else {
        f32 z = dir.z;
        rot.y = capVu0Atan2(dir.x, z);
    }
    cMatrix mtx;
    MtxInitRotY(mtx, -rot.y);
    dir *= mtx;
    if (dir.y == 0.0f && dir.z == 0.0f) {
        rot.x = 0.0f;
    } else {
        rot.x = -capVu0Atan2(dir.y, dir.z);
    }
    rot.z = 0.0f;
    return rot;
}

cVec cCamera::getScreenPos(const cVec &pos) const {
    cVec screen;
    sceVu0ApplyMatrix(screen, m_ScreenMtx, pos);
    screen.x = screen.x / screen.w + (DISPLAY_W / 2 - 0x800);
    screen.y = screen.y / screen.w + (DISPLAY_H / 2 - 0x800);
    screen.z = screen.w;
    return screen;
}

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

void cCamera::updateView() {
    cVec eye(m_Pos.x, m_Pos.y, m_Pos.z);
    eye *= m_ParentMtx;
    cVec target;
    sceVu0ApplyMatrix(target, m_ParentMtx, m_Target);
    cVec dir = target - m_Pos;
    sceVu0FVECTOR d;
    sceVu0FVECTOR u;
    d[0] = dir.x;
    d[1] = dir.y;
    d[2] = dir.z;
    d[3] = 1.0f;
    u[0] = m_Up.x;
    u[1] = m_Up.y;
    u[2] = m_Up.z;
    u[3] = 1.0f;
    sceVu0CameraMatrix(m_ViewMtx, eye, d, u);
}

/* The same for the camera and a part of the picture, width and height in pixels. GUESS: the name */
inline void calcClipMatrix(cMatrix &mtx, const cCamera *pCam, f32 width, f32 height, f32 nearZ, f32 farZ) {
    cMatrix view;
    MtxCopy(view, pCam->m_ViewMtx);
    f32 dist = calcScreenDist(pCam->m_Fov);
    f32 x = width * nearZ / dist;
    f32 y = height * nearZ / dist;
    calcFrustum(mtx, x, y, nearZ, farZ);
    MtxMul(mtx, view);
}

void cCamera::update() {
    f32 dist = calcScreenDist(m_Fov);
    f32 zMax = 2031585.0f / (m_Fov + m_Fov);
    sceVu0ViewScreenMatrix(m_ProjMtx, dist, (f32)DISPLAY_W / 640.0f, DISPLAY_SCALE_Y, 2048.0f, 2048.0f, 1.0f, zMax * 2.0f, 0.1f, 600.0f);
    m_ProjMtx.m[0][0] = -m_ProjMtx.m[0][0];
    m_ProjMtx.m[1][1] = -m_ProjMtx.m[1][1];
    updateView();
    if (m_VibTimeY) {
        m_ViewMtx.m[3][1] += m_VibWidthY * capVu0Sin(m_VibAngleY);
    }
    if (m_VibTimeX) {
        m_ViewMtx.m[3][0] += m_VibWidthX * capVu0Sin(m_VibAngleX);
    }
    MtxMultiply(m_ScreenMtx, m_ProjMtx, m_ViewMtx);
    calcClipMatrix(m_ClipMtx, this, 512.0f, 448.0f, 0.1f, 600.0f);
    calcClipMatrix(m_ClipMtx2, this, 512.0f, 448.0f, 0.1f, 600.0f);
    calcClipMatrix(m_ClipMtxWide, this, 1600.0f, 1600.0f, 0.1f, 600.0f);
}
