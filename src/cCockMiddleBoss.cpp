#include <new>
#include "cCockMiddleBoss.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cEmBase.h"
#include "cOmBase.h"
#include "memory.h"
#include "Sys.h"

void cCockMiddleBoss::systemInit() {
    m_pIDData = NULL;
    for (u16 i = 0; i < BAR_NUM; i++) {
        m_pEm[i] = NULL;
    }
    m_EmNum = 0;
}

void cCockMiddleBoss::roomInit() {
    if (!m_pIDData) {
        char path[64];
        IDManager->getLocalFileName(path, "idmiddlebossstage1", -1);
        m_DvdId = Dvd.ReadAlloc(path, &m_pIDData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
        Dvd.CheckWait(m_DvdId);
        IDSys->pManager->setIDData(ID_DATA_MIDDLE_BOSS, (unsigned int *)m_pIDData);
        m_ID.initialize(ID_DATA_MIDDLE_BOSS, ID_NO_NONE);
        m_ID.resetAnim();
        m_ID.getIDWork(WORK_ROOT)->m_X = -100.0f;
        m_Flag = 0;
        for (u16 i = 0; i < BAR_NUM; i++) {
            m_BarID[i].initialize(ID_DATA_MIDDLE_BOSS, ID_NO_MIDDLE_BOSS_BAR);
            m_BarID[i].resetAnim();
            m_Alpha[i] = 1.0f;
            m_DamageRate[i] = 1.0f;
            m_Rate[i] = 1.0f;
            m_DamageWait[i] = 0;
            m_pFaceTex[i] = NULL;
            m_BarFlag[i] = 0;
            m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Y = m_ID.getIDWork(WORK_ROOT)->m_Y;
        }
    }
    m_Flag = FLAG_SHOW;
}

void cCockMiddleBoss::roomExit() {
    for (s16 i = BAR_NUM - 1; i >= 0; i--) {
        m_pEm[i] = NULL;
        m_Alpha[i] = 1.0f;
        m_BarFlag[i] = 0;
    }
    m_pIDData = NULL;
    m_EmNum = 0;
    m_ChangeWait = 0;
}

void cCockMiddleBoss::setObj(cObj *pObj) {
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT) {
        return;
    }
    if (pObj->m_ObjFlag & cObj::OBJ_NO_HP_BAR) {
        return;
    }
    for (u8 i = m_EmNum; i < BAR_NUM; i++) {
        m_pEm[i] = (cEmBase *)pObj;
        m_pDispID[i] = &m_BarID[i];
        m_BarFlag[i] = 0;
        m_EmNum++;
        break;
    }
}

static inline int flagCk(const int &flag, int bit) { return flag & bit; }
static inline void flagOn(int &flag, int bit) { flag |= bit; }

