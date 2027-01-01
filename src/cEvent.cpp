#include <new>
#include "cEvent.h"
#include "cEventConfig.h"
#include "cEventEnv.h"
#include "cEventCamera.h"
#include "cEventActor.h"
#include "cEventVertex.h"
#include "cEventEffect.h"
#include "cEventScrLight.h"
#include "cEventObjLight.h"
#include "cEventFilter.h"
#include "cEventBgm.h"
#include "cEventSe.h"
#include "cEventScrLayer.h"
#include "cEventMessage.h"
#include "cEventVib.h"
#include "cEventWait.h"
#include "cEventFade.h"
#include "cEventAdditionalLight.h"
#include "cEventMotion.h"
#include "HideModelMgr.h"
#include "Sys.h"
#include "bg_mode.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cDvd.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cGame.h"
#include "cNowLoading.h"
#include "cRelSys.h"
#include "cSnd.h"
#include "classFADE.h"
#include "memory.h"
#include "cOmWeapon.h"
#include "pl00.h"
#include "stdio.h"
#include "string.h"
#include "worldLight.h"

/* the module that plays the scenes */
#define EVENT_REL "dll/Release/Event.rel"

cEvent Event;

/* the number in the name of the file */
static int getFileNo(int no) {
    return no;
}

void cEvent::systemInit() {
    m_pReserve = CoreSave.getEventReserve();
    initWork();
    m_Skipped = 0;
    m_pBgmInitFunc = 0;
}

void cEvent::release() {
    if (flagCk(FLAG_REL_LINKED)) {
        RelSys.unlinkNoFree((cRelSys::eRelType)2);
    }
    if (m_pRel) {
        cHeap::owner(m_pRel)->free(m_pRel);
    }
    m_pRel = 0;
    initWork();
}

void cEvent::roomInit() {
    initWork();
}

void cEvent::playStartWait(int no) {
    char path[32];
    int fileNo = getFileNo(no);
    sprintf(path, "event/ev%02x.dat", fileNo);
    if (Dvd.FileExist(path)) {
        while (flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SKIP)) {
            g_Sce->sleep(1);
        }
        g_Sce->startSoftEvent(SOFT_EVENT_PLAY);
        playStart(fileNo);
        while (flagCk(FLAG_PLAY)) {
            g_Sce->sleep(1);
        }
        g_Sce->endSoftEvent();
    }
}

void cEvent::playStart(int no) {
    initEnv(no);
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_EVENT);
    m_Skipped = 0;
    m_Flag |= FLAG_PLAY;
    cPlBase *pPl = Getplayer();
    m_PlPos = *pPl->m_pPos;
    m_PlAngY = pPl->m_Rot.y;
    pPl->m_MutekiTime = 60.0f;
    setState(STATE_FADE_OUT);
    if (EventConfig.flagCk(cEventConfig::START_BLACK)) {
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 0);
    }
}

void cEvent::move() {
    if (!flagCk(FLAG_DEBUG_PLAY)) {
        if (flagCk(FLAG_PLAY)) {
            switch (m_State) {
            case STATE_FADE_OUT:
                if (!moveFadeOut()) {
                    break;
                }
            case STATE_RELEASE:
                if (!moveRelease()) {
                    break;
                }
            case STATE_LOAD:
                if (!moveLoad()) {
                    break;
                }
            case STATE_PLAY:
                if (!movePlay()) {
                    break;
                }
            case STATE_QUIT:
                moveQuit();
                break;
            }
        }
    } else {
        movePlayMain();
    }
}

int cEvent::moveFadeOut() {
    switch (m_Step) {
    case FADE_OUT_START:
        startFadeOut();
        m_Step++;
    case FADE_OUT_WAIT:
        if (isEndFadeOut()) {
            bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
            HideModelMgr::g_Singleton.ResetHiddenModels();
            HideModelMgr::g_Singleton.ClearHiddenModelList();
            bitOn(Sys.m_StopFlag[0], cSys::STOP_HIDE_MODEL);
            g_Sce->setOmSuspend(true);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_OM);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_SUSPEND);
            bitOff(Sys.m_StopFlag[0], cSys::STOP_VIB);
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 0);
            NowLoading->executeTask();
            setState(STATE_RELEASE);
            return 1;
        }
        break;
    }
    return 0;
}

