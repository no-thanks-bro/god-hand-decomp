#include <new>

#include "PetitDevilId.h"
#include "bit.h"
#include "cCamera.h"
#include "cDvd.h"
#include "cIDManager.h"
#include "cSnd.h"
#include "memory.h"
#include "types.h"

PetitDevilId::PetitDevilId() : m_Flag(0) {
}

PetitDevilId::~PetitDevilId() {
}

int PetitDevilId::Initialize() {
    char path[64];
    u32 *pData;

    IDManager->getLocalFileName(path, "idpetitdevil", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (!id) {
        return 0;
    }
    Dvd.CheckWait(id);
    IDSys->pManager->setIDData((eIdData)ID_DATA_PETIT_DEVIL, pData);
    m_Id1.initialize((eIdData)ID_DATA_PETIT_DEVIL, (eIdNo)0);
    m_Id1.restartAnim();
    for (int i = 0; i < ID1_NUM; i++) {
        m_Work1[i].Initialize(m_Id1.getIDWork(i));
    }
    Disp(ID1_NUM, false);
    m_Id1.setPackedMessData((eIdData)ID_DATA_PETIT_DEVIL, (eIdNo)2);
    m_Id2.initialize((eIdData)ID_DATA_PETIT_DEVIL, (eIdNo)1);
    m_Id2.restartAnim();
    for (int i = 0; i < ID2_NUM; i++) {
        m_Work2[i].Initialize(m_Id2.getIDWork(i));
    }
    Disp(ID2_NUM, false);
    return 1;
}

void PetitDevilId::Move() {
    for (int i = 0; i < ID1_NUM; i++) {
        m_Work1[i].Main();
    }
    m_Id1.move();
    ExecFight();
    ExecYouWin();
    ExecTimeUp();
    for (int i = 0; i < ID2_NUM; i++) {
        m_Work2[i].Main();
    }
    m_Id2.move();
}

void PetitDevilId::Trans() {
    m_Id1.trans();
    m_Id2.trans();
}

void PetitDevilId::Disp(eId1 no, bool isDisp) {
    if (isDisp) {
        if (no == ID1_NUM) {
            for (int i = 0; i < ID1_NUM; i++) {
                m_Work1[i].SetDisp(true);
            }
        } else {
            m_Work1[no].SetDisp(true);
        }
    } else {
        if (no == ID1_NUM) {
            for (int i = 0; i < ID1_NUM; i++) {
                m_Work1[i].SetDisp(false);
            }
        } else {
            m_Work1[no].SetDisp(false);
        }
    }
}

void PetitDevilId::Disp(eId2 no, bool isDisp) {
    if (isDisp) {
        if (no == ID2_NUM) {
            for (int i = 0; i < ID2_NUM; i++) {
                m_Work2[i].SetDisp(true);
            }
        } else {
            m_Work2[no].SetDisp(true);
        }
    } else {
        if (no == ID2_NUM) {
            for (int i = 0; i < ID2_NUM; i++) {
                m_Work2[i].SetDisp(false);
            }
        } else {
            m_Work2[no].SetDisp(false);
        }
    }
}

void PetitDevilId::SetWinCondition(bool isDisp, u8 no) {
    if (no < WIN_CONDITION_NUM) {
        int mess[WIN_CONDITION_NUM] = { 0x2001, 0x2002 };
        m_Work1[ID1_RULE_TITLE].SetMessNo(MESS_RULE_TITLE);
        m_Work1[ID1_RULE].SetMessNo(mess[no]);
        m_Work1[ID1_BOARD].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 1].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 2].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 3].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 4].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 5].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 6].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 7].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 8].SetDisp(isDisp);
        m_Work1[ID1_BOARD + 9].SetDisp(isDisp);
        Disp(ID1_RULE_TITLE, isDisp);
        Disp(ID1_RULE, isDisp);
    }
}

void PetitDevilId::SetFade(bool isDisp, COL from, COL to, u16 frames) {
    if (!isDisp) {
        Disp(ID1_FADE, false);
    } else {
        m_Work1[ID1_FADE].SetColorAnimNormal(from, to, frames);
        Disp(ID1_FADE, true);
    }
}

