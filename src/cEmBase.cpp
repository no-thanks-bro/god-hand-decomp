#include <new>
#include "cEmBase.h"
#include "cCamera.h"
#include "cCockpit.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cIDParam.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "libvu0.h"
#include "pl00.h"
#include "bit.h"
#include "manParts.h"
#include "Sys.h"

cEmBase::cEmBase() : field_0x610(0) {
    m_pClassName = "cEmBase";
    m_FadeFar = 600;
    field_0x610 = 0;
    field_0x62e = 0;
    m_HpBarAlpha = 0.0f;
}

cEmBase::~cEmBase() {
    g_DmgManage.releaseOf(this);
    g_CollSolidManage.ReleaseUnit(this);
}

int cEmBase::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    *m_pPos = pSet->m_Pos;
    m_PosOld = *m_pPos;
    m_Rot.y = pSet->m_AngY;
    m_pParent = pParent;
    m_RaderMark = 3;
    field_0x610 = 0;
    m_HpBarType = 0;
    m_IsBoss = 0;
    m_HpBarOff = 0;
    m_IsNoClipOut = 0;
    m_HpBarFlag = 0;
    m_LockOff = 0;
    m_HeatDamageType = 0;
    m_HpBarRate = 1.0f;
    m_HpBarAlpha = 1.0f;
    if (isIdInRange(m_Id, OBJ_ID_DEVIL, OBJ_ID_OM)) {
        m_pHpBar = &Cockpit->m_EmBar.m_DevilID;
    } else {
        m_pHpBar = &Cockpit->m_EmBar.m_NormalID;
    }
    m_pHpBar->restartAnim();
    m_TransFlag |= TRANS_LIGHT;
    m_MotionEffNo = -1;
    m_MotionEffErase = 2;
    m_SeqSpeedOld = 1.0f;
    return 1;
}

void cEmBase::addStun(int value) {
    m_Stun += value;
    if (m_Stun < 0) {
        m_Stun = 0;
    }
    if (m_Stun > STUN_MAX) {
        m_Stun = STUN_MAX;
    }
    if (value > 0) {
        m_StunTime = 90.0f;
    }
}

void cEmBase::decStun() {
    if (m_Stun > 0) {
        m_StunTime -= m_MotionSpeed;
        if (m_StunTime <= 0.0f) {
            m_Stun -= 30;
            m_StunTime = 90.0f;
        }
        if (m_Stun < 0) {
            m_Stun = 0;
        }
    }
}

void cEmBase::Trans_Extra() {
    KageDraw();
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (Sys.m_StopFlag2 & cSys::STOPFLAG2_HP_BAR) {
        return;
    }
    if (CoreSave.isBossBar()) {
        return;
    }
    if (m_IsBoss) {
        return;
    }
    if (m_HpBarOff) {
        return;
    }
    if (m_HpMax == 0) {
        return;
    }
    cVec pos;
    pos.x = getWorldTranslation().x;
    pos.y = getParts(MAN_HEAD)->getWorldTranslation().y;
    pos.z = getWorldTranslation().z;
    if ((m_HpBarFlag & HPBAR_POS_SET) == 0) {
        switch (m_EmKind) {
        case OBJ_ID_EM23:
            m_pHpBar = &Cockpit->m_EmBar.m_Em23ID;
            break;
        case OBJ_ID_EM09:
            m_pHpBar = &Cockpit->m_EmBar.m_Em09ID;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            m_pHpBar = &Cockpit->m_EmBar.m_ID;
            break;
        }
        m_pHpBar->restartAnim();
        m_HpBarPos = pos;
        m_HpBarFlag |= HPBAR_POS_SET;
    }
    f32 dist = capVu0Length(pos - m_HpBarPos);
    if (isFlagClear(m_HpBarFlag, HPBAR_FOLLOW) && dist > 0.1f) {
        m_HpBarFlag |= HPBAR_FOLLOW;
    }
    if (m_HpBarFlag & HPBAR_FOLLOW) {
        m_HpBarPos = m_HpBarPos + (pos - m_HpBarPos) * 0.3f;
        if (dist < 0.0001f) {
            m_HpBarFlag &= ~HPBAR_FOLLOW;
        }
    }
    if (m_HpBarType) {
        drawHpBar2(m_HpBarPos);
    } else {
        drawHpBar(m_HpBarPos);
    }
}

