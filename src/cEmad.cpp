#include <new>
#include "cEmad.h"
#include "Sys.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cMessage.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cSnd.h"
#include "capVu0.h"
#include "classFADE.h"
#include "espSys.h"
#include "fpu.h"
#include "motion.h"
#include "stageData.h"
#include "turn.h"

void enter(void *arg);
static void enterTask(void *arg);

cEmad::cEmad() {
    m_pClassName = "cEmad";
}

cEmad::~cEmad() {
    KillMotionEffect(this);
    EspSys.effDataRelease(eEffDataType_Em7f);
    if (m_SeId) {
        Snd.SeStop(m_SeId);
    }
    Release();
}

int cEmad::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    m_Set = *pSet;
    m_EmKind = pSet->m_Kind;
    EspSys.effDataRegist(eEffDataType_Em7f, (void *)DATA(4));

    /* it is gone from a room for good */
    switch (Sys.m_RoomNo) {
    case 0x105:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R105)) {
            return 0;
        }
        break;
    case 0x102:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R102)) {
            return 0;
        }
        break;
    case 0x204:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R204)) {
            return 0;
        }
        break;
    case 0x300:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R300)) {
            return 0;
        }
        break;
    case 0x404:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R404)) {
            return 0;
        }
        break;
    case 0x503:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R503)) {
            return 0;
        }
        break;
    case 0x607:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R607)) {
            return 0;
        }
        break;
    case 0x701:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R701)) {
            return 0;
        }
        break;
    case 0x802:
        if (bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_EMAD_R802)) {
            return 0;
        }
        break;
    }
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(pSet, pParent);
    m_Scale.x = m_Scale.y = m_Scale.z = 0.5f;
    SetMotion(this, DATA(3), 0, 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    m_IKFlag |= IK_OFF;
    setRotationOrder(4);
    m_RaderMark = 0;
    KageInit(m_KageWork, HUMAN_SHADOWLIST);
    SetEffect(eEffDataType_Em7f, eEffId_1, this, 0, -1, EFF_OWNER_SAME);
    m_SeId = SND_ID_0;
    return 1;
}

void cEmad::Release() {
}

void cEmad::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    checkEnter();
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(3), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        moveMotion(this);
        break;
    }
    SetSeqEffect();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    fadeNearCamera(0);
    if (Snd.SeEndCk(m_SeId)) {
        m_SeId = (eSndId)Snd.SeCall(SE_BLK_EM, 18, *this, 0, 0, 0, 0);
    }
    m_PosOld = *m_pPos;
}

void cEmad::checkEnter() {
    if (Sce()->m_IsExtraGame == 1) {
        return;
    }
    if (checkDeadFlag() == true) {
        return;
    }
    cVec dist = *Getplayer()->getPos() - *getPos();
    if (fpuAbs(Getplayer()->getPos()->y - getPos()->y) < 2.0f && capVu0LengthSq(dist) < 3.0f * 3.0f
        && Dest_ck(*Getplayer()->getPos(), Getplayer()->getRot()->y, *getPos(), RAD(110.0f))
        && !ChkLine(*Getplayer()->getPos(), *getPos(), 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_TALK, ACT_BTN_TYPE_0, (void *)enter, this, ACT_FUNC_CALL);
    }
}

void enter(void *arg) {
    Sce()->startSoftEvent(SOFT_EVENT_2);
    bitOffTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_STOP);
    int no = Sce()->taskExec((void *)enterTask, arg, 1);
    Sce()->setTaskNoStop(no);
}

static void enterTask(void *arg) {
    cEmad *pEm = (cEmad *)arg;
    pEm->setSuspend(false);
    Getplayer()->setSuspend(false);
    eSndId se = (eSndId)Snd.SeCall(SE_BLK_EM, 0, *pEm, 0, 0, 0, 0);
    Sce()->execUpCut(0x3004, (const char *)0, false, 0, 1);
    Snd.SeFadeOut(se, 15);
    if (Message->m_Answer == 0) {
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        Sce()->sleep(15);
        Sce()->endSoftEvent();
        Sce()->beginExtraGame(cEmad::EXTRA_GAME_ROOM, cVec(2.0f, 1.61f, 0.0f), 0.0f);
    } else {
        Sce()->endSoftEvent();
    }
    Sce()->exit();
}

bool cEmad::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEmad::vfunc_20() {
}

int cEmad::initModel() {
    const SCR_HEADER *pModel = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(pModel, tex, false, false);
    }
    return 0;
}
