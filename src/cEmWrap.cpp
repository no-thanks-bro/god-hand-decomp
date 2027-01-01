#include <new>

#include "cEmWrap.h"
#include "cEm00.h"
#include "cEma2.h"
#include "cEmManage.h"
#include "string.h"

bool cEmWrap::searchEm() {
    m_pEm = g_EmManage.GetEm(m_No);
    return m_pEm != 0;
}

void cEmWrap::setPos(const cVec &pos) {
    if (searchEm()) {
        m_pEm->setPos(pos);
        m_pEm->calcParts();
    }
}

void cEmWrap::setPos(const cVec &pos, f32 angY) {
    if (searchEm()) {
        m_pEm->setPosAng(pos, angY);
        m_pEm->calcParts();
    }
}

cVec &cEmWrap::getPos() {
    if (!searchEm()) {
        return (cVec &)ZeroVec;
    }
    return *m_pEm->m_pPos;
}

cVec &cEmWrap::getRot() {
    if (!searchEm()) {
        return (cVec &)ZeroVec;
    }
    return m_pEm->m_Rot;
}

int cEmWrap::release() {
    if (!searchEm() || m_pEm == 0) {
        return 0;
    }
    return g_EmManage.ReleaseEm(m_pEm);
}

void cEmWrap::setMutekiTimer(f32 time) {
    if (searchEm()) {
        m_pEm->m_MutekiTime = time;
    }
}

void cEmWrap::setSuspend(bool on) {
    if (searchEm()) {
        m_pEm->setSuspend(on);
    }
}

void cEmWrap::setLockOff(bool on) {
    if (searchEm()) {
        if (strcmp("cEm00", m_pEm->m_pClassName) == 0) {
            ((cEm00 *)m_pEm)->setLockOff(on);
        }
    }
}

void cEmWrap::setDead() {
    if (searchEm()) {
        m_pEm->setDeadFlag();
    }
}

bool cEmWrap::isDead() {
    if (!searchEm()) {
        return true;
    }
    return m_pEm->checkDeadFlag();
}

void cEmWrap::StartAction() {
    if (searchEm()) {
        m_pEm->StartAction();
    }
}

void cEmWrap::SetVital(int vital) {
    if (searchEm()) {
        m_pEm->setHp(vital);
    }
}

void cEmWrap::SetVitalMax(int vital) {
    if (searchEm()) {
        m_pEm->m_HpMax = vital;
    }
}

int cEmWrap::GetVital() {
    if (!searchEm()) {
        return 0;
    }
    return m_pEm->m_Hp;
}

int cEmWrap::GetVitalMax() {
    if (!searchEm()) {
        return 0;
    }
    return m_pEm->m_HpMax;
}

void cEmWrap::setDropItem(eObjId id) {
    if (searchEm()) {
        m_pEm->m_DropItem = id;
    }
}

void cEmWrap::setScrCollEnable(bool on) {
    if (searchEm()) {
        if (on == true) {
            bitOff(m_pEm->m_GameObjFlag, cGameObj::GAMEOBJ_NO_SCR_COLL);
        } else {
            bitOn(m_pEm->m_GameObjFlag, cGameObj::GAMEOBJ_NO_SCR_COLL);
        }
    }
}

void cEmWrap::SetRaderType(s8 type) {
    if (searchEm()) {
        m_pEm->m_RaderMark = type;
    }
}

bool cEmWrap::CkActive() {
    if (!searchEm() || strcmp("cEm00", m_pEm->m_pClassName) != 0) {
        return false;
    }
    return ((cEm00 *)m_pEm)->CkActive();
}

void cEmWrap::setGoto(const cVec &pos, EM00_GOTO_TYPE type, u32 isStart, f32 time) {
    if (searchEm() && m_pEm->m_Hp > 0) {
        if (strcmp("cEm00", m_pEm->m_pClassName) == 0) {
            ((cEm00 *)m_pEm)->setGoto(pos, type, isStart, time);
        }
    }
}

int cEmWrap::ckGoto() {
    if (!searchEm() || strcmp("cEm00", m_pEm->m_pClassName) != 0) {
        return 0;
    }
    return ((cEm00 *)m_pEm)->ckGoto();
}

void cEmWrap::SetKeepPos(const cVec &pos) {
    if (searchEm()) {
        if (strcmp("cEm00", m_pEm->m_pClassName) == 0) {
            ((cEm00 *)m_pEm)->SetKeepPos(pos);
        }
    }
}

void cEmWrap::SetKeepLength(f32 length) {
    if (searchEm()) {
        if (strcmp("cEm00", m_pEm->m_pClassName) == 0) {
            ((cEm00 *)m_pEm)->SetKeepLength(length);
        }
    }
}

void cEmWrap::clearNoMove() {
    if (searchEm()) {
        if (strcmp("cEm00", m_pEm->m_pClassName) == 0) {
            ((cEm00 *)m_pEm)->clearNoMove();
        }
    }
}

void cEmWrap::StartEscape() {
    if (searchEm()) {
        if (strcmp("cEma2", m_pEm->m_pClassName) == 0) {
            ((cEma2 *)m_pEm)->StartEscape();
        }
    }
}

void cEmWrap::SetEscPos(const cVec &pos) {
    if (searchEm()) {
        if (strcmp("cEma2", m_pEm->m_pClassName) == 0) {
            ((cEma2 *)m_pEm)->SetEscPos(pos);
        }
    }
}

void cEmWrap::setAlphaMode(bool on) {
    if (searchEm()) {
        if (strcmp("cEm00", m_pEm->m_pClassName) == 0) {
            ((cEm00 *)m_pEm)->setAlphaMode(on);
            if (!on) {
                m_pEm->m_FadeFar = 6000;
            } else {
                m_pEm->m_FadeFar = 600;
            }
        }
    }
}
