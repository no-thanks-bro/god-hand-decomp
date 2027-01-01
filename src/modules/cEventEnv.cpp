#include <new>

#include "cEventEnv.h"
#include "bit.h"
#include "cEventActor.h"
#include "cEventCamera.h"
#include "cEventConfig.h"
#include "cEventMessage.h"
#include "cEventMotion.h"
#include "cEventSeqPlayer.h"
#include "cGame.h"
#include "cHeap.h"
#include "classFADE.h"
#include "cSnd.h"
#include "memory.h"
#include "pad.h"
#include "cOmWeapon.h"
#include "pl00.h"
#include "string.h"
#include "Sys.h"

void cEventEnv::setEventNo(int no) {
    m_EventNo = no;
}

int cEventEnv::allocateWork() {
    m_pCut = (EVENT_CUT_WORK *)_MemoryAlloc(m_CutNum * sizeof(EVENT_CUT_WORK), 0x10, *DefalutHeap());
    if (m_pCut) {
        memset(m_pCut, 0, m_CutNum * sizeof(EVENT_CUT_WORK));
        initCut();
    } else {
        return 0;
    }
    return 1;
}

void cEventEnv::releaseWork() {
    m_CutNum = 0;
    if (m_pCut) {
        cHeap::owner(m_pCut)->free(m_pCut);
    }
}

void cEventEnv::debugSetPlayMode(eEventPlayMode mode) {
    m_PlayMode = mode;
    setNextFrame(0, 0.0f);
    memset(m_pCut, 0, m_CutNum * sizeof(EVENT_CUT_WORK));
    initCut();
    switch (m_PlayMode) {
    case EVENT_PLAY_NORMAL:
        break;
    case EVENT_PLAY_EDIT0:
        debugSetPlayModeEdit0();
        break;
    case EVENT_PLAY_EDIT1:
        debugSetPlaymodeEdit1();
        break;
    }
}

void cEventEnv::debugSetPlayModeEdit0() {
    m_EditFirstCut = 0;
    m_EditLastCut = m_CutNum - 1;
    for (int cut = 0; cut < m_CutNum; cut++) {
        u32 length = EventCamera.getCutLength(cut);
        for (int i = 0; i < EventActor.m_WorkNum; i++) {
            u32 actorLength = EventActor.getMainMotionLength(i, cut) + EventActor.getLoopMotionLengthNoRepeat(i, cut);
            if (length < actorLength) {
                length = actorLength;
            }
        }
        m_pCut[cut].m_Length = length;
        setNextCutStart(cut);
    }
}

void cEventEnv::debugSetPlaymodeEdit1() {
    m_EditLastCut = 0;
    m_EditFirstCut = m_CutNum;
    for (int cut = 0; cut < m_CutNum; cut++) {
        u32 length = EventCamera.getMainCutLength(cut);
        m_pCut[cut].m_Length = length;
        setNextCutStart(cut);
        if (length) {
            if (m_EditFirstCut > cut) {
                m_EditFirstCut = cut;
            }
            if (m_EditLastCut < cut) {
                m_EditLastCut = cut;
            }
        }
    }
}

void cEventEnv::initPlay() {
    if (!debugIsToolMode()) {
        bitOff(Sys.m_StopFlag[0], cSys::STOP_EM);
    }
    m_NextCutNo = 0;
    m_NextCutFrame = 0.0f;
    m_CutNo = -1;
    m_CutFrame = -1.0f;
    m_MidSkipCut = EVENT_CUT_WORK::CUT_LAST;
    setStartFadeIn();
}

void cEventEnv::movePlay() {
    flagSet(FLAG_NO_SKIP, false);
    setUnplayable();
}

int cEventEnv::canUpdateFrame() {
    return !flagCk(FLAG_STOP);
}

