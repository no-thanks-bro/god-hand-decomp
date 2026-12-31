#include <new>
#include "cCockRoulette.h"
#include "bit.h"
#include "gp.h"
#include "include_asm.h"
#include "memory.h"
#include "mtx.h"
#include "packet.h"
#include "string.h"
#include "Sys.h"

/* the places of the two pictures of a blow in its texture */
static const f32 SkillUv[4][4] = {
    {0.0f, 0.0f, 1.0f, 0.5f},
    {0.0f, 0.5f, 1.0f, 1.0f}
};
static const f32 ReelScale[cCockRoulette::REEL_NUM] = {0.0f, 1.2f, 1.0f, 0.8f, 0.0f};
static const f32 ClockPos[2] = {320.0f, 290.0f};

static s16 CostDefault[] = {1, 0, 2, 1, 0, 2, 2, 3, 2, 1};
static s16 SelectTime = 95; /* frames */
static inline s16 &getSelectTime() { return SelectTime; }

void cCockRoulette::systemInit() {
    for (u16 i = 0; i < REEL_NUM; i++) {
        m_ReelID[i].initialize(ID_DATA_COMMON, ID_NO_ROULETTE);
    }
    m_ClockID.initialize(ID_DATA_COMMON, ID_NO_ROULETTE_CLOCK);
    m_ClockFrontID.initialize(ID_DATA_COMMON, ID_NO_ROULETTE_CLOCK_FRONT);
    m_LightColor = m_BaseColor = ID_COLOR_DEFAULT;
    reset();
    m_Mode = MODE_WAIT;
    m_Step = 0;
    m_Flag = 0;
    m_Timer = getSelectTime();
}

void cCockRoulette::roomInit() {
    reset();
    for (u16 i = 0; i < REEL_NUM; i++) {
        m_ReelID[i].resetAnim();
    }
    m_ClockID.resetAnim();
    m_ClockFrontID.resetAnim();
    m_Mode = MODE_WAIT;
    m_Step = 0;
    m_Flag = 0;
    m_Timer = getSelectTime();
}

void cCockRoulette::reset() {
    m_Pos = V0001;
    m_Pos.x = 155.0f;
    m_Pos.y = -59.0f;
    u16 no;
    for (no = 0; no < WORK_NUM; no++) {
        for (u16 i = 0; i < REEL_NUM; i++) {
            m_ReelID[i].resetWork(no);
            m_ReelID[i].restartAnim();
            m_ReelID[i].setAnim(0);
            m_pWork[i][no] = m_ReelID[i].getIDWork(no);
        }
    }
    for (no = 0; no < REEL_NUM - 1; no++) {
        if (no == 1) {
            m_pWork[1][WORK_BASE]->m_Color.rgba = m_pWork[1][WORK_BASE]->m_pParam->m_Color.rgba;
        } else {
            m_pWork[no][WORK_BASE]->m_Color.rgba = 0x50808080;
        }
        m_pWork[no][WORK_SKILL]->m_pTex = m_pTex[no];
        m_pWork[no][WORK_BASE]->m_ScaleX = 0.0f;
        m_pWork[no][WORK_BASE]->m_ScaleY = 0.0f;
        m_pWork[no][WORK_BASE]->m_X = m_pWork[no][WORK_BASE]->m_X + m_Pos.x + (m_pWork[no][WORK_BASE]->m_W * ReelScale[no] - m_pWork[no][WORK_BASE]->m_W) * 0.5f;
        m_pWork[no][WORK_BASE]->m_Y = m_pWork[no][WORK_BASE]->m_Y + m_Pos.y + (f32)(no * 32);
        m_pWork[no][WORK_SKILL]->m_ScaleX = 0.0f;
        m_pWork[no][WORK_SKILL]->m_ScaleY = 0.0f;
        m_PosY[no] = m_pWork[no][WORK_BASE]->m_Y;
        m_PosX[no] = m_pWork[no][WORK_BASE]->m_X;
    }
    m_pWork[4][WORK_SKILL]->m_pTex = m_pTex[no];
    m_pWork[4][WORK_BASE]->m_ScaleX = 0.0f;
    m_pWork[4][WORK_BASE]->m_ScaleY = 0.0f;
    m_pWork[4][WORK_SKILL]->m_ScaleX = 0.0f;
    m_pWork[4][WORK_SKILL]->m_ScaleY = 0.0f;
    m_pWork[4][WORK_BASE]->m_X = m_pWork[4][WORK_BASE]->m_X + m_Pos.x - m_pWork[4][WORK_BASE]->m_W * 0.5f;
    m_pWork[4][WORK_BASE]->m_Y = m_pWork[3][WORK_BASE]->m_Y;
    m_PosX[4] = m_pWork[4][WORK_BASE]->m_X;
    m_PosY[4] = m_pWork[4][WORK_BASE]->m_Y;
    m_pWork[4][WORK_BASE]->m_Flag |= 1 << cIDWork::NO_3;
    m_Mode = MODE_OPEN;
    m_Step = 0;
    m_ScrollY = 0.0f;
    m_LightColor = m_BaseColor = ID_COLOR_DEFAULT;
    for (u16 i = 0; i < REEL_NUM; i++) {
        m_ReelID[i].move();
    }
}

