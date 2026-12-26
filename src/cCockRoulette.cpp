#include "cCockRoulette.h"
#include "bit.h"
#include "include_asm.h"
#include "memory.h"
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

INCLUDE_ASM(reset__13cCockRoulette);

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

INCLUDE_ASM(moveSelect__13cCockRoulette);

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

INCLUDE_ASM(trans__13cCockRoulette);