void PetitDevilId::SetTime(bool isDisp, f32 frames, bool isWarning) {
    f32 rest = frames;
    if (frames < 0.0f) {
        rest = 0.0f;
    }
    int minute = (int)(rest / 1800.0f);
    rest -= minute * 1800.0f;
    int second = (int)(rest / 30.0f);
    rest -= second * 30.0f;
    int hundredth = (int)(rest / 30.0f * 100.0f);
    m_Work2[ID2_TIME_MINUTE].SetNumber(minute);
    m_Work2[ID2_TIME_SECOND].SetNumber(second);
    m_Work2[ID2_TIME_HUNDREDTH].SetNumber(hundredth);
    if (isWarning && frames <= 300.0f) {
        COL red;
        red.r = 0x8A;
        red.g = 0x26;
        red.b = 0x41;
        red.a = 0x80;
        m_Work2[ID2_TIME].SetColorAnimNormal(red, 1);
        m_Work2[ID2_TIME_MINUTE].SetColorAnimNormal(red, 1);
        m_Work2[ID2_TIME_SECOND].SetColorAnimNormal(red, 1);
        m_Work2[ID2_TIME_HUNDREDTH].SetColorAnimNormal(red, 1);
        m_Work2[ID2_TIME_MARK].SetColorAnimNormal(red, 1);
    }
    Disp(ID2_TIME, isDisp);
    Disp(ID2_TIME_MINUTE, isDisp);
    Disp(ID2_TIME_SECOND, isDisp);
    Disp(ID2_TIME_HUNDREDTH, isDisp);
    Disp(ID2_TIME_MARK, isDisp);
}

void PetitDevilId::SetFight() {
    Disp(ID2_FIGHT, false);
    Disp(ID2_FIGHT_LIGHT, false);
    Disp(ID2_0, false);
    Disp(ID2_1, false);
    m_FightStep = FIGHT_IN;
    m_FightTimer = 0;
    bitOn(m_Flag, BIT_FIGHT);
}

void PetitDevilId::ExecFight() {
    if (bitTest(m_Flag, BIT_FIGHT)) {
        switch (m_FightStep) {
        case FIGHT_IN: {
            COL from;
            COL to;
            m_FightTimer = 15;
            from.r = 0x80;
            from.g = 0x80;
            from.b = 0x80;
            from.a = 0;
            to.r = 0x80;
            to.g = 0x80;
            to.b = 0x80;
            to.a = 0x80;
            m_Work2[ID2_FIGHT].SetColorAnimNormal(from, to, m_FightTimer);
            Disp(ID2_FIGHT, true);
            from.r = 0x80;
            from.g = 0x80;
            from.b = 0x80;
            from.a = 0;
            to.r = 0xD0;
            to.g = 0xD0;
            to.b = 0xD0;
            to.a = 0x80;
            m_Work2[ID2_FIGHT_LIGHT].SetColorAnimNormal(from, to, m_FightTimer);
            Disp(ID2_FIGHT_LIGHT, true);
            m_FightStep++;
            break;
        }
        case FIGHT_WAIT:
            if (m_FightTimer == 0) {
                m_FightTimer = 30;
                COL from;
                COL to;
                from.r = 0xD0;
                from.g = 0xD0;
                from.b = 0xD0;
                from.a = 0x80;
                to.r = 0x50;
                to.g = 0x50;
                to.b = 0x50;
                to.a = 0x80;
                m_Work2[ID2_FIGHT_LIGHT].SetColorAnimSin(from, to, 6);
                m_FightStep++;
            } else {
                m_FightTimer--;
            }
            break;
        case FIGHT_OUT:
            if (m_FightTimer == 0) {
                COL to;
                to.r = 0xFF;
                to.g = 0xFF;
                to.b = 0xFF;
                to.a = 0;
                m_Work2[ID2_FIGHT].SetColorAnimNormal(to, 10);
                m_Work2[ID2_FIGHT_LIGHT].ResetColorAnim();
                m_Work2[ID2_FIGHT_LIGHT].SetColorAnimNormal(to, 10);
                m_Work2[ID2_FIGHT].SetScaleAnimNormal(1.0f, 2.5f, 10);
                m_Work2[ID2_FIGHT_LIGHT].SetScaleAnimNormal(1.0f, 2.0f, 10);
                Snd.SeCall(SE_BLK_ROOM, 261, pCamWork->m_Pos.v, 0, 0);
                m_FightTimer = 10;
                m_FightStep++;
            } else {
                m_FightTimer--;
            }
            break;
        case FIGHT_END:
            if (m_FightTimer == 0) {
                Disp(ID2_FIGHT, false);
                Disp(ID2_FIGHT_LIGHT, false);
                Disp(ID2_0, false);
                Disp(ID2_1, false);
                m_FightStep = FIGHT_IN;
                m_FightTimer = 0;
                bitOff(m_Flag, BIT_FIGHT);
            } else {
                m_FightTimer--;
            }
            break;
        }
    }
}

