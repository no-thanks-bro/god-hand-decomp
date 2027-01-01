#include <new>
#include "cCockPlBar.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cHeatSys.h"
#include "cSnd.h"
#include "gp.h"
#include "memory.h"
#include "mtx.h"
#include "packet.h"

static f32 VitalShake = 0.0f; /* how far WORK_VITAL_FRAME is from its place, 1 to 0 */
static inline f32 &getVitalShake() { return VitalShake; }
static u8 LevelChangeCount = 0; /* frames since the level changed */
static u8 IsLevelDown = 1;
static inline void setLevelDown(bool isDown) { IsLevelDown = isDown; }

void cCockPlBar::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_NONE);
    m_GodID.initialize(ID_DATA_COMMON, ID_NO_PL_BAR_GOD);
    m_LevelID.initialize(ID_DATA_COMMON, ID_NO_PL_BAR_LEVEL);
    m_DangerID.initialize(ID_DATA_COMMON, ID_NO_PL_BAR_DANGER);
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_ID.resetWork(i);
        m_pWork[i] = m_ID.getIDWork(i);
    }
    for (u16 i = 0; i < GOD_WORK_NUM; i++) {
        m_GodID.resetWork(i);
        m_pGodWork[i] = m_GodID.getIDWork(i);
    }
    for (u16 i = 0; i < LEVEL_WORK_NUM; i++) {
        m_LevelID.resetWork(i);
        m_pLevelWork[i] = m_LevelID.getIDWork(i);
    }
    m_ID.startAnim();
    m_DangerID.startAnim();
    m_pWork[WORK_LEVEL]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 1]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 2]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 3]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_Level = CoreSave.getGameLevel();
    field_0x26d = 1;
    field_0x26c = 0;
}

void cCockPlBar::roomInit() {
    m_Flag = 0;
    m_ID.startAnim();
    m_DangerID.startAnim();
    m_pWork[WORK_LEVEL]->hide();
    m_pWork[WORK_LEVEL + 1]->hide();
    m_pWork[WORK_LEVEL + 2]->hide();
    m_pWork[WORK_LEVEL + 3]->hide();
    m_GodID.startAnim();
    m_LevelID.restartAnim();
    m_LevelID.setAnim(0);
    m_LevelRate = 0.0f;
    m_Level = CoreSave.getGameLevel();
    if (m_Level == GAME_LEVEL_4) {
        m_Level = 3;
    } else if (m_Level == GAME_LEVEL_MAX) {
        m_Level = 4;
    }
    m_Level--;
    m_pWork[WORK_LEVEL + m_Level]->show();
    m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + m_Level], 0);
    m_pLevelWork[LEVEL_WORK_CHANGE]->hide();
    m_pLevelWork[LEVEL_WORK_DOWN]->hide();
    m_pLevelWork[LEVEL_WORK_UP]->hide();
    m_pWork[WORK_LEVEL]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 1]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 2]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 3]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pLevelWork[LEVEL_WORK_NO]->m_Flag |= cIDWork::FLAG_SCALE_END;
    m_pLevelWork[LEVEL_WORK_NO]->m_ScaleX = 0.75f;
    m_pLevelWork[LEVEL_WORK_NO]->m_ScaleY = 0.75f;
    m_GodItemNum = CoreSave.getGodItemNum();
    int num = CoreSave.getGodItemNum();
    for (int i = 0; i < GOD_ITEM_NUM; i++) {
        if (i < num) {
            m_pGodWork[GOD_WORK_ITEM + i]->show();
        } else {
            m_pGodWork[GOD_WORK_ITEM + i]->hide();
        }
    }
    m_HeatRate = g_HeatSys.GetHeatGageRate();
    m_HeatRateDisp = g_HeatSys.GetHeatGageRate();
    m_pGodWork[GOD_WORK_USE]->hide();
    m_pGodWork[GOD_WORK_USE + 1]->hide();
    m_pGodWork[GOD_WORK_USE + 2]->hide();
    m_pGodWork[GOD_WORK_USE + 3]->hide();
    m_pGodWork[GOD_WORK_USE + 4]->hide();
    m_pGodWork[GOD_WORK_USE + 5]->hide();
    m_pWork[WORK_RECOVER]->hide();
    m_pWork[WORK_CHANGE]->hide();
    m_ID.restartWorkAnim(m_pWork[WORK_HEAT_LIGHT], 1);
    m_pWork[WORK_HEAT_LIGHT]->m_Color.c.a = 0;
    m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_DAMAGE], 1);
    m_pLevelWork[LEVEL_WORK_DAMAGE]->m_Color.c.a = 0;
    m_LevelID.restartWorkAnim(m_pLevelWork[10], 1);
    m_pLevelWork[10]->m_Color.c.a = 0;
    m_LevelID.restartWorkAnim(m_pLevelWork[11], 1);
    m_pLevelWork[11]->m_Color.c.a = 0x80;
    m_IsHeatAlphaUp = 0;
}