void cCockRoulette::start(u32 **pTex, s16 *pSkill, u8 *pUsed, s16 num, u16 select) {
    setSkill(pSkill, num);
    setTex(pTex, num);
    setUsed(pUsed, num);
    setCost(CostDefault);
    int no = select - 1;
    if (no < 0) {
        m_Select = num - 1;
    } else if (no > SKILL_MAX) {
        m_Select = SKILL_MAX;
    } else {
        m_Select = no;
    }
    m_Timer = getSelectTime();
}

void cCockRoulette::setSkill(s16 *pSkill, s16 num) {
    if (num > SKILL_MAX) {
        m_SkillNum = SKILL_MAX;
    } else {
        m_SkillNum = num;
    }
    memcpy(m_Skill, pSkill, m_SkillNum * sizeof(s16));
    m_Flag |= FLAG_OPEN;
}

void cCockRoulette::setTex(u32 **pTex, s16 num) {
    if (num > SKILL_MAX) {
        m_TexNum = SKILL_MAX;
    } else {
        m_TexNum = num;
    }
    memcpy(m_pTex, pTex, m_TexNum * sizeof(u32 *));
    m_Flag |= FLAG_OPEN;
}

void cCockRoulette::setCost(s16 *pCost) {
    memcpy(m_Cost, pCost, m_SkillNum * sizeof(s16));
    m_Flag |= FLAG_OPEN;
}

void cCockRoulette::setUsed(u8 *pUsed, s16 num) {
    memcpy(m_Used, pUsed, m_SkillNum);
    m_Flag |= FLAG_OPEN;
}

int cCockRoulette::getSkill() {
    if (m_Mode == MODE_DECIDE && m_Step == 0) {
        int no = m_Select + 1;
        if (no >= m_SkillNum) {
            return m_Skill[0];
        }
        return m_Skill[no];
    }
    if (m_Mode != MODE_WAIT) {
        return -1;
    }
    return -2;
}

void cCockRoulette::move() {
    switch (m_Mode) {
    case MODE_WAIT:
        moveWait();
        break;
    case MODE_OPEN:
        moveOpen();
        break;
    case MODE_SELECT:
        moveSelect();
        break;
    case MODE_DECIDE:
        moveDecide();
        break;
    case MODE_CLOSE:
        moveClose();
        break;
    }
    for (u16 i = 0; i < REEL_NUM; i++) {
        m_ReelID[i].move();
    }
    if (m_Mode == MODE_SELECT) {
        m_Timer--;
        if (m_Timer < 0) {
            m_Timer = 0;
        }
        m_ClockID.getIDWork(0)->m_X = ClockPos[0];
        m_ClockID.getIDWork(0)->m_Y = ClockPos[1];
        m_ClockID.getIDWork(1)->m_Rot = (f32)m_Timer * 6.28f / (f32)getSelectTime();
        m_ClockID.getIDWork(2)->m_MessageNo = 0x30F2;
        m_ClockFrontID.getIDWork(0)->m_X = ClockPos[0];
        m_ClockFrontID.getIDWork(0)->m_Y = ClockPos[1];
        m_ClockID.move();
        m_ClockFrontID.move();
    }
}

void cCockRoulette::moveWait() {
    if (m_Flag & FLAG_OPEN) {
        reset();
        m_Flag &= ~FLAG_DECIDE;
    }
}