void cEventEnv::updateFrame() {
    if (!canUpdateFrame()) {
        m_NextCutNo = m_CutNo;
        m_NextCutFrame = m_CutFrame;
    }
    if (m_CutNo == m_NextCutNo && m_CutFrame == m_NextCutFrame) {
        if (debugIsEditMode() && !isNoCamera()) {
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
        }
        flagSet(FLAG_MOVE, false);
    } else {
        if (debugIsEditMode() && !isNoCamera()) {
            bitOff(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
        }
        flagSet(FLAG_MOVE, true);
    }
    m_CutNo = m_NextCutNo;
    m_CutFrame = m_NextCutFrame;
    if (!debugIsEditMode()) {
        m_pCut[m_CutNo].m_Length = m_CutFrame + 1.0f;
        if (m_CutNo != m_CutNum - 1) {
            m_pCut[m_CutNo + 1].m_Start = m_pCut[m_CutNo].m_Start;
            m_pCut[m_CutNo + 1].m_Start += m_pCut[m_CutNo].m_Length;
        }
    }
}

int cEventEnv::calcNextFrame() {
    EventEnv.clearFrameFlag();
    if (debugIsEditMode()) {
        return 0;
    }
    checkSkip();
    if (flagCk(FLAG_JUMP)) {
        flagSet(FLAG_JUMP, false);
    } else {
        m_NextCutFrame = m_CutFrame + 1.0f;
        switch (m_pCut[m_CutNo].m_Sync) {
        case EVENT_CUT_WORK::SYNC_NONE:
            calcNextFrameNormal();
            break;
        case EVENT_CUT_WORK::SYNC_LOOP:
            calcNextFrameLoop();
            break;
        case EVENT_CUT_WORK::SYNC_STOP:
            calcNextFrameStop();
            break;
        case EVENT_CUT_WORK::SYNC_CLIP:
            calcNextFrameClip();
            break;
        }
    }
    return isEndQuitFadeOut() ? 1 : 0;
}

void cEventEnv::calcNextFrameNormal() {
    u32 length = EventCamera.getCutLength(m_CutNo);

    if (m_pCut[m_CutNo].m_NextCut == EVENT_CUT_WORK::CUT_LAST) {
        u32 end = EventConfig.flagCk(cEventConfig::QUIT_NO_FADE) ? length : length - 30;
        if (m_NextCutFrame >= end) {
            setQuitFadeOut(false);
        }
    }
    if (m_NextCutFrame <= length - 1.0f) {
        return;
    }
    if (!isStayCut(m_CutNo)) {
        calcNextFrameSetNextCut();
    }
}

void cEventEnv::calcNextFrameLoop() {
    if (EventMessage.isEndMessage() && calcObjSync() && !isStayCut(m_CutNo)) {
        calcNextFrameSetNextCut();
    }
}

void cEventEnv::calcNextFrameStop() {
    u32 length = EventCamera.getCutLength(m_CutNo);

    if (m_NextCutFrame <= length - 1.0f) {
        return;
    }
    if (EventMessage.isEndMessage() && calcObjSync() && !isStayCut(m_CutNo)) {
        calcNextFrameSetNextCut();
    }
}

/* has the motion that the cut waits for ended? */
int cEventEnv::calcObjSync() {
    if (!(m_pCut[m_CutNo].m_Flag & EVENT_CUT_WORK::FLAG_SYNC_OBJ)) {
        return 1;
    }

    f32 frame;
    u32 length;
    s8 index = EventMotion.getObjIndex(m_pCut[m_CutNo].m_ObjId, m_pCut[m_CutNo].m_ObjNo);
    if (index == cEventSeqPlayerCommon::PARENT) {
        return 1;
    }
    if (index == cEventSeqPlayerCommon::CAMERA) {
        frame = EventCamera.m_Frame;
        length = EventCamera.getCutLength(m_CutNo);
    } else {
        s16 mainLength = EventActor.getMainMotionLength(index, m_CutNo);
        s16 loopLength = EventActor.getLoopMotionLength(index, m_CutNo);
        int type = EventActor.m_pWork[index].m_MotionType;
        if (type == cEventActorWork::MOTION_NONE) {
            return 1;
        }
        if (loopLength && type != cEventActorWork::MOTION_LOOP) {
            return 0;
        }
        length = loopLength ? loopLength : mainLength;
        frame = EventActor.m_pWork[index].m_MotionFrame;
    }
    return frame >= length - 1.0f;
}

void cEventEnv::calcNextFrameClip() {
    if (EventMessage.isEndMessage() && !isStayCut(m_CutNo)) {
        calcNextFrameSetNextCut();
    }
}

void cEventEnv::calcNextFrameSetNextCut() {
    if (m_pCut[m_CutNo].m_NextCut == EVENT_CUT_WORK::CUT_LAST) {
        setQuitFadeOut(false);
    } else {
        m_NextCutNo = m_pCut[m_CutNo].m_NextCut;
        m_NextCutFrame = 0.0f;
    }
}

void cEventEnv::skipToFrame(int cut, int frame) {
    if (!debugIsToolMode()) {
        m_NextCutNo = cut;
        m_NextCutFrame = frame;
        flagSet(FLAG_JUMP, true);
    }
}

void cEventEnv::setCutStay(int cut) {
    m_pCut[cut].m_Flag |= EVENT_CUT_WORK::FLAG_STAY;
}

int cEventEnv::isStayCut(int cut) {
    return (m_pCut[cut].m_Flag & EVENT_CUT_WORK::FLAG_STAY) != 0;
}

void cEventEnv::setStop(bool on) {
    flagSet(FLAG_STOP, on);
    if (on) {
        Snd.BgmEvPause(BGM_PT_1, BGM_REQ_NONE);
    } else {
        Snd.BgmEvReStart(BGM_PT_1, BGM_REQ_NONE, -1);
    }
}

int cEventEnv::getStop() {
    return flagCk(FLAG_STOP);
}

void cEventEnv::setNotSkip() {
    if (!debugIsToolMode()) {
        flagSet(FLAG_NO_SKIP, true);
    }
}

void cEventEnv::setPlayable() {
    if (!debugIsToolMode()) {
        bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_UNPLAYABLE);
        bitOff(Sys.m_StopFlag[0], cSys::STOP_KEY);
        bitOn(Sys.m_StopFlag[0], cSys::STOP_KEY_EVENT);
    }
}