void cCockPlBar::move() {
    static f32 vitalFrameY = m_pWork[WORK_VITAL_FRAME]->m_Y;
    f32 rate;
    int i;
    if (!(m_Flag & FLAG_START)) {
        m_Vital = CoreSave.getVital();
        m_HeatRate = g_HeatSys.GetHeatGageRate();
        m_HeatRateDisp = g_HeatSys.GetHeatGageRate();
        m_Flag |= FLAG_START;
        m_pWork[WORK_VITAL_DAMAGE]->hide();
        m_pWork[WORK_VITAL_DAMAGE2]->hide();
        m_pWork[WORK_DAMAGE]->hide();
        m_pWork[WORK_CHANGE]->hide();
        rate = (f32)CoreSave.getVital() / (f32)CoreSave.getVitalMax();
        m_pLevelWork[LEVEL_WORK_VITAL_80]->m_Color.c.a = 0x80;
        m_pLevelWork[LEVEL_WORK_VITAL_50]->m_Color.c.a = 0x80;
        m_pLevelWork[LEVEL_WORK_VITAL_25]->m_Color.c.a = 0x80;
        m_pWork[WORK_HEAT]->m_Flag |= cIDWork::FLAG_COLOR_END;
        m_pWork[WORK_HEAT]->m_Flag |= cIDWork::FLAG_COLOR_END;
        m_pWork[WORK_HEAT]->m_Flag |= cIDWork::FLAG_COLOR_END;
        m_Flag |= FLAG_VITAL_80;
        m_Flag |= FLAG_VITAL_50;
        m_Flag |= FLAG_VITAL_25;
        if (rate < 0.8f) {
            m_pLevelWork[LEVEL_WORK_VITAL_80]->show();
        } else {
            m_pLevelWork[LEVEL_WORK_VITAL_80]->hide();
        }
        if (rate < 0.5f) {
            m_pLevelWork[LEVEL_WORK_VITAL_50]->show();
        } else {
            m_pLevelWork[LEVEL_WORK_VITAL_50]->hide();
        }
        if (rate < 0.25f) {
            m_pLevelWork[LEVEL_WORK_VITAL_25]->show();
        } else {
            m_pLevelWork[LEVEL_WORK_VITAL_25]->hide();
        }
    }
    if (CoreSave.getVital() < m_Vital) {
        m_LevelID.setAnim(1);
        getVitalShake() = 1.0f;
        m_pWork[WORK_VITAL_DAMAGE]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE2]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE]->show();
        m_pWork[WORK_VITAL_DAMAGE2]->show();
        m_pWork[WORK_DAMAGE]->show();
        m_pWork[WORK_CHANGE]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE2], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_DAMAGE], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_CHANGE], 0);
    } else if (CoreSave.getVital() > m_Vital) {
        m_LevelID.setAnim(1);
        getVitalShake() = 1.0f;
        m_pWork[WORK_VITAL_DAMAGE]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE2]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE]->show();
        m_pWork[WORK_VITAL_DAMAGE2]->show();
        m_pWork[WORK_RECOVER]->show();
        m_pWork[WORK_CHANGE]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE2], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_RECOVER], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_CHANGE], 0);
    }
    m_pWork[WORK_VITAL_FRAME]->m_Y = vitalFrameY + getVitalShake() * 5.0f;
    getVitalShake() *= -0.8f;
    rate = (f32)CoreSave.getVital() / (f32)CoreSave.getVitalMax();
    m_pWork[WORK_VITAL]->m_ScaleX = rate;
    if (CoreSave.getVital() < m_Vital) {
        m_pWork[WORK_VITAL_END]->m_X = m_pWork[WORK_VITAL]->m_DispX + m_pWork[WORK_VITAL]->m_W * m_pWork[WORK_VITAL]->m_DispScaleX - 8.0f;
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_END], 0);
        m_pWork[WORK_VITAL_END]->show();
    } else if (isFlag(m_pWork[WORK_VITAL_END]->m_Flag, cIDWork::FLAG_COLOR_END) || m_Vital == CoreSave.getVital()) {
        m_pWork[WORK_VITAL_END]->hide();
    }
    if (m_IsHeatAlphaUp == 1 && !g_HeatSys.isHeatMode()) {
        m_HeatAlpha += 3;
        if (m_HeatAlpha > 0x4C) {
            m_HeatAlpha = 0x4C;
            m_IsHeatAlphaUp = 0;
        }
    } else if (!g_HeatSys.isHeatMode()) {
        int alpha = m_HeatAlpha - 3;
        if (alpha < 0) {
            m_HeatAlpha = 0;
            m_IsHeatAlphaUp = 1;
        } else {
            m_HeatAlpha = alpha;
        }
    }
    if (m_HeatRate != g_HeatSys.GetHeatGageRate() && m_pWork[WORK_HEAT_LIGHT]->isHide()) {
        m_pWork[WORK_HEAT_LIGHT]->show();
        m_pWork[WORK_HEAT_LIGHT]->m_ScaleX = 1.0f;
        m_IsHeatAlphaUp = 1;
        m_HeatAlpha = 0;
    } else if (m_HeatAlpha == 0) {
        m_pWork[WORK_HEAT_LIGHT]->hide();
    }
    m_HeatRate = g_HeatSys.GetHeatGageRate();
    m_HeatRateDisp -= (m_HeatRateDisp - m_HeatRate) * 0.1f;
    m_pWork[WORK_HEAT]->m_ScaleX = m_HeatRateDisp;
    if (m_HeatRate - m_HeatRateDisp >= 0.05f && !(m_Flag & FLAG_HEAT_SE)) {
        if (m_Flag & FLAG_HEAT_UP) {
            m_HeatSe = Snd.SeCall(SE_BLK_CORE, 355, -1, -1, 0, 0);
            m_Flag |= FLAG_HEAT_SE;
        }
    }
    if (m_HeatRate - m_HeatRateDisp < 0.01f && (m_Flag & FLAG_HEAT_SE)) {
        if (m_HeatSe != 0) {
            Snd.SeStop((eSndId)m_HeatSe);
        }
        m_Flag &= ~FLAG_HEAT_SE;
        m_Flag &= ~FLAG_HEAT_UP;
    }
    m_pWork[WORK_HEAT_MAX]->hide();
    m_pWork[WORK_HEAT_LIGHT]->m_Color.c.a = m_HeatAlpha;
    if (g_HeatSys.m_HeatMode) {
        m_pWork[WORK_HEAT_LIGHT]->show();
        m_pWork[WORK_HEAT_MAX]->show();
        m_pWork[WORK_HEAT]->m_ScaleX = m_HeatRate;
        m_pWork[WORK_HEAT_LIGHT]->m_ScaleX = m_HeatRate;
        m_pWork[WORK_HEAT_LIGHT]->m_Color.c.a = (g_HeatSys.getHeatGage() - g_HeatSys.GetHeatGageMin()) / (g_HeatSys.getHeatGageMax() - g_HeatSys.GetHeatGageMin()) * 128.0f;
    } else if (m_pWork[WORK_HEAT]->m_ScaleX > 0.999f && g_HeatSys.GetHeatLv() == 1) {
        m_pWork[WORK_HEAT_MAX]->show();
    } else if (g_HeatSys.m_HeatGage >= 240.0f && g_HeatSys.GetHeatLv() == 1) {
        m_pWork[WORK_HEAT_COLOR]->m_Color.rgba = 0x80808080;
    } else if (g_HeatSys.m_HeatGage >= 120.0f && g_HeatSys.GetHeatLv() == 1) {
        m_pWork[WORK_HEAT_COLOR]->m_Color.rgba = 0x804E6060;
    } else {
        m_pWork[WORK_HEAT_COLOR]->m_Color.rgba = 0x80744042;
    }
    u32 itemNum = m_GodItemNum;
    if (CoreSave.getGodItemNum() < itemNum) {
        for (i = CoreSave.getGodItemNum(); i < m_GodItemNum; i++) {
            m_GodID.restartWorkAnim(m_pGodWork[GOD_WORK_USE + i], 0);
            m_GodID.restartWorkAnim(m_pGodWork[GOD_WORK_ITEM + m_GodItemNum - 1], 0);
            m_pGodWork[GOD_WORK_USE + i]->show();
        }
    }
    for (i = 0; i < GOD_ITEM_NUM; i++) {
        if (i < m_GodItemNum) {
            m_pGodWork[GOD_WORK_ITEM + i]->show();
        } else {
            m_pGodWork[GOD_WORK_ITEM + i]->hide();
        }
        if (i < CoreSave.getReelItem()) {
            m_pGodWork[GOD_WORK_REEL + i]->show();
        } else {
            m_pGodWork[GOD_WORK_REEL + i]->hide();
        }
    }
    m_GodItemNum = CoreSave.getGodItemNum();
    u16 level = CoreSave.getGameLevel();
    if (level == GAME_LEVEL_4) {
        level = 3;
    } else if (level == GAME_LEVEL_MAX) {
        level = 4;
    }
    level--;
    if (m_Level != level) {
        m_LevelID.setAnim(1);
        if (!(m_Flag & FLAG_LEVEL_CHANGE)) {
            m_Flag |= FLAG_LEVEL_CHANGE;
            m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + m_Level], 0);
        }
        if (isFlag(m_pWork[WORK_LEVEL + m_Level]->m_Flag, cIDWork::FLAG_COLOR_END)) {
            m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + level], 0);
            m_pWork[WORK_LEVEL + level]->show();
            m_pWork[WORK_LEVEL + m_Level]->hide();
            m_pWork[WORK_LEVEL + level]->m_Flag |= cIDWork::FLAG_COLOR_END;
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_NO], 0);
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_CHANGE], 0);
            m_pLevelWork[LEVEL_WORK_CHANGE]->show();
            LevelChangeCount++;
            if (level < m_Level) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_LOSE, -1, -1, 0, 0);
                setLevelDown(true);
            } else if (level > m_Level) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_WIN, -1, -1, 0, 0);
                setLevelDown(false);
            }
            m_Level = level;
            m_Flag &= ~FLAG_LEVEL_CHANGE;
        }
    } else if (m_Flag & FLAG_LEVEL_CHANGE) {
        m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + m_Level], 0);
        m_pWork[WORK_LEVEL + m_Level]->m_Flag |= cIDWork::FLAG_COLOR_END;
    }
    if (LevelChangeCount != 0) {
        LevelChangeCount++;
        if (LevelChangeCount == 15 && CoreSave.getVital() > 0) {
            if (IsLevelDown == 1) {
                m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_DOWN], 0);
                m_pLevelWork[LEVEL_WORK_DOWN]->show();
            } else {
                m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_UP], 0);
                m_pLevelWork[LEVEL_WORK_UP]->show();
            }
            LevelChangeCount = 0;
        }
    }
    m_pLevelWork[LEVEL_WORK_NO]->m_Number = m_Level + 1;
    if (m_Level == 3) {
        m_pLevelWork[LEVEL_WORK_NO]->hide();
        m_pLevelWork[LEVEL_WORK_MAX]->show();
        if (m_Vital != CoreSave.getVital()) {
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_DAMAGE], 0);
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_CHANGE], 0);
            m_pLevelWork[LEVEL_WORK_CHANGE]->show();
        }
        if (rate < 0.8f && !(m_Flag & FLAG_VITAL_80)) {
            m_pLevelWork[LEVEL_WORK_VITAL_80]->show();
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_VITAL_80], 0);
            m_Flag |= FLAG_VITAL_80;
        } else if (rate > 0.8f) {
            m_Flag &= ~FLAG_VITAL_80;
            m_pLevelWork[LEVEL_WORK_VITAL_80]->hide();
        }
        if (rate < 0.5f && !(m_Flag & FLAG_VITAL_50)) {
            m_pLevelWork[LEVEL_WORK_VITAL_50]->show();
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_VITAL_50], 0);
            m_Flag |= FLAG_VITAL_50;
        } else if (rate > 0.5f) {
            m_Flag &= ~FLAG_VITAL_50;
            m_pLevelWork[LEVEL_WORK_VITAL_50]->hide();
        }
        if (rate < 0.25f && !(m_Flag & FLAG_VITAL_25)) {
            m_pLevelWork[LEVEL_WORK_VITAL_25]->show();
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_VITAL_25], 0);
            m_Flag |= FLAG_VITAL_25;
        } else if (rate > 0.25f) {
            m_Flag &= ~FLAG_VITAL_25;
            m_pLevelWork[LEVEL_WORK_VITAL_25]->hide();
        }
    } else {
        m_pLevelWork[LEVEL_WORK_NO]->show();
        m_pLevelWork[LEVEL_WORK_MAX]->hide();
    }
    CoreSave.calcVitalMax();
    m_pWork[WORK_VITAL_FRAME]->m_ScaleX = ((f32)CoreSave.getVitalMax() - 100.0f) / 260.0f * 2.6f + 1.0f;
    m_pWork[WORK_HEAT_FRAME]->m_ScaleX = (g_HeatSys.m_HeatGageMax - 120.0f) / 150.0f * 1.25f + 1.0f;
    m_Vital = CoreSave.getVital();
    m_ID.move();
    m_GodID.move();
    m_LevelID.move();
    m_DangerID.move();
    m_Flag &= ~FLAG_HEAT_UP;
}