void cCockRoulette::moveOpen() {
    u16 no = m_Select;
    u16 i;
    switch (m_Step) {
    case 0:
        for (i = 0; i < REEL_NUM - 1; i++) {
            f32 step = ReelScale[i] / 3.0f;
            m_pWork[i][WORK_BASE]->m_ScaleX += step;
            m_pWork[i][WORK_BASE]->m_ScaleY += step;
            if (m_pWork[i][WORK_BASE]->m_ScaleX > ReelScale[i] - 0.001f) {
                m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
                m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
                if (m_Step == 0) {
                    m_Step++;
                }
            }
        }
        break;
    case 1:
        m_Step++;
        m_Rate = 1.0f;
        for (i = 0; i < REEL_NUM; i++) {
            m_pWork[i][WORK_SKILL]->show();
            m_pWork[i][WORK_SKILL]->m_pTex = m_pTex[no];
            if (m_Used[no] & 1) {
                m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x303030;
            } else {
                m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x808080;
            }
            m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
            m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
            m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
            m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
            m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
            no++;
            if (no >= m_SkillNum) {
                no = 0;
            }
        }
        for (i = 0; i < REEL_NUM; i++) {
            m_ReelID[i].move();
        }
        break;
    case 2:
        m_Rate *= 0.3f;
        for (i = 0; i < REEL_NUM; i++) {
            m_pWork[i][WORK_SKILL]->m_ScaleY = 1.0f - m_Rate;
            m_pWork[i][WORK_SKILL]->m_ScaleX = 1.0f - m_Rate;
        }
        if (m_Rate < 0.01f) {
            m_Step++;
        }
        break;
    case 3:
        for (i = 0; i < REEL_NUM; i++) {
            m_pWork[i][WORK_SKILL]->m_ScaleY = 1.0f;
            m_pWork[i][WORK_SKILL]->m_ScaleX = 1.0f;
            m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
        }
        m_Mode++;
        break;
    }
}

/* GUESS: the inline functions of moveSelect */
static inline u32 *&getTex(u32 **ppTex, int no) { return ppTex[no]; }
static inline void setWorkTex(cIDWork *pWork, u32 *pTex) { pWork->m_pTex = pTex; }
static inline bool isUsed(u8 *pUsed, int no) { return pUsed[no] & 1; }
/* 1: the wheel turns to the next blow, all of them stand one place further */
static inline s16 getMoveNum(f32 scrollY) {
    int num = 0;
    if (scrollY > 1.0f) {
        num = 1;
    }
    return num;
}

