#include "DogRaceId.h"
#include "cIDManager.h"
#include "gp.h"
#include "packet.h"

DogRaceResultId::DogRaceResultId() : field_0x00(0) {
}

void DogRaceResultId::initialize() {
    m_Id.initialize((eIdData)ID_DATA_DOG_RACE, (eIdNo)ID_DOG_RACE_RESULT);
    m_Id.restartAnim();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    setWinGold(0);
    setGold(0);
    m_Work[WORK_NEVER].SetDisp(false);
    setDisp(WORK_NUM, false);
}

void DogRaceResultId::release() {
    m_Id.release();
}

void DogRaceResultId::move() {
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void DogRaceResultId::trans() {
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    cVec from;
    cVec to;
    from = cVec(-1.0f, -1.0f, 0.0f);
    to = cVec(513.0f, 448.0f, 0.0f);
    u32 *pTex = getIDManager()->getTexAddr((eIdData)ID_DATA_DOG_RACE, 1);
    pos[0].set(from.x, from.y, 0.0f, 1.0f);
    pos[1].set(to.x, from.y, 0.0f, 1.0f);
    pos[2].set(from.x, to.y, 0.0f, 1.0f);
    pos[3].set(to.x, to.y, 0.0f, 1.0f);
    info.m_Uv[0] = 0.0f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 1.0f;
    info.m_Uv[3] = 0.875f;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, ID_COLOR_DEFAULT, 1, pTex, getStencilCockpitAddr(), 0x1CF0, &info, OT_TYPE_0, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    m_Id.trans();
}

void DogRaceResultId::setDisp(int no, bool isDisp) {
    if (isDisp) {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_NEVER) {
                    m_Work[i].SetDisp(true);
                }
            }
        } else if (no != WORK_NEVER) {
            m_Work[no].SetDisp(true);
        }
    } else {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_NEVER) {
                    m_Work[i].SetDisp(false);
                }
            }
        } else if (no != WORK_NEVER) {
            m_Work[no].SetDisp(false);
        }
    }
}

void DogRaceResultId::setWinGold(int gold) {
    m_Work[WORK_WIN_GOLD].SetNumber(gold);
}

void DogRaceResultId::setGold(int gold) {
    m_Work[WORK_GOLD].SetNumber(gold);
}

void DogRaceResultId::setResult(bool isDisp, bool isWin) {
    setDisp(1, isDisp);
    setDisp(2, isDisp);
    setDisp(3, isDisp);
    setDisp(4, isDisp);
    setDisp(5, isDisp);
    setDisp(WORK_DOG, isDisp);
    setDisp(WORK_DOG + 1, isDisp);
    setDisp(WORK_DOG + 2, isDisp);
    setDisp(WORK_DOG + 3, isDisp);
    setDisp(WORK_DOG + 4, isDisp);
    setDisp(11, isDisp);
    setDisp(WORK_NAME, isDisp);
    setDisp(WORK_NAME + 1, isDisp);
    setDisp(WORK_NAME + 2, isDisp);
    setDisp(WORK_NAME + 3, isDisp);
    setDisp(WORK_NAME + 4, isDisp);
    setDisp(WORK_NAME_LIGHT, isDisp);
    setDisp(WORK_NAME_LIGHT + 1, isDisp);
    setDisp(WORK_NAME_LIGHT + 2, isDisp);
    setDisp(WORK_NAME_LIGHT + 3, isDisp);
    setDisp(WORK_NAME_LIGHT + 4, isDisp);
    setDisp(17, isDisp);
    setDisp(WORK_WIN_GOLD, isDisp);
    setDisp(19, isDisp);
    setDisp(WORK_GOLD, isDisp);
    setDisp(WORK_CURSOR, isDisp);
    if (isWin) {
        COL from;
        COL to;
        from.a = 0x80;
        from.b = 0x80;
        from.g = 0x80;
        from.r = 0x80;
        to.r = 0xD0;
        to.g = 0xD0;
        to.b = 0xD0;
        to.a = 0x80;
        m_Work[WORK_WIN].SetColorAnimSin(from, to, 6);
        setDisp(WORK_WIN, isDisp);
    } else {
        COL from;
        COL to;
        from.a = 0x80;
        from.b = 0x80;
        from.g = 0x80;
        from.r = 0x80;
        to.r = 0xD0;
        to.g = 0xD0;
        to.b = 0xD0;
        to.a = 0x80;
        m_Work[WORK_LOSE].SetColorAnimSin(from, to, 6);
        setDisp(WORK_LOSE, isDisp);
    }
}

void DogRaceResultId::setRank(u8 rank, u8 no, int mess) {
    if (rank < DOG_NUM && no < DOG_NUM) {
        m_Work[WORK_NAME + rank].SetMessNo(mess);
        m_Work[WORK_NAME_LIGHT + rank].SetMessNo(mess);
        int posY[DOG_NUM] = {0, 37, 75, 113, 150};
        m_Work[WORK_DOG + no].SetLocalPosY(posY[rank]);
    }
}

void DogRaceResultId::setCursor(u16 rank) {
    if (rank < DOG_NUM) {
        int posY[DOG_NUM] = {2, 40, 76, 115, 153};
        m_Work[WORK_CURSOR].SetLocalPosY(posY[rank]);
    }
}

void DogRaceResultId::setCursorMove(bool isMove) {
    if (isMove) {
        m_Work[WORK_CURSOR].SetMoveOffsetPosXSin(3, 16);
    } else {
        m_Work[WORK_CURSOR].ResetMoveOffsetPos();
    }
}