void cCockPlBar::trans() {
    m_LevelID.trans();
    f32 ang = 0.115f;
    GP_INFO info;
    info.m_Uv[0] = 0.87043f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 0.999999f;
    info.m_Uv[3] = 0.06145f;
    info.m_Flag = GP_INFO::UV_RECT;
    u32 *pTex = IDManager->getCommonTexAddr(ID_TEX_GAME_LEVEL);
    cVec center(46.0f, 394.0f, 0.0f);
    cVec dir(5.0f, 40.0f, 0.0f);
    cMatrix mtx;
    cVec pos[LEVEL_POINT_NUM];
    f32 s[LEVEL_POINT_NUM];
    f32 t[LEVEL_POINT_NUM];
    pos[0] = center;
    s[0] = 0.0f;
    t[0] = 1.0f;
    pos[1] = center + dir;
    s[1] = 0.0f;
    t[1] = 0.0f;
    m_LevelRate = CoreSave.getGameLevelRate();
    ang *= m_LevelRate;
    memset(mtx.m, 0, sizeof(mtx.m));
    mtx.m[0][0] = 1.0f;
    mtx.m[1][1] = 1.0f;
    mtx.m[2][2] = 1.0f;
    mtx.m[3][3] = 1.0f;
    cVec rot(0.0f, 0.0f, ang);
    MtxRotVec(mtx, rot);
    for (int i = 2; i < LEVEL_POINT_NUM; i++) {
        dir *= mtx;
        pos[i].x = dir.x * 0.9f + center.x;
        pos[i].y = dir.y + center.y;
        s[i] = m_LevelRate * ((i - 1.0f) / 31.0f);
        t[i] = 0.0f;
    }
    GP_FAN_WORK *pWork = Gp_draw_fan((f32(*)[4])pos, s, t, LEVEL_POINT_NUM, 0x80808080, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, OT_TYPE_6, 5);
    if (pWork) {
        pWork->test.data = 0x3001D;
    }
    m_ID.trans();
    m_GodID.trans();
    if ((f32)CoreSave.getVital() / (f32)CoreSave.getVitalMax() < 0.2f) {
        m_DangerID.trans();
    }
}

void cCockPlBar::initData() {
    roomInit();
}