void cCockRoulette::moveSelect() {
    m_ScrollY *= 0.7f;
    m_Rate *= 0.7f;
    if (m_ScrollY < 1.0f) {
        m_pWork[4][WORK_BASE]->m_Flag |= 1 << cIDWork::NO_3;
    }
    if (Sys.m_Key.m_Push & 0x0003010000000000UL) {
        m_Rate = 1.0f;
        m_ScrollY = 32.0f;
        m_pWork[4][WORK_BASE]->offFlag(1 << cIDWork::NO_3);
        m_Select++;
        if (m_Select >= m_SkillNum) {
            m_Select = 0;
        }
    }
    s16 no;
    s16 i;
    if (m_ScrollY > 1.0f) {
        m_pWork[0][WORK_BASE]->m_X = (m_PosX[4] - m_PosX[0]) * (1.0f - m_Rate) + m_PosX[0];
        m_pWork[0][WORK_BASE]->m_ScaleX = ReelScale[0] * m_Rate;
        m_pWork[0][WORK_BASE]->m_ScaleY = ReelScale[0] * m_Rate;
        no = m_Select - 1;
        if (no < 0) {
            no = m_SkillNum - 1;
        }
    } else {
        m_pWork[0][WORK_BASE]->m_X = m_PosX[0];
        m_pWork[0][WORK_BASE]->m_ScaleX = ReelScale[0];
        m_pWork[0][WORK_BASE]->m_ScaleY = ReelScale[0];
        no = m_Select;
    }
    m_pWork[4][WORK_BASE]->m_X = (m_PosX[3] - m_PosX[4]) * (1.0f - m_Rate) + m_PosX[4];
    m_pWork[4][WORK_BASE]->m_ScaleX = ReelScale[3] * (1.0f - m_Rate);
    m_pWork[4][WORK_BASE]->m_ScaleY = ReelScale[3] * (1.0f - m_Rate);
    for (i = 0; i < REEL_NUM; i++) {
        if (i != 0 && i != 4 && m_ScrollY > 1.0f) {
            m_pWork[i][WORK_BASE]->m_X = (m_PosX[i - 1] - m_PosX[i]) * (1.0f - m_Rate) + m_PosX[i];
            m_pWork[i][WORK_BASE]->m_Y = m_PosY[i - 1] + m_ScrollY;
            m_pWork[i][WORK_BASE]->m_ScaleX = (ReelScale[i - 1] - ReelScale[i]) * (1.0f - m_Rate) + ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = (ReelScale[i - 1] - ReelScale[i]) * (1.0f - m_Rate) + ReelScale[i];
        } else if (i != 0 && i != 4) {
            m_pWork[i][WORK_BASE]->m_X = m_PosX[i];
            m_pWork[i][WORK_BASE]->m_Y = m_PosY[i];
            m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
        }
        setWorkTex(m_pWork[i][WORK_SKILL], getTex(m_pTex, no));
        if (isUsed(m_Used, no)) {
            m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x303030;
        } else {
            m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x808080;
        }
        m_pWork[i][WORK_COST]->m_Number = m_Cost[no];
        if (i == getMoveNum(m_ScrollY) + 1) {
            m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x80000000;
        } else {
            m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x50000000;
        }
        m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
        m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
        m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
        m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
        no++;
        if (no >= m_SkillNum) {
            no = 0;
        }
    }
    if (m_Flag & FLAG_CLOSE) {
        m_Mode = MODE_CLOSE;
        m_Step = 0;
        return;
    }
    s16 next = m_Select + 1;
    if (next >= m_SkillNum) {
        next = 0;
    }
    if ((Sys.m_Language == cSys::LANGUAGE_JP ? (Sys.m_Key.m_Push & 0x0000000800000000UL) : (Sys.m_Key.m_Push & 0x0000000A00000000UL)) || (m_Flag & FLAG_DECIDE)) {
        if (!(m_Used[next] & 1)) {
            m_Mode++;
            m_Step = 0;
            m_ReelID[1].restartWorkAnim(m_pWork[1][WORK_LIGHT], 0);
            m_ReelID[1].restartAnim();
            m_pWork[1][WORK_LIGHT]->show();
            m_LightColor = m_BaseColor = ID_COLOR_DEFAULT;
            if (m_ScrollY > 1.0f) {
                m_pWork[4][WORK_BASE]->offFlag(1 << cIDWork::NO_3);
                m_pWork[0][WORK_BASE]->m_ScaleX = 1.0f;
                m_pWork[0][WORK_BASE]->m_ScaleY = 1.0f;
                no = m_Select;
                for (i = 0; i < REEL_NUM; i++) {
                    if (i == 1) {
                        m_pWork[1][WORK_BASE]->m_Color.rgba = m_pWork[1][WORK_BASE]->m_pParam->m_Color.rgba;
                    } else {
                        m_pWork[i][WORK_BASE]->m_Color.rgba = 0x50808080;
                    }
                    m_pWork[i][WORK_BASE]->m_X = m_PosX[i];
                    m_pWork[i][WORK_BASE]->m_Y = m_PosY[i];
                    m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
                    m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
                    setWorkTex(m_pWork[i][WORK_SKILL], getTex(m_pTex, no));
                    if (isUsed(m_Used, no)) {
                        m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x303030;
                    } else {
                        m_pWork[i][WORK_SKILL]->m_Color.rgba = (m_pWork[i][WORK_SKILL]->m_Color.rgba & 0xFF000000) | 0x808080;
                    }
                    m_pWork[i][WORK_COST]->m_Number = m_Cost[no];
                    m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
                    m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
                    m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
                    m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
                    no++;
                    if (no >= m_SkillNum) {
                        no = 0;
                    }
                }
            }
            m_pWork[1][WORK_SKILL]->m_U0 = SkillUv[1][0];
            m_pWork[1][WORK_SKILL]->m_V0 = SkillUv[1][1];
            m_pWork[1][WORK_SKILL]->m_U1 = SkillUv[1][2];
            m_pWork[1][WORK_SKILL]->m_V1 = SkillUv[1][3];
            m_Rate = 1.0f;
            for (i = 0; i < REEL_NUM; i++) {
                m_ReelID[i].move();
            }
        }
    }
}

void cCockRoulette::moveDecide() {
    m_Rate *= 0.7f;
    switch (m_Step) {
    case 0:
        m_Step++;
    case 1:
        m_BaseColor -= 0x20000000;
        if (m_BaseColor == 0x00808080) {
            m_Rate = 1.0f;
            m_Step++;
        }
        for (u16 i = 0; i < REEL_NUM; i++) {
            m_pWork[i][WORK_BACK]->m_ScaleX = ReelScale[i] * (1.0f - m_Rate + 1.0f);
            m_pWork[i][WORK_BACK]->m_ScaleY = ReelScale[i] * m_Rate;
            if (i != 1) {
                m_pWork[i][WORK_BASE]->m_Color.rgba = m_BaseColor;
            }
        }
        m_pWork[1][WORK_BACK]->m_Color.rgba = m_BaseColor;
        break;
    case 2:
        m_LightColor -= 0x10000000;
        if (m_LightColor == 0x00808080) {
            m_Step++;
        }
        m_pWork[1][WORK_LIGHT]->m_Color.rgba = m_LightColor;
        m_pWork[1][WORK_LIGHT]->m_ScaleX = ReelScale[1] * (1.0f - m_Rate + 1.0f);
        m_pWork[1][WORK_LIGHT]->m_ScaleY = ReelScale[1] * m_Rate;
        break;
    case 3:
        m_Mode = MODE_WAIT;
        m_Flag &= ~FLAG_OPEN;
        m_Flag &= ~FLAG_CLOSE;
        m_Step = 0;
        break;
    }
}

