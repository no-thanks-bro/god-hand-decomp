#include <new>
#include "cOm53.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cSnd.h"

static void (cOm53::*R0_func[])() = {
    &cOm53::R0_wait,
    &cOm53::R0_die
};

cOm53::cOm53() {
    for (u32 i = 0; i < EM_MAX; i++) {
        m_EmNo[i] = EM_NONE;
    }
    m_OffNo = 0;
    m_OnNo = 0;
    m_EmNum = 0;
    m_OffNum = 0;
    m_IsRise = 0;
}

cOm53::~cOm53() {
}

int cOm53::Initialize() {
    cOmBase::Initialize();
    bitOn(m_GameObjFlag, GAMEOBJ_CLIP_0);
    setRiseWaitTime(450);
    setDownPos(0.0f);
    m_DoorStep = DOOR_CLOSED;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    return 1;
}

void cOm53::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOm53::R0_wait() {
    OM_FUNC R1_func[] = {
        (OM_FUNC)&cOm53::R1_stay,
        (OM_FUNC)&cOm53::R1_ride
    };

    (this->*R1_func[m_Rno1])();
}

void cOm53::R1_stay() {
    if (m_OffNum) {
        m_Rno1 = R1_RIDE;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm53::R1_ride() {
    switch (m_Rno2) {
    case RIDE_INIT:
        m_UpPos = m_pPos->y;
        bitOff(m_GameObjFlag, GAMEOBJ_CLIP_0);
        if (m_DownPos == 0.0f) {
            cVec to = *m_pPos;
            cVec hit;
            to.y -= 50.0f;
            m_GroundY = to.y;
            if (ChkLine(*m_pPos, to, &hit, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
                m_GroundY = hit.y;
            }
            m_DownPos = m_GroundY + 2.0f;
        }
        m_Rno2 = RIDE_DOWN;
        m_Rno3 = 0;
    case RIDE_DOWN:
        m_pPos->y -= 0.5f;
        if (m_pPos->y <= m_DownPos) {
            m_Rno2 = RIDE_GET_OFF;
            m_Rno3 = 0;
        }
        break;
    case RIDE_GET_OFF:
        moveEmOff();
        m_WaitTimer = m_RiseWaitTime;
        m_DoorStep++;
        m_Rno2 = RIDE_WAIT;
        m_Rno3 = 0;
        break;
    case RIDE_WAIT:
        if (m_WaitTimer <= 0 || m_IsRise == 1) {
            m_IsRise = 0;
            m_Rno2 = RIDE_UP;
            m_Rno3 = 0;
        }
        m_WaitTimer--;
        break;
    case RIDE_UP:
        m_pPos->y += 0.1f;
        if (m_pPos->y >= m_UpPos) {
            bitOn(m_GameObjFlag, GAMEOBJ_CLIP_0);
            m_Rno1 = R1_STAY;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }

    cParts *pDoor1 = getParts(PARTS_DOOR_1);
    cParts *pDoor2 = getParts(PARTS_DOOR_2);
    cParts *pDoor3 = getParts(PARTS_DOOR_3);
    cParts *pDoor4 = getParts(PARTS_DOOR_4);
    if (pDoor1 && pDoor2 && pDoor3 && pDoor4) {
        switch (m_DoorStep) {
        case DOOR_CLOSED:
            break;
        case DOOR_OPEN:
            pDoor1->m_Rot.x += g_EmManage.GetSpeedRate() * RAD(10.0f);
            pDoor2->m_Rot.z += g_EmManage.GetSpeedRate() * RAD(10.0f);
            pDoor3->m_Rot.x -= g_EmManage.GetSpeedRate() * RAD(10.0f);
            pDoor4->m_Rot.z -= g_EmManage.GetSpeedRate() * RAD(10.0f);
            if (pDoor1->m_Rot.x >= RAD(170.0f)) {
                pDoor1->m_Rot.x = RAD(170.0f);
                pDoor2->m_Rot.z = RAD(170.0f);
                pDoor3->m_Rot.x = -RAD(170.0f);
                pDoor4->m_Rot.z = -RAD(170.0f);
                m_DoorTimer = 60;
                m_DoorStep++;
            }
            break;
        case DOOR_WAIT:
            if (--m_DoorTimer <= 0) {
                m_DoorStep++;
            }
            break;
        case DOOR_CLOSE:
            pDoor1->m_Rot.x -= g_EmManage.GetSpeedRate() * RAD(5.0f);
            pDoor2->m_Rot.z -= g_EmManage.GetSpeedRate() * RAD(5.0f);
            pDoor3->m_Rot.x += g_EmManage.GetSpeedRate() * RAD(5.0f);
            pDoor4->m_Rot.z += g_EmManage.GetSpeedRate() * RAD(5.0f);
            if (pDoor1->m_Rot.x <= 0.0f) {
                pDoor1->m_Rot.x = 0.0f;
                pDoor2->m_Rot.z = 0.0f;
                pDoor3->m_Rot.x = 0.0f;
                pDoor4->m_Rot.z = 0.0f;
                m_DoorStep = DOOR_CLOSED;
            }
            break;
        }
    }
}

void cOm53::R0_die() {
    dieCommon();
}

int cOm53::setGetOnEm(u32 no) {
    for (u32 i = 0; i < EM_MAX; i++) {
        u32 pos = m_OnNo + i;
        if (pos >= EM_MAX) {
            pos = 0;
        }
        if (m_EmNo[pos] == EM_NONE) {
            m_EmNo[pos] = no;
            m_EmNum++;
            return 1;
        }
    }
    return 0;
}

int cOm53::setGetOffEm(u32 num) {
    if (m_EmNum == 0) {
        return 0;
    }
    if (num == 0) {
        return 0;
    }
    m_OffNum += num;
    return 1;
}

int cOm53::moveEmOff() {
    if (m_EmNum == 0) {
        return 0;
    }
    if (m_OffNum == 0) {
        return 0;
    }
    Snd.SeCall(SE_BLK_ROOM, 51, -1, -1, 0, 0);
    int start = m_OffNo;
    int num = m_OffNum;
    u32 no = start;
    while (m_OffNum) {
        if (m_EmNo[no] != EM_NONE) {
            cEmWrap em(m_EmNo[no]);
            g_EmSet.setEm(em.getNo());
            em.setPos(*m_pPos);
            em.StartAction();
            cVec pos = *m_pPos;
            pos.y = m_GroundY;
            em.SetKeepPos(pos);
            em.setMutekiTimer(30.0f);
            g_EmSet.updateSetDataPos(m_EmNo[no], pos);
            g_EmSet.updateSetDataAppPattern(m_EmNo[no], 0);
            m_EmNo[no] = EM_NONE;
            m_OffNo = no;
            m_OffNum--;
            m_EmNum--;
            if (m_EmNum == 0) {
                break;
            }
        }
        if (++no >= EM_MAX) {
            no = 0;
        }
        if (start == no) {
            break;
        }
    }
    return num - m_OffNum;
}

void cOm53::setRiseWaitTime(u32 time) {
    m_RiseWaitTime = time;
}

void cOm53::setDownPos(f32 pos) {
    m_DownPos = pos;
}