void cEmBase::drawHpBar(cVec pos) {
    cIDWork *pWork[3];
    cPlBase *pPl = Getplayer();
    cVec camDir = pCamWork->m_Target - pCamWork->m_Pos;
    sceVu0Normalize(camDir, camDir);
    cVec dir = *m_pPos - pPl->getWorldTranslation();
    f32 dist = capVu0Length(dir);
    sceVu0Normalize(dir, dir);
    f32 dot = camDir.x * dir.x + camDir.y * dir.y + camDir.z * dir.z;
    m_pHpBar->setOffset(cVec(-0.3f, 0.2f, 0.0f));
    if (m_HpBarFlag & HPBAR_FADE) {
        if (m_HpBarAlpha >= 0.0001f) {
            m_HpBarAlpha *= 0.8f;
        } else {
            m_HpBarAlpha = 0.0f;
        }
    }
    if (m_HpBarRate > 0.001f && dist < 10.0f && dot > -0.7f) {
        pWork[0] = m_pHpBar->getIDWork(0);
        pWork[1] = m_pHpBar->getIDWork(1);
        pWork[2] = m_pHpBar->getIDWork(2);
        u32 color = 0x80808080;
        pWork[0]->m_ScaleX = 1.0f;
        pWork[0]->m_ScaleY = 1.0f;
        if (dot < 0.0f && dot > -0.7f) {
            f32 rate = (dot + 0.7f) / 0.7f;
            color = (color & 0xFFFFFF) | ((int)(rate * 128.0f * m_HpBarAlpha) << 24);
            pWork[0]->m_ScaleX = rate;
        } else if (dist > 4.0f) {
            f32 rate = (10.0f - dist) / 6.0f;
            color = (color & 0xFFFFFF) | ((int)(rate * 128.0f * m_HpBarAlpha) << 24);
        } else {
            color = (color & 0xFFFFFF) | ((int)(m_HpBarAlpha * 128.0f) << 24);
        }
        pWork[0]->m_Color.rgba = color;
        f32 hpRate = (f32)m_Hp / (f32)m_HpMax;
        pWork[1]->m_ScaleX = hpRate;
        pWork[2]->m_ScaleX = m_HpBarRate;
        m_HpBarRate -= (m_HpBarRate - hpRate) * 0.07f;
        m_pHpBar->setOtNo(m_OtNo);
        if (m_EmKind == OBJ_ID_EM09) {
            m_pHpBar->m_Scale = 0.00724635f;
            m_pHpBar->setOffset(cVec(-0.35f, 0.2f, 0.0f));
        } else {
            m_pHpBar->m_Scale = 0.00724635f;
            m_pHpBar->setOffset(cVec(-0.3f, 0.2f, 0.0f));
        }
        m_pHpBar->setWorldPos(pos);
        m_pHpBar->move();
        m_pHpBar->trans();
    }
}