void cCockMiddleBoss::move() {
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    removeDead();
    if (!m_pIDData) {
        return;
    }
    f32 step = 36.0f / m_EmNum;
    if (step > 14.0f) {
        step = 14.0f;
    }
    for (u16 i = 0; i < m_EmNum; i++) {
        if (!m_pEm[i] || m_pEm[i]->m_HpMax == 0 || flagCk(m_BarFlag[i], BAR_FLAG_END)) {
            continue;
        }
        if (!flagCk(m_BarFlag[i], BAR_FLAG_START)) {
            switch (m_pEm[i]->m_EmKind) {
            case OBJ_ID_EM0B:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 4);
                m_BarTex[i].u0 = 0.405f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.4305f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM08:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 5);
                m_BarTex[i].u0 = 0.51f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.5445f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM1C:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 6);
                m_BarTex[i].u0 = 0.635f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.6715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM15:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 3);
                m_BarTex[i].u0 = 0.28f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.3005f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM75:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 13);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM76:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 21);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM78:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 12);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM79:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 24);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM70:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 8);
                m_BarTex[i].u0 = 0.772f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.8085f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM71:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 10);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM72:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 9);
                m_BarTex[i].u0 = 0.53f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.5485f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM73:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 11);
                m_BarTex[i].u0 = 0.04f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.0585f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM74:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 7);
                m_BarTex[i].u0 = 0.655f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.6735f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM17:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 17);
                m_BarTex[i].u0 = 0.772f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.8085f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM13:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 16);
                m_BarTex[i].u0 = 0.635f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.6715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM0E:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 15);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM09:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 18);
                m_BarTex[i].u0 = 0.51f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.5445f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM1F:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 19);
                m_BarTex[i].u0 = 0.28f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.3005f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM11:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 20);
                m_BarTex[i].u0 = 0.405f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.4305f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM44:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 23);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM4F:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 25);
                m_BarTex[i].u0 = 0.655f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.6735f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            default:
                if (m_pEm[i]->m_Id == OBJ_ID_OM59) {
                    m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 22);
                    m_BarTex[i].u0 = 0.28f;
                    m_BarTex[i].v0 = 0.758f;
                    m_BarTex[i].u1 = 0.3005f;
                    m_BarTex[i].v1 = 0.8125f;
                    break;
                }
            case OBJ_ID_EM14:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 2);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            }
            m_Rate[i] = (f32)m_pEm[i]->m_Hp / (f32)m_pEm[i]->m_HpMax;
            if (i == 0) {
                m_BarID[0].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x80;
            } else {
                m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x20;
            }
            m_Pos[i].y = m_ID.getIDWork(WORK_ROOT)->m_Y;
            flagOn(m_BarFlag[i], BAR_FLAG_START);
        }
        cIDWork *pWork[BAR_WORK_NUM];
        pWork[BAR_WORK_ROOT] = m_BarID[i].getIDWork(BAR_WORK_ROOT);
        pWork[BAR_WORK_RATE] = m_BarID[i].getIDWork(BAR_WORK_RATE);
        pWork[BAR_WORK_DAMAGE] = m_BarID[i].getIDWork(BAR_WORK_DAMAGE);
        pWork[BAR_WORK_RATE]->m_V0 = m_BarTex[i].v0;
        pWork[BAR_WORK_RATE]->m_U0 = m_BarTex[i].u0;
        pWork[BAR_WORK_RATE]->m_V1 = m_BarTex[i].v1;
        pWork[BAR_WORK_RATE]->m_U1 = m_BarTex[i].u1;
        if (flagCk(m_BarFlag[i], BAR_FLAG_END)) {
            if (m_Alpha[i] >= 0.0001f) {
                m_Alpha[i] *= 0.8f;
            } else {
                m_Alpha[i] = 0.0f;
            }
        }
        f32 rate = (f32)m_pEm[i]->m_Hp / (f32)m_pEm[i]->m_HpMax;
        if (m_Rate[i] != rate) {
            m_DamageWait[i] = DAMAGE_WAIT;
            if (m_pDispID[0] != &m_BarID[i]) {
                setFront(i, 0);
            }
        }
        if (m_pDispID[0] == &m_BarID[i]) {
            m_ID.getIDWork(WORK_FACE)->m_pTex = m_pFaceTex[i];
        }
        pWork[BAR_WORK_RATE]->m_ScaleX = rate;
        pWork[BAR_WORK_DAMAGE]->m_ScaleX = m_DamageRate[i];
        if (m_DamageWait[i] == 0) {
            m_DamageRate[i] -= (m_DamageRate[i] - rate) * 0.07f;
        } else {
            m_DamageWait[i]--;
        }
        m_Rate[i] = rate;
        m_Pos[i].y += (m_ID.getIDWork(WORK_ROOT)->m_pParam->m_Y + step * i + 14.0f - m_Pos[i].y) * 0.5f;
        pWork[BAR_WORK_ROOT]->m_X = i * 6.0f + 75.0f;
        pWork[BAR_WORK_ROOT]->m_Y = m_Pos[i].y;
        if (!(m_Flag & FLAG_SHOW)) {
            m_Pos[i].y = -100.0f;
        }
        m_BarID[i].move();
    }
    m_ID.getIDWork(WORK_NAME)->show();
    m_EndX = m_ID.getIDWork(WORK_ROOT)->m_pParam->m_X;
    m_EndY = m_ID.getIDWork(WORK_ROOT)->m_pParam->m_Y;
    if (m_pEm[0]) {
        switch (m_pEm[0]->m_EmKind) {
        case OBJ_ID_EM08:
        case OBJ_ID_EM09:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM11:
        case OBJ_ID_EM13:
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM17:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1F:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
        case OBJ_ID_EM78:
            break;
        default:
            if (m_pEm[0]->m_Id == OBJ_ID_OM59) {
                m_ID.getIDWork(WORK_NAME)->hide();
                m_EndX -= 10.0f;
                m_EndY -= 10.0f;
            }
            break;
        }
    }
    if (m_EmNum) {
        m_ID.getIDWork(WORK_ROOT)->m_X += 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_X >= m_EndX) {
            m_ID.getIDWork(WORK_ROOT)->m_X = m_EndX;
        }
        m_ID.getIDWork(WORK_ROOT)->m_Y += 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_Y >= m_EndY) {
            m_ID.getIDWork(WORK_ROOT)->m_Y = m_EndY;
        }
    } else {
        m_ID.getIDWork(WORK_ROOT)->m_X -= 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_X <= -100.0f) {
            m_ID.getIDWork(WORK_ROOT)->m_X = -100.0f;
        }
        m_ID.getIDWork(WORK_ROOT)->m_Y -= 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_Y <= m_EndY) {
            m_ID.getIDWork(WORK_ROOT)->m_Y = m_EndY;
        }
    }
    if (!(m_Flag & FLAG_SHOW)) {
        m_ID.getIDWork(WORK_ROOT)->m_X = -100.0f;
    }
    m_ChangeWait--;
    if (m_ChangeWait < 0) {
        m_ChangeWait = 0;
    }
    m_ID.move();
}