void cEventEnv::setPlayableNoStopMode(bool on) {
    flagSet(FLAG_0x10, on);
}

void cEventEnv::setUnplayable() {
    if (!debugIsToolMode()) {
        bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_UNPLAYABLE);
        KeyStop();
        bitOff(Sys.m_StopFlag[0], cSys::STOP_KEY_EVENT);
    }
}

void cEventEnv::setStartFadeIn() {
    if (!debugIsToolMode()) {
        if (EventConfig.flagCk(cEventConfig::START_BLACK)) {
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        } else if (!EventConfig.flagCk(cEventConfig::START_NO_FADE)) {
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        }
    }
}

void cEventEnv::setQuitFadeOut(bool isSkip) {
    if (debugIsToolMode() || flagCk(FLAG_QUIT)) {
        return;
    }
    if (isSkip) {
        flagSet(FLAG_SKIP, true);
    }
    /* the same with and without QUIT_KEEP_FADE */
    if (EventConfig.flagCk(cEventConfig::QUIT_KEEP_FADE)) {
        if (!EventConfig.flagCk(cEventConfig::QUIT_NO_FADE) || isSkip) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            flagSet(FLAG_FADE_OUT, true);
        }
    } else {
        if (!EventConfig.flagCk(cEventConfig::QUIT_NO_FADE) || isSkip) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            flagSet(FLAG_FADE_OUT, true);
        }
    }
    flagSet(FLAG_QUIT, true);
}

