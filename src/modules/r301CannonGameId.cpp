#include <new>

#include "bit.h"
#include "cCamera.h"
#include "cDvd.h"
#include "cIDManager.h"
#include "cSnd.h"
#include "memory.h"
#include "r301CannonGameId.h"
#include "types.h"

r301CannonGameId::r301CannonGameId() : m_Flag(0) {
}

r301CannonGameId::~r301CannonGameId() {
}

int r301CannonGameId::Initialize() {
    char path[64];
    u32 *pData;

    IDManager->getLocalFileName(path, "idst3cannon", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (!id) {
        return 0;
    }
    Dvd.CheckWait(id);
    IDSys->pManager->setIDData((eIdData)ID_DATA_CANNON, pData);
    m_Id.initialize((eIdData)ID_DATA_CANNON, (eIdNo)0);
    m_Id.restartAnim();
    for (int i = 0; i < ID_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    m_Work[ID_HELP].SetMessNo(MESS_HELP);
    IDDisp(ID_NUM, false);
    m_Step = STEP_3;
    return 1;
}

void r301CannonGameId::Release() {
    m_Id.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_CANNON);
}

void r301CannonGameId::Move() {
    ExecCountDownAnim();
    for (int i = 0; i < ID_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void r301CannonGameId::Trans() {
    m_Id.trans();
}

void r301CannonGameId::IDDisp(eId no, bool isDisp) {
    if (no == ID_NUM) {
        for (int i = 0; i < ID_NUM; i++) {
            m_Work[i].SetDisp(isDisp);
        }
    } else {
        m_Work[no].SetDisp(isDisp);
    }
}

void r301CannonGameId::SetCountDownAnim(bool isStart) {
    if (isStart) {
        m_Step = STEP_3;
        bitOn(m_Flag, BIT_COUNT_DOWN);
    } else {
        m_Work[ID_GO].SetDisp(false);
        m_Work[ID_1].SetDisp(false);
        m_Work[ID_2].SetDisp(false);
        m_Work[ID_3].SetDisp(false);
        bitOff(m_Flag, BIT_COUNT_DOWN);
    }
}

void r301CannonGameId::ExecCountDownAnim() {
    if (!bitTest(m_Flag, BIT_COUNT_DOWN)) {
        return;
    }
    switch (m_Step) {
    case STEP_3: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x80;
        m_Work[ID_3].SetColorAnimNormal(from, to, 20);
        m_Work[ID_3].SetScaleAnimNormal(6.0f, 1.5f, 15);
        m_Work[ID_3].SetDisp(true);
        m_Timer = 30;
        m_Step++;
        break;
    }
    case STEP_2:
        if (m_Timer == 0) {
            m_Work[ID_3].SetDisp(false);
            COL from;
            COL to;
            from.r = from.g = from.b = 0x80;
            from.a = 0;
            to.r = to.g = to.b = 0x80;
            to.a = 0x80;
            m_Work[ID_2].SetColorAnimNormal(from, to, 20);
            m_Work[ID_2].SetScaleAnimNormal(6.0f, 1.5f, 15);
            m_Work[ID_2].SetDisp(true);
            m_Timer = 30;
            m_Step++;
        } else {
            if (m_Timer == 15) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_COUNT_DOWN, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_1:
        if (m_Timer == 0) {
            m_Work[ID_2].SetDisp(false);
            COL from;
            COL to;
            from.r = from.g = from.b = 0x80;
            from.a = 0;
            to.r = to.g = to.b = 0x80;
            to.a = 0x80;
            m_Work[ID_1].SetColorAnimNormal(from, to, 20);
            m_Work[ID_1].SetScaleAnimNormal(6.0f, 1.5f, 15);
            m_Work[ID_1].SetDisp(true);
            m_Timer = 30;
            m_Step++;
        } else {
            if (m_Timer == 15) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_COUNT_DOWN, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_GO:
        if (m_Timer == 0) {
            m_Work[ID_1].SetDisp(false);
            m_Work[ID_GO].SetDisp(true);
            m_Timer = 30;
            m_Step++;
        } else {
            if (m_Timer == 15) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_COUNT_DOWN, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_GO_OUT:
        if (m_Timer == 0) {
            COL from;
            COL to;
            from.r = from.g = from.b = 0x80;
            from.a = 0x80;
            to.r = to.g = to.b = 0x80;
            to.a = 0;
            m_Work[ID_GO].SetColorAnimNormal(from, to, 10);
            m_Timer = 10;
            m_Step++;
        } else {
            if (m_Timer == 20) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_COUNT_START, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_LAST:
        if (m_Timer == 0) {
            m_Work[ID_GO].SetDisp(false);
            bitOff(m_Flag, BIT_COUNT_DOWN);
            m_Step++;
        } else {
            m_Timer--;
        }
        break;
    case STEP_END:
        break;
    }
}

void r301CannonGameId::ExplanationDisp(bool isDisp) {
    m_Work[ID_HELP_BACK].SetDisp(isDisp);
    m_Work[ID_HELP].SetDisp(isDisp);
}