void cEvent::startFadeOut() {
    if ((int)Sys.m_Flag58c[0] < 0) {
        return;
    }
    if (EventConfig.flagCk(cEventConfig::START_NO_FADE)) {
        return;
    }
    if (EventConfig.flagCk(cEventConfig::START_NO_FADE2)) {
        return;
    }
    if (EventConfig.flagCk(cEventConfig::START_BLACK)) {
        return;
    }
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
}

int cEvent::isEndFadeOut() {
    if ((int)Sys.m_Flag58c[0] < 0) {
        return 0;
    }
    if (EventConfig.flagCk(cEventConfig::START_NO_FADE)) {
        return 1;
    }
    if (EventConfig.flagCk(cEventConfig::START_NO_FADE2)) {
        return 1;
    }
    if (EventConfig.flagCk(cEventConfig::START_BLACK)) {
        return 1;
    }
    return Fade.isEnd();
}

int cEvent::moveRelease() {
    ((pl00 *)Getplayer())->reset();
    if (EventConfig.flagCk(cEventConfig::KEEP_ROOM)) {
        setState(STATE_LOAD);
        return 1;
    }
    switch (m_Step) {
    case RELEASE_EM:
        g_EmManage.ReleaseEmAll();
        m_Step++;
        break;
    case RELEASE_CHECK_DATA:
        if (EventConfig.flagCk(cEventConfig::KEEP_EM_DATA)) {
            setState(STATE_LOAD);
            return 1;
        }
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        m_Step++;
        break;
    case RELEASE_DATA:
        g_EmdManager.clear();
        cDataHolder *pHolder = g_EmdManager.m_pHolder;
        int i = g_EmdManager.m_Num;
        if (pHolder) {
            while (i--) {
                pHolder[i].systemInit();
            }
        }
        setState(STATE_LOAD);
        return 1;
    }
    return 0;
}

int cEvent::moveLoad() {
    switch (m_Step) {
    case LOAD_REL:
        for (s16 i = 0; i < SE_BLK_NUM; i++) {
            Snd.SeFadeOutBlk(i, 0);
        }
        startLoadRel();
        if (!m_pBgmInitFunc) {
            Snd.BgmEvDataInit(getEventNo());
        } else {
            m_pBgmInitFunc();
            m_pBgmInitFunc = 0;
        }
        m_Step++;
    case LOAD_REL_WAIT:
        if (!isEndLoadRel()) {
            return 0;
        }
        if (!m_pRel) {
            setState(STATE_QUIT);
            return 0;
        }
        linkRel();
        clearSystem(m_EventNo);
        m_Step++;
    case LOAD_DATA:
        startLoadData();
        m_Step++;
    case LOAD_BGM_WAIT:
        if (flagCk(FLAG_DATA)) {
            if (!Snd.BgmEvDataCheck()) {
                break;
            }
            Snd.BgmEvCutSet(-1);
        }
        m_Step++;
    case LOAD_DATA_WAIT:
        if (!isEndLoadData()) {
            return 0;
        }
        if (flagCk(FLAG_DATA)) {
            if (!Snd.BgmEvCutCheck(-1)) {
                return 0;
            }
        } else {
            setState(STATE_QUIT);
            return 0;
        }
        setData();
        startCreateWork();
        m_Step++;
        if (flagCk(FLAG_NO_MEMORY)) {
            setState(STATE_QUIT);
            return 0;
        }
    case LOAD_CREATE_WAIT:
        if (!isEndCreateWork()) {
            break;
        }
        if (!EventActor.isEndNormal()) {
            Snd.BgmEvFadeOut(BGM_PT_1, BGM_REQ_NONE);
            setState(STATE_QUIT);
            return 0;
        }
        m_Flag |= FLAG_CREATED;
        if (!flagCk(FLAG_WAIT_START)) {
            NowLoading->exitTask();
            setState(STATE_PLAY);
            return 1;
        }
        m_Step++;
    case LOAD_START_WAIT:
        if (flagCk(FLAG_START)) {
            setState(STATE_PLAY);
            NowLoading->exitTask();
            return 1;
        }
        break;
    }
    return 0;
}