void cEmBase::drawHpBar2(cVec pos) {
    cIDWork *pWork[4];
    cPlBase *pPl = Getplayer();
    cVec camDir = pCamWork->m_Target - pCamWork->m_Pos;
    sceVu0Normalize(camDir, camDir);
    cVec dir = *m_pPos - pPl->getWorldTranslation();
    f32 dist = capVu0Length(dir);
    sceVu0Normalize(dir, dir);
    f32 dot = camDir.x * dir.x + camDir.y * dir.y + camDir.z * dir.z;
    if (m_HpBarFlag & HPBAR_FADE) {
        if (m_HpBarAlpha >= 0.0001f) {
            m_HpBarAlpha *= 0.8f;
        } else {
            m_HpBarAlpha = 0.0f;
        }
    }
    if (dist < 10.0f && dot > -0.7f) {
        pWork[0] = m_pHpBar->getIDWork(0);
        pWork[1] = m_pHpBar->getIDWork(1);
        pWork[2] = m_pHpBar->getIDWork(2);
        pWork[3] = m_pHpBar->getIDWork(3);
        u32 color = 0x80808080;
        u32 oldColor = 0x808080;
        pWork[0]->m_ScaleX = 1.0f;
        pWork[0]->m_ScaleY = 1.0f;
        if (dot < 0.0f && dot > -0.7f) {
            f32 rate = (dot + 0.7f) / 0.7f;
            color = (color & 0xFFFFFF) | ((int)(rate * 128.0f * m_HpBarAlpha) << 24);
            pWork[0]->m_ScaleX = rate;
        } else if (dist > 4.0f) {
            f32 rate = (10.0f - dist) / 6.0f;
            color = (color & 0xFFFFFF) | ((int)(rate * 128.0f * m_HpBarAlpha) << 24);
        } else {
            color = (color & 0xFFFFFF) | ((int)(m_HpBarAlpha * 128.0f) << 24);
        }
        pWork[0]->m_Color.rgba = color;
        f32 hpRate = (f32)m_Hp / (f32)m_HpMax;
        m_HpBarOldAlpha *= 0.7f;
        if (m_HpBarHp != (f32)m_Hp) {
            m_HpBarOldAlpha = 1.0f;
            m_HpBarOldRate = m_HpBarRate;
            m_HpBarHp = m_Hp;
        } else if (m_HpBarOldAlpha < 0.001f) {
            m_HpBarHp = m_Hp;
            m_HpBarOldAlpha = 0.0f;
        }
        pWork[2]->m_ScaleX = hpRate;
        pWork[1]->m_ScaleX = hpRate;
        pWork[3]->m_ScaleX = m_HpBarOldRate;
        oldColor = (oldColor & 0xFFFFFF) | ((int)(m_HpBarOldAlpha * 128.0f) << 24);
        pWork[2]->m_Color.rgba = oldColor;
        pWork[3]->m_Color.rgba = oldColor;
        m_HpBarRate -= (m_HpBarRate - hpRate) * 0.07f;
        m_pHpBar->setOtNo(m_OtNo);
        switch (m_EmKind) {
        case OBJ_ID_EM23:
            m_pHpBar->m_Scale = 0.0096956f;
            m_pHpBar->setOffset(cVec(0.6f, 0.55f, 0.0f));
            break;
        case OBJ_ID_EM09:
            m_pHpBar->m_Scale = 0.0144927f;
            m_pHpBar->setOffset(cVec(-0.3f, -0.3f, 0.0f));
            break;
        default:
            m_pHpBar->m_Scale = 0.0144927f;
            m_pHpBar->setOffset(cVec(-0.3f, 0.2f, 0.0f));
            break;
        }
        m_pHpBar->setWorldPos(pos);
        m_pHpBar->move();
        m_pHpBar->trans();
    }
}

void cEmBase::setDeadFlag() {
    u32 no = m_DeadFlagNo;
    if (no != DEAD_FLAG_NONE) {
        g_RoomSave.setEmDeadFlag(no);
    }
}

bool cEmBase::checkDeadFlag() {
    u32 no = m_DeadFlagNo;
    if (no == DEAD_FLAG_NONE) {
        return false;
    }
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave != 0) {
        return pSave->m_Dead == 1;
    }
    return true;
}

int cEmBase::decHp(int damage, cObjBase *pFrom, int stageRate, int noHeat) {
    f32 rate = 1.0f;
    cPlBase *pPl = Getplayer();
    if (stageRate) {
        switch (Sys.m_Stage) {
        case 1:
            break;
        case 2:
            rate *= 1.3f;
            break;
        case 3:
            rate *= 1.6f;
            break;
        case 4:
            rate *= 2.0f;
            break;
        case 5:
            rate *= 2.3f;
            break;
        case 6:
            rate *= 2.6f;
            break;
        case 7:
            rate *= 3.0f;
            break;
        case 8:
            rate *= 3.3f;
            break;
        }
    }
    if (pFrom != 0 && pFrom->m_Id == OBJ_ID_PL) {
        if (((pl00 *)pPl)->isPowerUp()) {
            rate *= 1.5f;
        }
        if (!noHeat && g_HeatSys.m_HeatMode) {
            switch (m_HeatDamageType) {
            case 0:
            default:
                rate *= 2.0f;
                break;
            case 1:
                rate *= 1.5f;
                break;
            }
        }
    }
    int value = (int)((f32)damage * rate + 0.5f);
    if (value > 32000) {
        value = 32000;
    }
    m_Hp -= value;
    if (m_Hp <= 0) {
        m_Hp = 0;
    }
    if (m_EmKind == OBJ_ID_EM1F && m_IsBoss == 0) {
        cEm00 *pEm = g_EmManage.m_pEm1f;
        if (pEm != 0) {
            pEm->m_Hp -= value / 2;
            if (pEm->m_Hp < 2) {
                pEm->m_Hp = 1;
            }
        }
    }
    if (m_EmKind == OBJ_ID_EM3B) {
        m_Hp = m_HpMax;
    }
    return m_Hp;
}