void cCockMiddleBoss::trans() {
    if (!m_pIDData) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (Sys.m_Flag58c[0] & 0x80000000) {
        return;
    }
    if (!(m_Flag & FLAG_SHOW)) {
        return;
    }
    if (CoreSave.isBossBar()) {
        return;
    }
    for (u16 i = 0; i < m_EmNum; i++) {
        if (!m_pDispID[i]) {
            break;
        }
        m_pDispID[i]->trans();
    }
    m_ID.trans();
}

void cCockMiddleBoss::setFront(int no, int force) {
    if (m_ChangeWait && !force) {
        return;
    }
    m_ChangeWait += CHANGE_WAIT;
    int num = 1;
    m_pDispID[0] = &m_BarID[no];
    m_pDispID[0]->getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x80;
    for (int i = no - 1; i >= 0; i--) {
        m_pDispID[num++] = &m_BarID[i];
        m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x20;
    }
    for (int i = no + 1; i < m_EmNum; i++) {
        m_pDispID[num++] = &m_BarID[i];
        m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x20;
    }
}

static inline int getEmId(const cEmBase *pEm) { return pEm->m_Id; } /* GUESS: the name */

void cCockMiddleBoss::removeDead() {
    for (u16 i = 0; i < m_EmNum; i++) {
        int isDead;
        if (getEmId(m_pEm[i]) >= 0x200 && getEmId(m_pEm[i]) < 0x300) {
            if (m_pEm[i]->checkDeadFlag() || isFlag(Sys.m_Flag5e4[0], cSys::MASK5E4_EVENT)) {
                isDead = 1;
            } else {
                continue;
            }
        } else {
            if (bitTest(((cOmBase *)m_pEm[i])->m_OmStat, cOmBase::OM_STAT_NO_BREAK) == true || isFlag(Sys.m_Flag5e4[0], cSys::MASK5E4_EVENT)) {
                isDead = 1;
            } else {
                continue;
            }
        }
        if (isDead == 1) {
            m_BarID[i].resetAnim();
            m_pEm[i] = NULL;
            m_Alpha[i] = 1.0f;
            m_DamageRate[i] = 1.0f;
            m_Rate[i] = 1.0f;
            m_DamageWait[i] = 0;
            m_pFaceTex[i] = NULL;
            m_BarFlag[i] = 0;
            for (u16 j = i; j < m_EmNum; j++) {
                if (j != m_EmNum - 1) {
                    m_pEm[j] = m_pEm[j + 1];
                    m_Alpha[j] = m_Alpha[j + 1];
                    m_DamageRate[j] = m_DamageRate[j + 1];
                    m_Rate[j] = m_Rate[j + 1];
                    m_DamageWait[j] = m_DamageWait[j + 1];
                    m_pFaceTex[j] = m_pFaceTex[j + 1];
                    m_BarTex[j] = m_BarTex[j + 1];
                    m_BarFlag[j] = m_BarFlag[j + 1];
                    m_Pos[j] = m_Pos[j + 1];
                } else {
                    setFront(0, 1);
                }
            }
            m_EmNum--;
            i--;
        }
    }
}