int cEvent::movePlay() {
    switch (m_Step) {
    case PLAY_INIT:
        movePlayInit();
        m_Step++;
    case PLAY_MAIN:
        if (movePlayMain()) {
            movePlayQuit();
            setState(STATE_QUIT);
            return 1;
        }
        break;
    }
    return 0;
}

void cEvent::movePlayInit() {
    if (!flagCk(FLAG_INIT_ENV)) {
        return;
    }
    if (flagCk(FLAG_MOVE)) {
        return;
    }
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_EVENT_MOVE);
    EventEnv.initPlay();
    EventEnv.callExtraPlayInit();
    EventCamera.initPlay();
    EventActor.initPlay();
    EventVertex.initPlay();
    EventEffect.initPlay();
    EventScrLight.initPlay();
    EventObjLight.initPlay();
    EventFilter.initPlay();
    EventBgm.initPlay();
    EventSe.initPlay();
    EventScrLayer.initPlay();
    EventMessage.initPlay();
    EventVib.initPlay();
    EventWait.initPlay();
    EventFade.initPlay();
    EventAdditionalLight.initPlay();
    m_Flag |= FLAG_MOVE;
}

int cEvent::movePlayMain() {
    if (!flagCk(FLAG_MOVE)) {
        return 0;
    }
    EventEnv.updateFrame();
    EventEnv.movePlay();
    EventEnv.callExtraPlayMove();
    EventCamera.movePlay();
    EventActor.movePlay();
    EventVertex.movePlay();
    EventEffect.movePlay();
    EventScrLight.movePlay();
    EventObjLight.movePlay();
    EventFilter.movePlay();
    EventBgm.movePlay();
    EventSe.movePlay();
    EventScrLayer.movePlay();
    EventMessage.movePlay();
    EventVib.movePlay();
    EventWait.movePlay();
    EventFade.movePlay();
    EventAdditionalLight.movePlay();
    return EventEnv.calcNextFrame();
}

void cEvent::movePlayQuit() {
    if (!flagCk(FLAG_MOVE)) {
        return;
    }
    if (EventEnv.isSkip()) {
        m_Skipped = 1;
    }
    EventCamera.quitPlay();
    EventActor.quitPlay();
    EventEnv.quitPlay();
    EventVertex.quitPlay();
    EventEffect.quitPlay();
    EventScrLight.quitPlay();
    EventObjLight.quitPlay();
    EventFilter.quitPlay();
    EventBgm.quitPlay();
    EventSe.quitPlay();
    EventScrLayer.quitPlay();
    EventMessage.quitPlay();
    EventVib.quitPlay();
    EventWait.quitPlay();
    EventFade.quitPlay();
    EventAdditionalLight.quitPlay();
    EventEnv.callExtraPlayQuit();
    m_Flag &= ~FLAG_MOVE;
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_EVENT_MOVE);
}

void cEvent::moveQuit() {
    if (!flagCk(FLAG_REL_LINKED) || !flagCk(FLAG_DATA)) {
        quit();
        return;
    }
    switch (m_Step) {
    case QUIT_START:
        if (!EventConfig.flagCk(cEventConfig::QUIT_KEEP_FADE)) {
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 0);
            Set_bg_mode(1, 0, 0, 0);
            NowLoading->executeTask();
        }
        startReleaseObj();
    default:
        m_Step++;
        break;
    case QUIT_END:
        if (isEndReleaseObj()) {
            quit();
        }
        break;
    }
}

