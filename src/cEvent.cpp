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
#include "include_asm.h"
#include "memory.h"
#include "pl00.h"
#include "stdio.h"
#include "string.h"
#include "worldLight.h"

/* the module that plays the scenes */
#define EVENT_REL "dll/Release/Event.rel"

extern "C" EVENT_RESERVE *func_001F9FF0(cCoreSave *);
extern "C" void func_002CBC58(cSnd *, s16, s16);
extern "C" void func_002D1E18(cSnd *, eBgmPt, eBgmReqNo);

/* the path of the module; it can come from the PC of the developer */
inline void getRelPath(char *path) {
    if (Sys.m_Flag58c[1] & cSys::FLAG58C_HOST_DLL) {
        sprintf(path, "host0:d:/godhand/localdll/%s", EVENT_REL);
    } else {
        sprintf(path, "%s", EVENT_REL);
    }
}

cEvent Event;

/* the number in the name of the file */
static int getFileNo(int no) {
    return no;
}

void cEvent::systemInit() {
    m_pReserve = func_001F9FF0(&CoreSave);
    initWork();
    m_Skipped = 0;
    m_pBgmInitFunc = 0;
}

void cEvent::release() {
    if (flagTest((u32)m_Flag, FLAG_REL_LINKED)) {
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
        while (flagTest(Sys.m_Flag5e4[0], 4)) {
            g_Sce->sleep(1);
        }
        g_Sce->startSoftEvent(SOFT_EVENT_PLAY);
        playStart(fileNo);
        while (flagCk(EVENT_PLAY)) {
            g_Sce->sleep(1);
        }
        g_Sce->endSoftEvent();
    }
}

void cEvent::playStart(int no) {
    initEnv(no);
    bitOn(Sys.m_Flag5e4[0], 29);
    m_Skipped = 0;
    m_Flag |= 1 << FLAG_PLAY;
    cPlBase *pPl = Getplayer();
    m_PlPos = *pPl->m_pPos;
    m_PlAngY = pPl->m_Rot.y;
    pPl->m_MutekiTime = 60.0f;
    setState(STATE_FADE_OUT);
    if (flagTest(EventConfig.m_Flag, cEventConfig::START_BLACK)) {
        Fade.start(0, 10, 0, 0xFF000000, 0xFF000000, 0);
    }
}

INCLUDE_ASM(move__6cEvent);

INCLUDE_ASM(moveFadeOut__6cEvent);

void cEvent::startFadeOut() {
    if ((int)Sys.m_Flag58c[0] < 0) {
        return;
    }
    if (flagTest(EventConfig.m_Flag, cEventConfig::START_NO_FADE)) {
        return;
    }
    if (flagTest(EventConfig.m_Flag, cEventConfig::START_NO_FADE2)) {
        return;
    }
    if (flagTest(EventConfig.m_Flag, cEventConfig::START_BLACK)) {
        return;
    }
    Fade.start(0, 10, 0, 0, 0xFF000000, 15);
}

int cEvent::isEndFadeOut() {
    if ((int)Sys.m_Flag58c[0] < 0) {
        return 0;
    }
    if (flagTest(EventConfig.m_Flag, cEventConfig::START_NO_FADE)) {
        return 1;
    }
    if (flagTest(EventConfig.m_Flag, cEventConfig::START_NO_FADE2)) {
        return 1;
    }
    if (flagTest(EventConfig.m_Flag, cEventConfig::START_BLACK)) {
        return 1;
    }
    return Fade.isEnd();
}

INCLUDE_ASM(moveRelease__6cEvent);

INCLUDE_ASM(moveLoad__6cEvent);

int cEvent::movePlay() {
    switch (m_Step) {
    case 0:
        movePlayInit();
        m_Step++;
    case 1:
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
    if (!flagTest(m_Flag, FLAG_INIT_ENV)) {
        return;
    }
    if (flagTest(m_Flag, FLAG_MOVE)) {
        return;
    }
    bitOn(Sys.m_Flag5e4[0], 0);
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
    m_Flag |= 1 << FLAG_MOVE;
}

int cEvent::movePlayMain() {
    if (!flagTest((u32)m_Flag, FLAG_MOVE)) {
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
    if (!flagTest(m_Flag, FLAG_MOVE)) {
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
    m_Flag &= ~(1 << FLAG_MOVE);
    bitOff(Sys.m_Flag5e4[0], 0);
}

INCLUDE_ASM(moveQuit__6cEvent);

INCLUDE_ASM(quit__6cEvent);

INCLUDE_ASM(startLoadRel__6cEvent);

int cEvent::isEndLoadRel() {
    return Dvd.Check(m_DvdId) == 0;
}

void cEvent::linkRel() {
    if (!flagTest((u32)m_Flag, FLAG_REL_LINKED)) {
        char path[64];
        getRelPath(path);
        if (m_pRel) {
            RelSys.linkNoAlloc(m_pRel, path, (cRelSys::eRelType)2);
            m_Flag |= 1 << FLAG_REL_LINKED;
        }
    }
}

void cEvent::unlinkRel() {
    if (flagTest((u32)m_Flag, FLAG_REL_LINKED)) {
        RelSys.unlinkNoFree((cRelSys::eRelType)2);
        m_Flag &= ~(1 << FLAG_REL_LINKED);
    }
}

INCLUDE_ASM(startLoadData__6cEvent);

int cEvent::isEndLoadData() {
    return Dvd.Check(m_DvdId) == 0;
}

void cEvent::initEnv(int no) {
    if (!flagTest((u32)m_Flag, FLAG_INIT_ENV)) {
        initWork();
        m_EventNo = no;
        EventConfig.setEventNo(no);
        m_Flag |= 1 << FLAG_INIT_ENV;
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
        m_Flag |= 1 << FLAG_NO_MEMORY;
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

INCLUDE_ASM(releaseWork__6cEvent);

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
    if (!(Sys.m_Flag5e4[0] & 0x20000000)) {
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

void cEvent::setBgmNo(u16 no) {
    m_BgmNo = no;
    m_Flag |= 1 << FLAG_BGM;
}
