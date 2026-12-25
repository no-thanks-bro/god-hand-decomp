/* Functions of src/cOmBase.cpp that compare as MATCH (tools/try.py), to be moved there. D_00747A84 is a flag word of Sys (0x5E4). */
#include "cOmBase.h"

extern u32 D_00747A84;
void ReleaseObj(cObj *obj);

int cOmBase::setOmData(const OM_SET_DATA *data) {
    m_pOmData = data;
    if (data->m_DropItem) {
        if (data->m_DropItem < 0x200) {
            m_DropItem = data->m_DropItem + 0x300;
        } else {
            m_DropItem = data->m_DropItem + 0x700;
        }
    }
    Initialize();
    return 1;
}

void cOmBase::Move() {
    if (moveBegin()) {
        moveEnd();
    }
}

bool cOmBase::canCarry() {
    if (bitTest(m_OmStat, OM_STAT_CARRY)) {
        return true;
    }
    return false;
}

void cOmBase::setPos(const cVec &pos) {
    cGameObj::setPos(pos);
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

void cOmBase::setRot(const cVec &rot) {
    cGameObj::setRot(rot);
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

void cOmBase::setBreak() {
}

void cOmBase::dieCommon() {
    ReleaseObj(this);
}

void cOmBase::moveEnd() {
    if (bitTest(m_OmStat, OM_STAT_BREAK) == 1 && !bitTest(m_OmFlag, 9) && !(D_00747A84 & 0x1000000)) {
        bitOff(m_OmFlag, 6);
    }
    ScrollTexture(1.0f);
    if (bitTest(m_OmFlag, OM_FLAG_MOVED) == 1 || bitTest(m_OmFlag, OM_FLAG_CALC_ALWAYS) == 1 || m_PosOld != *m_pPos || m_RotOld != m_Rot) {
        calcParts();
        bitOff(m_OmFlag, OM_FLAG_MOVED);
    }
    m_PosOld = *m_pPos;
    m_RotOld = m_Rot;
    if (m_pPos->y < -1000.0f) {
        dieCommon();
    }
}