void cEvent::quit() {
    releaseWork();
    if (m_pData) {
        cHeap::owner(m_pData)->free(m_pData);
    }
    bitOff(CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_DARK_OFF);
    pl00 *pPl = (pl00 *)Getplayer();
    cObjBase *pJacket = GetJacket();
    pPl->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
    pPl->m_ModelFlag &= ~2;
    if (pJacket) {
        pJacket->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pJacket->m_ModelFlag &= ~2;
    }
    if (pPl->m_pPaper) {
        pPl->m_pPaper->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        pPl->m_pPaper->m_ModelFlag &= ~2;
    }
    g_Sce->moveObjPos(pPl, m_PlPos.x, m_PlPos.y, m_PlPos.z, m_PlAngY);
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_EVENT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_HIDE_MODEL);
    if (flagCk(FLAG_REL_LINKED)) {
        EventEnv.setQuitFadeIn();
        unlinkRel();
        if (m_pRel) {
            cHeap::owner(m_pRel)->free(m_pRel);
        }
        m_pRel = 0;
    }
    initWork();
    if (!EventConfig.flagCk(cEventConfig::QUIT_KEEP_FADE) && !EventConfig.flagCk(cEventConfig::QUIT_NO_ENEMY) &&
        !EventConfig.flagCk(cEventConfig::KEEP_ROOM)) {
        g_EmSet.setEmAll();
        Set_bg_mode(1, World_light_work.m_BgR, World_light_work.m_BgG, World_light_work.m_BgB);
        bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
        Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        Game.m_NoSubScrTime = 15;
    }
    if (EventConfig.flagCk(cEventConfig::KEEP_ROOM)) {
        bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    }
    if (!EventConfig.flagCk(cEventConfig::QUIT_KEEP_FADE)) {
        NowLoading->exitTask();
    }
}

/* the path of the module; it can come from the PC of the developer */
inline void getRelPath(char *path) {
    if (Sys.m_Flag58c[1] & cSys::FLAG58C_HOST_DLL) {
        sprintf(path, "host0:d:/godhand/localdll/%s", EVENT_REL);
    } else {
        sprintf(path, "%s", EVENT_REL);
    }
}

void cEvent::startLoadRel() {
    if (!flagCk(FLAG_REL_LINKED)) {
        char path[64];
        getRelPath(path);
        m_pRel = 0;
        m_DvdId = Dvd.ReadAlloc(path, &m_pRel, *DefalutHeap(), DVD_ID_NONE, 0, 0, 0);
    }
}

int cEvent::isEndLoadRel() {
    return Dvd.Check(m_DvdId) == 0;
}

void cEvent::linkRel() {
    if (!flagCk(FLAG_REL_LINKED)) {
        char path[64];
        getRelPath(path);
        if (m_pRel) {
            RelSys.linkNoAlloc(m_pRel, path, (cRelSys::eRelType)2);
            m_Flag |= FLAG_REL_LINKED;
        }
    }
}

void cEvent::unlinkRel() {
    if (flagCk(FLAG_REL_LINKED)) {
        RelSys.unlinkNoFree((cRelSys::eRelType)2);
        m_Flag &= ~FLAG_REL_LINKED;
    }
}

void cEvent::startLoadData() {
    char path[32];
    sprintf(path, "/event/ev%02x.dat", getEventNo());
    m_pData = 0;
    m_DvdId = Dvd.ReadAlloc(path, (void **)&m_pData, *DefalutHeap(), DVD_ID_NONE, 0, 0, 0);
    if (m_pData) {
        m_Flag |= FLAG_DATA;
    }
}

int cEvent::isEndLoadData() {
    return Dvd.Check(m_DvdId) == 0;
}

void cEvent::initEnv(int no) {
    if (!flagCk(FLAG_INIT_ENV)) {
        initWork();
        m_EventNo = no;
        EventConfig.setEventNo(no);
        m_Flag |= FLAG_INIT_ENV;
    }
}

void cEvent::initWork() {
    m_State = 0;
    m_Step = 0;
    m_StepSub = 0;
    m_StateSub = 0;
    m_Flag = 0;
    m_EventNo = 0;
    m_pData = 0;
}

