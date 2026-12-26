#include "cCockPlBar.h"
#include "cCoreSave.h"
#include "cHeatSys.h"
#include "include_asm.h"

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
    field_0x180 = 0.0f;
    m_Level = CoreSave.getGameLevel();
    if (m_Level == 4) {
        m_Level = 3;
    } else if (m_Level == 5) {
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

INCLUDE_ASM(move__10cCockPlBar);

INCLUDE_ASM(trans__10cCockPlBar);

void cCockPlBar::initData() {
    roomInit();
}