int cEventEnv::isEndQuitFadeOut() {
    if (debugIsToolMode()) {
        return 0;
    }
    if (!flagCk(FLAG_QUIT) || (flagCk(FLAG_FADE_OUT) && !(Fade.m_Status & FADE_END))) {
        return 0;
    }

    pl00 *pPl = (pl00 *)Getplayer();
    cObjBase *pJacket = GetJacket();

    pPl->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
    pPl->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    if (pJacket && (pJacket->m_ModelFlag & cObj::MODEL_SUSPEND)) {
        pJacket->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pJacket->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    if (pPl->m_pPaper && (pPl->m_pPaper->m_ModelFlag & cObj::MODEL_SUSPEND)) {
        pPl->m_pPaper->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pPl->m_pPaper->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    return 1;
}

void cEventEnv::setQuitFadeIn() {
    if (debugIsToolMode() || !flagCk(FLAG_FADE_OUT)) {
        return;
    }
    if (EventConfig.flagCk(cEventConfig::QUIT_KEEP_FADE) || EventConfig.flagCk(cEventConfig::FLAG_0x20) ||
        EventConfig.flagCk(cEventConfig::START_BLACK)) {
        return;
    }
    bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    Game.m_NoSubScrTime = 15;
}

void cEventEnv::checkSkip() {
    if (canSkip() && (Sys.m_Key.m_Push & KEY_EVENT_SKIP)) {
        setQuitFadeOut(true);
    }
}

int cEventEnv::canSkip() const {
    if (debugIsToolMode()) {
        return 0;
    }
    if (flagCk(FLAG_NO_SKIP)) {
        return 0;
    }
    if (Fade.m_Status) {
        return 0;
    }
    const EVENT_CUT_WORK *pCut = &m_pCut[m_CutNo];
    if (pCut->m_Sync == EVENT_CUT_WORK::SYNC_NONE && pCut->m_NextCut == m_MidSkipCut &&
        m_NextCutFrame >= EventCamera.getCutLength(m_CutNo) - 35) {
        return 0;
    }
    return 1;
}

void cEventEnv::setMidSkipFadeOut() {
    if (!flagCk(FLAG_MID_SKIP)) {
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        flagSet(FLAG_MID_SKIP, true);
    }
}

void cEventEnv::checkMidSkipFadeOut() {
    if (flagCk(FLAG_MID_SKIP) && Fade.m_Status == 0) {
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        skipToFrame(m_MidSkipCut, 0);
        EventMessage.deleteMessage(0xFFFF);
        flagSet(FLAG_MID_SKIP, false);
    }
}

int cEventEnv::isSkipping() const {
    if (flagCk(FLAG_SKIP)) {
        return 1;
    }
    return flagCk(FLAG_MID_SKIP);
}

void cEventEnv::quitPlay() {
}

void cEventEnv::setNextFrame(int cut, f32 frame) {
    m_NextCutNo = cut;
    m_NextCutFrame = frame;
}

f32 cEventEnv::getPassFrame() const {
    return m_pCut[m_CutNo].m_Start + m_CutFrame;
}

/* the frames from this moment of the scene until now */
f32 cEventEnv::getPassFrameFrom(int cut, f32 frame) const {
    f32 sum = 0.0f;
    for (int i = cut; i < m_CutNo; i++) {
        sum += m_pCut[i].m_Length;
    }
    sum += m_CutFrame;
    return sum - frame;
}

int cEventEnv::isStreamShotable() const {
    if (debugIsEditMode()) {
        return flagCk(FLAG_STREAM_SHOT);
    }
    return isMove();
}

int cEventEnv::replaceObjId(eObjId id) {
    return id;
}

void cEventEnv::setCutSyncMess(int cut) {
    if (EventCamera.isLoopCut(cut)) {
        m_pCut[cut].m_Sync = EVENT_CUT_WORK::SYNC_LOOP;
    } else {
        m_pCut[cut].m_Sync = EVENT_CUT_WORK::SYNC_STOP;
    }
}

void cEventEnv::setCutSyncMot(int cut, eObjId id, u8 no) {
    int objId = replaceObjId(id);

    if (m_pCut[cut].m_Sync == EVENT_CUT_WORK::SYNC_LOOP || m_pCut[cut].m_Sync == EVENT_CUT_WORK::SYNC_STOP) {
        if (objId == 0) {
            m_pCut[cut].m_Flag &= ~EVENT_CUT_WORK::FLAG_SYNC_OBJ;
        } else {
            m_pCut[cut].m_Flag |= EVENT_CUT_WORK::FLAG_SYNC_OBJ;
            m_pCut[cut].m_ObjId = objId;
            m_pCut[cut].m_ObjNo = no;
        }
    }
}

void cEventEnv::setExtraPlayMove(void (&func)(int, f32)) {
    m_pExtraMove = &func;
}

void cEventEnv::setExtraPlayMoveObj(void (&func)(cObj *, u8, int, f32)) {
    m_pExtraMoveObj = &func;
}

void cEventEnv::setExtraPlayQuit(void (&func)(int)) {
    m_pExtraQuit = &func;
}

void cEventEnv::callExtraPlayInit() {
    if (!isNoCamera()) {
        if (EventConfig.m_pConfig->m_pInit) {
            EventConfig.m_pConfig->m_pInit();
        }
    }
}

void cEventEnv::callExtraPlayMove() {
    if (m_pExtraMove) {
        m_pExtraMove(m_CutNo, m_CutFrame);
    }
}

void cEventEnv::callExtraPlayMoveObj(cObj *pObj, u8 no) {
    if (m_pExtraMoveObj) {
        m_pExtraMoveObj(pObj, no, m_CutNo, m_CutFrame);
    }
}

void cEventEnv::callExtraPlayQuit() {
    if (m_pExtraQuit) {
        m_pExtraQuit(m_CutNo);
    }
}

int cEventEnv::debugIsEditMode() const {
    switch (m_PlayMode) {
    case EVENT_PLAY_NORMAL:
        return 0;
    case EVENT_PLAY_EDIT0:
        return 1;
    case EVENT_PLAY_EDIT1:
        return 1;
    case EVENT_PLAY_TOOL:
        return 0;
    }
    return 0;
}

int cEventEnv::debugIsToolMode() const {
    switch (m_PlayMode) {
    case EVENT_PLAY_NORMAL:
        return 0;
    case EVENT_PLAY_EDIT0:
        return 1;
    case EVENT_PLAY_EDIT1:
        return 1;
    case EVENT_PLAY_TOOL:
        return 1;
    }
    return 0;
}

f32 cEventEnv::debugGetEventLength() const {
    f32 sum = 0.0f;
    for (int i = 0; i < m_CutNum; i++) {
        sum += m_pCut[i].m_Length;
    }
    return sum;
}

f32 EventInterpolateFloat(f32 from, f32 to, f32 rate) {
    if (from == to) {
        return from;
    }
    return from * (1.0f - rate) + to * rate;
}

cEventEnv EventEnv;
