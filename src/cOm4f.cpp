#include <new>
#include "cOm4f.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCamManager.h"
#include "cDamageUnit.h"
#include "cOm5f.h"
#include "cParts.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cSnd.h"
#include "fpu.h"
#include "mtx.h"
#include "turn.h"

static void (cOm4f::*R0_func[])() = {
    &cOm4f::R0_wait,
    &cOm4f::R0_open,
    &cOm4f::R0_close,
    &cOm4f::R0_die
};

cOm4f::cOm4f() {
    m_pDoor = 0;
}

cOm4f::~cOm4f() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOm4f::Initialize() {
    cOmBase::Initialize();
    cVec pos(0.0f, 0.0f, 0.7f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollSphere(m_Mtx, pos, 0.5f);
    }
    initHp(9999);
    m_HitCheckOfs = pos;
    setOpenCloseRot(PI / 3.0f, -PI / 3.0f);
    m_Lock = false;
    m_Active = false;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    setCloseFix();
    setEventMode(true);
    return 1;
}

void cOm4f::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        m_HitCheckPos = m_Mtx * m_HitCheckOfs;
        m_HitCheckPos.y -= 1.0f;
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm4f::R0_wait() {
    if (!isActive() && !m_Lock) {
        cVec pos(*getPos());
        cVec posPl(*Getplayer()->getPos());
        f32 height = fpuAbs(pos.y - posPl.y);
        pos.y = posPl.y;
        cVec vec = pos - posPl;
        if (height < 2.0f && vec.magnitudeSq() < 1.5f * 1.5f) {
            if (Dest_ck(posPl, Getplayer()->getRot()->y, pos, 75.0f * (PI / 180.0f))) {
                if (!isOpen()) {
                    g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_SWITCH_ON, ACT_BTN_TYPE_0, (void *)actOpen, this, ACT_FUNC_CALL);
                } else {
                    g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_SWITCH_OFF, ACT_BTN_TYPE_0, (void *)actClose, this, ACT_FUNC_CALL);
                }
            }
        }
    }
    moveDoor();
}

void cOm4f::R0_open() {
    switch (m_Rno1) {
    case MOVE_INIT:
        if (m_Open == true) {
            break;
        }
        m_Sub.initMove1_ang(this, 0, 12, cVec(m_OpenRot - m_CloseRot, 0.0f, 0.0f), 0.2f, 0.0f, 0);
        m_Sub.setVibration(3, 3, 4.0f, 0.0f, 4.0f);
        m_Timer = 7;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case MOVE_WAIT:
        if (m_Timer < 0) {
            Snd.SeCall(SE_BLK_2, 0x85, -1, -1, 0, 0);
            m_Rno1 = MOVE_MOVE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case MOVE_MOVE:
        if (!m_Sub.move()) {
            m_Open = true;
            m_Active = false;
            m_Timer = 15;
            m_Rno1 = MOVE_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case MOVE_END:
        if (m_Timer < 0) {
            endEvent();
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    }
}

void cOm4f::R0_close() {
    switch (m_Rno1) {
    case MOVE_INIT:
        if (!m_Open) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        m_Sub.initMove1_ang(this, 0, 12, cVec(m_CloseRot - m_OpenRot, 0.0f, 0.0f), 0.2f, 0.0f, 0);
        m_Sub.setVibration(3, 3, 4.0f, 0.0f, 4.0f);
        m_Timer = 7;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case MOVE_WAIT:
        if (m_Timer < 0) {
            Snd.SeCall(SE_BLK_2, 0x85, -1, -1, 0, 0);
            m_Rno1 = MOVE_MOVE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case MOVE_MOVE:
        if (!m_Sub.move()) {
            m_Open = false;
            m_Active = false;
            m_Timer = 15;
            m_Rno1 = MOVE_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case MOVE_END:
        if (m_Timer < 0) {
            endEvent();
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    }
}

void cOm4f::R0_die() {
    dieCommon();
}

void cOm4f::actOpen(cOm4f *pObj) {
    pObj->setOpen();
}

void cOm4f::actClose(cOm4f *pObj) {
    pObj->setClose();
}

void cOm4f::startEvent() {
    if (m_EventMode) {
        Sce()->startSoftEvent(SOFT_EVENT_0);
        bitOn(Sys.m_StopFlag, cSys::STOP_SCENARIO);
        cVec target(*getPos());
        cVec pos(1.0f, 1.0f, 4.0f);
        pos = m_Mtx * pos;
        CamManager.setSubScrCamera(0);
        CamManager.m_SubScrCamera.m_Target = target;
        CamManager.m_SubScrCamera.m_Pos = pos;
    }
}

void cOm4f::endEvent() {
    if (m_EventMode) {
        CamManager.setPlCamera(0);
        Sce()->endSoftEvent();
        bitOff(Sys.m_StopFlag, cSys::STOP_SCENARIO);
    }
}

void cOm4f::setOpen() {
    if (m_Lock != true && !m_Open) {
        m_Active = true;
        startEvent();
        m_Rno0 = R0_OPEN;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm4f::setClose() {
    if (m_Lock != true && m_Open == true) {
        m_Active = true;
        startEvent();
        m_Rno0 = R0_CLOSE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm4f::setOpenFix() {
    if (!m_Open) {
        if (getParts(0)) {
            getParts(0)->m_Rot.set(m_OpenRot, 0.0f, 0.0f);
        }
        m_Open = true;
        m_Active = false;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm4f::setCloseFix() {
    if (m_Open == true) {
        if (getParts(0)) {
            getParts(0)->m_Rot.set(m_CloseRot, 0.0f, 0.0f);
        }
        m_Open = false;
        m_Active = false;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

bool cOm4f::isOpen() {
    return m_Open;
}

bool cOm4f::isActive() {
    return m_Active;
}

void cOm4f::setEventMode(bool on) {
    m_EventMode = on;
}

void cOm4f::setLock(bool on) {
    m_Lock = on;
}

void cOm4f::connectDoor(cOm5f *door) {
    m_pDoor = door;
}

void cOm4f::moveDoor() {
    if (m_pDoor) {
        if (isOpen() == true && !m_pDoor->isOpen() && !m_pDoor->isMove()) {
            m_pDoor->setOpen();
        }
        if (!isOpen() && m_pDoor->isOpen() == true && !m_pDoor->isMove()) {
            m_pDoor->setClose();
        }
    }
}

void cOm4f::setOpenCloseRot(f32 open, f32 close) {
    m_OpenRot = open;
    m_CloseRot = close;
    if (m_Open == true) {
        if (getParts(0)) {
            getParts(0)->m_Rot.set(m_OpenRot, 0.0f, 0.0f);
        }
    } else {
        if (getParts(0)) {
            getParts(0)->m_Rot.set(m_CloseRot, 0.0f, 0.0f);
        }
    }
}