void cEvent::clearSystem(int no) {
    memset(&EventEnv, 0, sizeof(EventEnv));
    memset(&EventCamera, 0, sizeof(EventCamera));
    memset(&EventActor, 0, sizeof(EventActor));
    memset(&EventVertex, 0, sizeof(EventVertex));
    memset(&EventEffect, 0, sizeof(EventEffect));
    memset(&EventScrLight, 0, sizeof(EventScrLight));
    memset(&EventObjLight, 0, sizeof(EventObjLight));
    memset(&EventFilter, 0, sizeof(EventFilter));
    memset(&EventSe, 0, sizeof(EventSe));
    memset(&EventBgm, 0, sizeof(EventBgm));
    memset(&EventScrLayer, 0, sizeof(EventScrLayer));
    memset(&EventVib, 0, sizeof(EventVib));
    memset(&EventWait, 0, sizeof(EventWait));
    memset(&EventFade, 0, sizeof(EventFade));
    memset(&EventAdditionalLight, 0, sizeof(EventAdditionalLight));
    EventEnv.setEventNo(no);
}

void cEvent::setData() {
    EventEnv.m_CutNum = m_pData->m_CutNum;
    EventCamera.setCameraCut((cEventCameraCut *)m_pData->getTable(EVENT_DATA::TABLE_CAMERA), (u32)m_pData);
    EventActor.setActorInfo((cEventActorInfo *)m_pData->getTable(EVENT_DATA::TABLE_ACTOR_INFO), m_pData->m_ActorNum);
    EventActor.setActorCut((cEventActorCut *)m_pData->getTable(EVENT_DATA::TABLE_ACTOR_CUT), (u32)m_pData);
    EventVertex.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_VERTEX));
    EventEffect.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_EFFECT));
    EventEffect.registEffData(m_pData->getTable(EVENT_DATA::TABLE_EFFECT_DATA));
    EventScrLight.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_SCR_LIGHT));
    EventObjLight.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_OBJ_LIGHT));
    EventFilter.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_FILTER));
    EventSe.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_SE));
    EventBgm.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_BGM));
    EventScrLayer.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_SCR_LAYER));
    EventVib.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_VIB));
    EventWait.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_WAIT));
    EventFade.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_FADE));
    EventAdditionalLight.setSeqTable((EVENT_SEQ_TABLE *)m_pData->getTable(EVENT_DATA::TABLE_ADDITIONAL_LIGHT));
}

void cEvent::startCreateWork() {
    if (!EventEnv.allocateWork() || !EventActor.allocateWork()) {
        m_Flag |= FLAG_NO_MEMORY;
    } else {
        EventActor.suspendUnneededObj();
        EventActor.startCreateObj();
    }
}

int cEvent::isEndCreateWork() const {
    return EventActor.isEndCreateObj();
}

void cEvent::startReleaseObj() {
    EventActor.startReleaseObj();
}

int cEvent::isEndReleaseObj() {
    return EventActor.isEndReleaseObj() != 0;
}

void cEvent::releaseWork() {
    if (flagCk(FLAG_DATA)) {
        EventActor.releaseWork();
        EventActor.unsuspendAllObj();
        EventEnv.releaseWork();
    }
}

void cEvent::setExtraPlayMove(void (&func)(int, f32)) {
    EventEnv.setExtraPlayMove(func);
}

void cEvent::setExtraPlayMoveObj(void (&func)(cObj *, u8, int, f32)) {
    EventEnv.setExtraPlayMoveObj(func);
}

void cEvent::setExtraPlayQuit(void (&func)(int)) {
    EventEnv.setExtraPlayQuit(func);
}

int cEvent::getEventNo() {
    return m_EventNo;
}

f32 cEvent::getCutFrame() const {
    return EventEnv.m_CutFrame;
}

u32 cEvent::getCutNo() {
    return EventEnv.m_CutNo;
}

void cEvent::setCutSyncMess(int cut) {
    EventEnv.setCutSyncMess(cut);
}

void cEvent::clearCutSync() {
    EventEnv.m_pCut[EventEnv.m_CutNo].m_Sync = 0;
}

int cEvent::isPlaying() const {
    if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        return 0;
    }
    return m_State == STATE_PLAY;
}

cObjBase *cEvent::getObjPtr(eObjId id, u8 no) {
    return EventMotion.getObjPtr(id, no);
}

void cEvent::setBgmInitFunc(void (*func)()) {
    m_pBgmInitFunc = func;
}

void cEvent::setMessNo(u16 no) {
    m_MessNo = no;
    m_Flag |= FLAG_MESS;
}
