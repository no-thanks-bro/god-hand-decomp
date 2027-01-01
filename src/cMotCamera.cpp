#include <new>
#include "cMotCamera.h"
#include "cParts.h"
#include "motion.h"
#include "mtx.h"
#include "Sys.h"

void cMotCamera::calc() {
    if (!(Sys.m_StopFlag[0] & cSys::STOPFLAG_CAMERA)) {
        moveMotion();
    }
}

void cMotCamera::reset() {
    cCamera::reset();
    field_0x1c0 = 0;
}

void cMotCamera::setMotion(u32 data, cParts *pParts, cVec *pos, f32 angY, int interp, bool leave) {
    m_pMotion = (MOTION_DATA *)data;
    m_pParts = pParts;
    m_Frame = 0.0f;
    m_Speed = 1.0f;
    m_Offset = pos ? *pos : cVec(0.0f, 0.0f, 0.0f);
    m_InterpTime = interp;
    m_Flag = 0;
    m_OffsetRot.set(0.0f, angY, 0.0f);
    setMode(MODE_MOTION);
    if (leave) {
        m_Flag |= 1 << FLAG_LEAVE;
    }
}

void cMotCamera::moveMotion() {
    MOTION_DATA *pMotion = m_pMotion;
    MOTION_TRACK *pTrack = pMotion->m_Track;
    cVec eye;
    cVec target;
    eye.x = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, m_Frame);
    eye.y = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, m_Frame);
    eye.z = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, m_Frame);
    target.x = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, m_Frame);
    target.y = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, m_Frame);
    target.z = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, m_Frame);
    f32 roll = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, m_Frame);
    f32 fov = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack, m_Frame);

    cMatrix mtx;
    MtxInitRotVec(mtx, m_OffsetRot, 0);
    if (m_pParts && (m_Flag & (1 << FLAG_POS_ONLY))) {
        MtxSetTrans(mtx, m_Offset + m_pParts->getWorldTranslation());
    } else {
        MtxSetTrans(mtx, m_Offset);
    }
    if (m_pParts && !(m_Flag & (1 << FLAG_POS_ONLY))) {
        target *= m_pParts->m_Mtx;
        eye *= m_pParts->m_Mtx;
    }
    target *= mtx;
    eye *= mtx;
    cVec rot = calcRotation(eye, target);
    cMatrix rollMtx;
    MtxInitRotZ(rollMtx, roll);
    cVec up = rollMtx * cVec(0.0f, 1.0f, 0.0f);
    VecRotVec(up, up, rot, 0);
    up = up.normalize();
    if (m_InterpTime) {
        f32 rate = 1.0f / (m_InterpTime + 1);
        f32 old = 1.0f - rate;
        eye.x = rate * eye.x + old * m_Pos.x;
        eye.y = rate * eye.y + old * m_Pos.y;
        eye.z = rate * eye.z + old * m_Pos.z;
        target.x = rate * target.x + old * m_Target.x;
        target.y = rate * target.y + old * m_Target.y;
        target.z = rate * target.z + old * m_Target.z;
        fov = rate * fov + old * m_Fov;
        up.x = rate * up.x + old * m_InterpUp.x;
        up.y = rate * up.y + old * m_InterpUp.y;
        up.z = rate * up.z + old * m_InterpUp.z;
        up = up.normalize();
        m_InterpTime--;
    }
    m_Rot = rot;
    m_Pos = eye;
    m_Target = target;
    m_Fov = fov;
    m_Up = up;
    update();
    m_Flag |= 1 << FLAG_MOVED;
    m_Frame += m_Speed * Sys.m_FrameRate * 0.5f;
    if (m_Frame >= m_pMotion->m_FrameNum) {
        m_Flag |= 1 << FLAG_END;
        if (m_Flag & (1 << FLAG_LEAVE)) {
            setMode(MODE_NONE);
        } else {
            m_Frame -= m_Speed * Sys.m_FrameRate * 0.5f;
        }
    }
}
