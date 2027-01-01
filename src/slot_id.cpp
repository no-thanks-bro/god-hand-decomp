#include <new>
#include "slot_id.h"
#include "cDvd.h"
#include "cIDManager.h"
#include "cSnd.h"
#include "memory.h"
#include "Sys.h"

SlotId::SlotId() {
}

void SlotId::initialize(eIdNo no) {
    char path[64];
    int i;
    IDManager->getLocalFileName(path, "idslot", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&m_pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (id == 0) {
        return;
    }
    Dvd.CheckWait(id);
    IDSys->pManager->setIDData((eIdData)ID_DATA_NO, m_pData);
    m_Id.initialize((eIdData)ID_DATA_NO, no);
    m_Id.restartAnim();
    for (i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    m_MessId.initialize((eIdData)ID_DATA_NO, (eIdNo)ID_MESS);
    m_MessId.restartAnim();
    for (i = 0; i < MESS_WORK_NUM; i++) {
        m_MessWork[i].Initialize(m_MessId.getIDWork(i));
    }
    if (Sys.m_RoomNo == 5) { /* both branches do the same */
        m_MessWork[MESS_WORK_TEXT].SetMessNo(MESS_TICKET);
    } else {
        m_MessWork[MESS_WORK_TEXT].SetMessNo(MESS_TICKET);
    }
    m_Work[WORK_CHIP].SetNumber(0);
    reset();
}

void SlotId::release() {
    m_MessId.release();
    m_Id.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_NO);
    if (m_pData) {
        cHeap::owner(m_pData)->free(m_pData);
    }
}

void SlotId::move() {
    int i;
    for (i = 0; i < MESS_WORK_NUM; i++) {
        m_MessWork[i].Main();
    }
    m_MessId.move();
    for (i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void SlotId::trans() {
    m_MessId.trans();
    m_Id.trans();
}

void SlotId::setDisp(int no, bool isDisp) {
    if (isDisp) {
        if (no == WORK_ALL) {
            for (int i = 0; i < WORK_NUM; i++) {
                m_Work[i].SetDisp(true);
            }
        } else {
            m_Work[no].SetDisp(true);
        }
    } else {
        if (no == WORK_ALL) {
            for (int i = 0; i < WORK_NUM; i++) {
                m_Work[i].SetDisp(false);
            }
        } else {
            m_Work[no].SetDisp(false);
        }
    }
}

void SlotId::setMessDisp(int no, bool isDisp) {
    if (isDisp) {
        if (no == MESS_WORK_NUM) {
            for (int i = 0; i < MESS_WORK_NUM; i++) {
                m_MessWork[i].SetDisp(true);
            }
        } else {
            m_MessWork[no].SetDisp(true);
        }
    } else {
        if (no == MESS_WORK_NUM) {
            for (int i = 0; i < MESS_WORK_NUM; i++) {
                m_MessWork[i].SetDisp(false);
            }
        } else {
            m_MessWork[no].SetDisp(false);
        }
    }
}

void SlotId::reset() {
    setDisp(WORK_ALL, false);
    setMessDisp(MESS_WORK_NUM, false);
    setDisp(WORK_CHIP, true);
    setDisp(WORK_BACK, true);
}

void SlotId::setLight(u8 type) {
    switch (type) {
    case LIGHT_OFF:
        m_Work[WORK_LIGHT].ResetColorAnim();
        setDisp(WORK_LIGHT, false);
        break;
    case LIGHT_ON: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x48;
        m_Work[WORK_LIGHT].SetColorAnimNormal(from, to, 2);
        setDisp(WORK_LIGHT, true);
        break;
    }
    case LIGHT_FADE: {
        COL to;
        to.r = to.g = to.b = 0x80;
        to.a = 0;
        m_Work[WORK_LIGHT].SetColorAnimNormal(to, 2);
        setDisp(WORK_LIGHT, true);
        break;
    }
    }
}

void SlotId::setBonusDisp(bool isDisp) {
    setDisp(WORK_BONUS, isDisp);
    setDisp(WORK_PAYOUT_777, isDisp);
    setDisp(WORK_PAYOUT_BAR, isDisp);
    setDisp(WORK_PAYOUT_BELZE, isDisp);
    setDisp(WORK_PAYOUT_SHANNON, isDisp);
    setDisp(WORK_PAYOUT_ELVIS, isDisp);
    setDisp(WORK_PAYOUT_ZAKO, isDisp);
}

void SlotId::setPayout777(int number) {
    m_Work[WORK_PAYOUT_777].SetNumber(number);
}

void SlotId::setPayoutBar(int number) {
    m_Work[WORK_PAYOUT_BAR].SetNumber(number);
}

void SlotId::setPayoutBelze(int number) {
    m_Work[WORK_PAYOUT_BELZE].SetNumber(number);
}

void SlotId::setPayoutShannon(int number) {
    m_Work[WORK_PAYOUT_SHANNON].SetNumber(number);
}

void SlotId::setPayoutElvis(int number) {
    m_Work[WORK_PAYOUT_ELVIS].SetNumber(number);
}

void SlotId::setPayoutZako(int number) {
    m_Work[WORK_PAYOUT_ZAKO].SetNumber(number);
}

void SlotId::setMess(int no, bool isDisp) {
    m_MessWork[MESS_WORK_TEXT].SetMessNo(no);
    setMessDisp(MESS_WORK_BACK, isDisp);
    setMessDisp(MESS_WORK_TEXT, isDisp);
}

SlotStick::SlotStick() {
    m_Flag = 0;
    setStep(STEP_INIT);
}

void SlotStick::initialize(objScroll *pObj) {
    init(pObj);
}

void SlotStick::move() {
    if (m_pObj == 0) {
        return;
    }
    switch (m_Step) {
    case STEP_INIT:
        m_Flag = 0;
        m_pObj->setRotSpeed(cVec(0.0f, 0.0f, 0.0f));
        setStep(STEP_WAIT);
        break;
    case STEP_WAIT:
        break;
    case STEP_DOWN:
        m_pObj->setRotSpeed(cVec(0.08726645f, 0.0f, 0.0f));
        m_Timer = FRAMES;
        setStep(STEP_DOWN_MOVE);
        Snd.SeCall(SE_BLK_2, SE_DOWN, (f32 *)m_pObj->m_pPos, 0, 0);
    case STEP_DOWN_MOVE:
        if (countDown()) {
            m_pObj->setRotSpeed(cVec(0.0f, 0.0f, 0.0f));
            m_pObj->m_Rot.x = 100.0f * (PI / 180.0f);
            bitOn(m_Flag, FLAG_DOWN);
            setStep(STEP_UP);
        }
        break;
    case STEP_UP:
        m_pObj->setRotSpeed(cVec(-0.08726645f, 0.0f, 0.0f));
        m_Timer = FRAMES;
        setStep(STEP_UP_MOVE);
    case STEP_UP_MOVE:
        if (countDown()) {
            m_pObj->setRotSpeed(cVec(0.0f, 0.0f, 0.0f));
            m_pObj->m_Rot.x = 0.0f;
            setStep(STEP_INIT);
        }
        break;
    }
}
