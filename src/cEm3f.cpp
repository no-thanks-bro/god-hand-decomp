#include <new>
#include "cEm3f.h"
#include "Sys.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "capVu0.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"

cEm3f::cEm3f() {
    m_pClassName = "cEm3f";
}

cEm3f::~cEm3f() {
    Release();
}

int cEm3f::Initialize() {
    SET_EM_DATA set;
    field_0x564 = OBJ_ID_EM3F;
    set.m_Pos.x = 0.0f;
    set.m_Pos.y = 0.0f;
    set.m_Pos.z = 0.0f;
    set.m_AngY = 0.0f;
    if (initModel()) {
        cEmBase::setup(&set, 0);
        m_pParent = 0;
        m_ParentParts = 0;
        calcParts();
        m_IK.InverseKinematics(this);
        calcWorldParts();
        m_HpBarOff = 1;
        field_0x531 = -1;
        g_CollSolidManage.SetActive(this, false);
        setRotationOrder(4);
        m_LockOff = 0;
        initHp(this, 1);
        field_0x1568 = 0;
        field_0x1564 = 0.02f;
        return 1;
    }
    return 0;
}

void cEm3f::Release() {
}

void cEm3f::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    calcParentPos();
    calcParts();
    m_PosOld = *m_pPos;
}

bool cEm3f::isClip() const {
    if (stopCk(1)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, 9);
}

void cEm3f::vfunc_20() {
}

int cEm3f::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm3f::calcParentPos() {
    if (m_pParent) {
        cParts *pParts = m_pParent->getParts(m_ParentParts);
        if (pParts) {
            *m_pPos = m_ParentPos;
            *m_pPos *= pParts->m_Mtx;
            m_Rot = m_pParent->m_Rot;
            m_Color.w = m_pParent->m_Color.w;
            if (m_pParent->m_ModelFlag & MODEL_FADE) {
                m_ModelFlag |= MODEL_FADE;
            } else {
                m_ModelFlag &= ~MODEL_FADE;
            }
        }
    }
}

cVec *cEm3f::getLockOnPos() {
    cParts *pParts = getParts(0);
    if (pParts) {
        return pParts->m_pPos;
    }
    return m_pPos;
}

cGameObj *cEm3f::getParent() {
    return m_pParent;
}