void PetitDevilId::SetYouWin(bool isDisp) {
    Disp(ID2_YOU_WIN, isDisp);
    m_YouWinStep = STEP_IN;
    m_YouWinTimer = 0;
    if (isDisp) {
        bitOn(m_Flag, BIT_YOU_WIN);
    } else {
        bitOff(m_Flag, BIT_YOU_WIN);
    }
}

void PetitDevilId::ExecYouWin() {
    if (bitTest(m_Flag, BIT_YOU_WIN)) {
        switch (m_YouWinStep) {
        case STEP_IN: {
            COL from;
            COL to;
            from.r = 0;
            from.g = 0;
            from.b = 0;
            from.a = 0;
            to.r = 0x73;
            to.g = 0x73;
            to.b = 0x73;
            to.a = 0x80;
            m_Work2[ID2_YOU_WIN].SetColorAnimNormal(from, to, 15);
            Disp(ID2_YOU_WIN, true);
            m_YouWinTimer = 15;
            m_YouWinStep++;
            break;
        }
        case STEP_LIGHT:
            if (m_YouWinTimer == 0) {
                COL from;
                COL to;
                from.r = 0x73;
                from.g = 0x73;
                from.b = 0x73;
                from.a = 0x80;
                to.r = 0xA8;
                to.g = 0xA8;
                to.b = 0xA8;
                to.a = 0x80;
                m_Work2[ID2_YOU_WIN].SetColorAnimSin(from, to, 3);
                m_YouWinStep++;
            } else {
                m_YouWinTimer--;
            }
            break;
        case STEP_END:
            break;
        }
    }
}

void PetitDevilId::SetTimeUp() {
    Disp(ID2_TIME_UP, false);
    m_TimeUpStep = STEP_IN;
    m_TimeUpTimer = 0;
    bitOn(m_Flag, BIT_TIME_UP);
}

void PetitDevilId::ExecTimeUp() {
    if (bitTest(m_Flag, BIT_TIME_UP)) {
        switch (m_TimeUpStep) {
        case STEP_IN: {
            COL from;
            COL to;
            from.r = 0;
            from.g = 0;
            from.b = 0;
            from.a = 0;
            to.r = 0x80;
            to.g = 0x80;
            to.b = 0x80;
            to.a = 0x80;
            m_Work2[ID2_TIME_UP].SetColorAnimNormal(from, to, 15);
            Disp(ID2_TIME_UP, true);
            m_TimeUpTimer = 15;
            m_TimeUpStep++;
            break;
        }
        case STEP_LIGHT:
            if (m_TimeUpTimer == 0) {
                COL from;
                COL to;
                from.r = 0x80;
                from.g = 0x80;
                from.b = 0x80;
                from.a = 0x80;
                to.r = 0x80;
                to.g = 0x80;
                to.b = 0x80;
                to.a = 0x4D;
                m_Work2[ID2_TIME_UP].SetColorAnimSin(from, to, 5);
                m_TimeUpStep++;
            } else {
                m_TimeUpTimer--;
            }
            break;
        case STEP_END:
            break;
        }
    }
}

void PetitDevilId::PrizeDisp(bool isDisp, int prize) {
    Disp(ID2_PRIZE, isDisp);
    Disp(ID2_PRIZE_1, isDisp);
    Disp(ID2_PRIZE_2, isDisp);
    Disp(ID2_PRIZE_3, isDisp);
    m_Work2[ID2_PRIZE].SetNumber(prize);
}
