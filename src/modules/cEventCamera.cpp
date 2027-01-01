#include "cEventCamera.h"
#include "cCamManager.h"
#include "cEventConfig.h"
#include "cEventDebug.h"
#include "cEventEnv.h"
#include "motion.h"

void cEventCamera::setCameraCut(cEventCameraCut *pCut, u32 base) {
    m_pCut = pCut;
    int num = EventEnv.m_CutNum;
    for (int i = 0; i < num; i++, pCut++) {
        if (pCut->m_pMain) {
            pCut->m_pMain = (MOTION_DATA *)((u32)pCut->m_pMain + base);
        }
        if (pCut->m_pLoop) {
            pCut->m_pLoop = (MOTION_DATA *)((u32)pCut->m_pLoop + base);
        }
    }
}

void cEventCamera::initPlay() {
    m_pCamera = CamManager.getMotCamera();
    CamManager.setMotCamera(0);
}

void cEventCamera::movePlay() {
    if (EventDebug.flagCk(cEventDebug::FLAG_FREE_CAMERA)) {
        CamWork()->setMode(cCamera::MODE_EVENT);
        return;
    }

    int cut = EventEnv.m_CutNo;
    f32 frame = EventEnv.m_CutFrame;
    MOTION_DATA *pMain = m_pCut[cut].m_pMain;
    MOTION_DATA *pLoop = m_pCut[cut].m_pLoop;

    if (pMain) {
        f32 last = (s16)pMain->m_FrameNum - 1;
        m_CutNo = cut;
        m_CutType = MOTION_MAIN;
        m_LoopTimes = 0;
        if (frame <= last) {
            m_Frame = frame;
        } else {
            m_Frame = last;
        }
        m_pMotion = pMain;
    } else {
        int num = (s16)pLoop->m_FrameNum;
        m_CutNo = cut;
        m_CutType = MOTION_LOOP;
        int times = (int)frame / num;
        m_LoopTimes = times;
        m_Frame = frame - (f32)(num * times);
        m_pMotion = pLoop;
    }
    if (!EventEnv.isNoCamera()) {
        m_pCamera->setMotion((u32)m_pMotion, 0, 0, 0.0f, 0, false);
        m_pCamera->m_Frame = m_Frame;
    }
}

void cEventCamera::quitPlay() {
    if (EventEnv.isNoCamera()) {
        return;
    }
    MOTION_DATA *pMotion = getCutMotionAddr(EventEnv.m_CutNum - 1);
    int num = pMotion->m_FrameNum;
    m_pCamera->setMotion((u32)pMotion, 0, 0, 0.0f, 0, false);
    m_pCamera->m_Frame = num - 1;
    CamWork()->move();
    if (EventConfig.flagCk(cEventConfig::QUIT_KEEP_CAMERA)) {
        CamWork()->setMode(cCamera::MODE_EVENT);
    } else {
        CamManager.setPlCamera(0);
    }
    CamWork()->resetVib();
}

MOTION_DATA *cEventCamera::getCutMotionAddr(int cut) const {
    MOTION_DATA *pMain = m_pCut[cut].m_pMain;
    MOTION_DATA *pLoop = m_pCut[cut].m_pLoop;
    return pMain ? pMain : pLoop;
}

int cEventCamera::getCutLength(int cut) const {
    return getCutMotionAddr(cut)->m_FrameNum;
}

int cEventCamera::getCutType(int cut) const {
    return isLoopCut(cut) ? MOTION_LOOP : MOTION_MAIN;
}

int cEventCamera::getMainCutLength(int cut) const {
    if (m_pCut[cut].m_pMain == 0) {
        return 0;
    }
    return m_pCut[cut].m_pMain->m_FrameNum;
}

int cEventCamera::isMotionFrame(u8 cut, f32 frame) const {
    if (m_CutNo != cut) {
        return 0;
    }
    if (m_Frame != frame) {
        return 0;
    }
    return 1;
}

/* the frames of the main motions from the first cut to this moment */
f32 cEventCamera::getCutMainPassing(int cut, f32 frame) const {
    f32 sum = 0.0f;

    for (int i = 0; i < cut; i++) {
        sum += getMainLength(i);
    }
    f32 length = getMainLength(cut);
    if (length != 0.0f) {
        if (frame > length - 1.0f) {
            frame = length - 1.0f;
        }
        sum += frame;
    }
    return sum;
}

int cEventCamera::isLoopCut(int cut) const {
    return m_pCut[cut].m_pMain == 0;
}

cEventCamera EventCamera;