void cCockRoulette::moveClose() {
    u16 i;
    switch (m_Step) {
    case 0:
        m_Step++;
        m_Rate = 1.0f;
        break;
    case 1:
        m_Rate *= 0.3f;
        for (i = 0; i < REEL_NUM; i++) {
            m_pWork[i][WORK_SKILL]->m_ScaleY = m_Rate;
            m_pWork[i][WORK_SKILL]->m_ScaleX = m_Rate;
        }
        if (m_Rate < 0.01f) {
            m_Step++;
        }
        break;
    case 2:
        for (i = 0; i < REEL_NUM - 1; i++) {
            f32 step = ReelScale[i] / 3.0f;
            m_pWork[i][WORK_BASE]->m_ScaleX -= step;
            m_pWork[i][WORK_BASE]->m_ScaleY -= step;
            if (m_pWork[i][WORK_BASE]->m_ScaleX < 0.001f) {
                m_Step = 0;
                m_Mode = MODE_WAIT;
                m_Flag &= ~FLAG_OPEN;
                m_Flag &= ~FLAG_CLOSE;
            }
        }
        break;
    }
}

void cCockRoulette::trans() {
    if (m_Mode == MODE_SELECT) {
        m_ClockID.trans();
        GP_INFO info;
        info.m_Uv[0] = 0.0f;
        info.m_Uv[1] = 0.0f;
        info.m_Uv[2] = 1.0f;
        info.m_Uv[3] = 1.0f;
        info.m_Flag = GP_INFO::UV_RECT;
        u32 *pTex = IDManager->getCommonTexAddr(ID_TEX_ROULETTE_CLOCK);
        cVec center(m_ClockID.getIDWork(0)->m_X + 1.0f, m_ClockID.getIDWork(0)->m_Y, 0.0f);
        cVec dir(0.0f, -26.0f, 0.0f);
        f32 ang = m_Timer * 6.284f / getSelectTime() / 31.0f;
        cMatrix mtx;
        cVec pos[CLOCK_POINT_NUM];
        f32 s[CLOCK_POINT_NUM];
        f32 t[CLOCK_POINT_NUM];
        pos[0] = center;
        s[0] = 1.0f;
        t[0] = 0.5f;
        pos[1] = center + dir;
        s[1] = 0.0f;
        t[1] = 0.0f;
        memset(mtx.m, 0, sizeof(mtx.m));
        mtx.m[0][0] = 1.0f;
        mtx.m[1][1] = 1.0f;
        mtx.m[2][2] = 1.0f;
        mtx.m[3][3] = 1.0f;
        cVec rot(0.0f, 0.0f, ang);
        MtxRotVec(mtx, rot);
        for (int i = 2; i < CLOCK_POINT_NUM; i++) {
            dir *= mtx;
            pos[i].x = dir.x * 0.9f + center.x;
            pos[i].y = dir.y * 0.99f + center.y;
            s[i] = 0.0f;
            t[i] = (i - 2) / 31.0f;
        }
        GP_FAN_WORK *pWork = Gp_draw_fan((f32(*)[4])pos, s, t, CLOCK_POINT_NUM, 0x80808080, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, OT_TYPE_6, 5);
        if (pWork) {
            pWork->test.data = 0x3001D;
        }
        m_ClockFrontID.trans();
    }
    if (m_Mode == MODE_SELECT && m_ScrollY > 1.0f) {
        m_ReelID[2].trans();
        m_ReelID[1].trans();
        m_ReelID[0].trans();
        m_ReelID[3].trans();
        m_ReelID[4].trans();
    } else if (m_Mode != MODE_WAIT) {
        m_ReelID[1].trans();
        m_ReelID[0].trans();
        m_ReelID[2].trans();
        m_ReelID[3].trans();
        m_ReelID[4].trans();
    }
}
