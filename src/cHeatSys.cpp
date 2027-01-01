#include <new>
#include "cHeatSys.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cPlBase.h"
#include "espSys.h"
#include "Sys.h"

cHeatSys g_HeatSys;

cHeatSys::cHeatSys() {
    m_HeatGageMax = 0.0f;
    m_HeatGage = 0.0f;
    m_HeatLvGage = 0.0f;
    m_HeatGageMin = 0.0f;
    m_HeatLv = 0;
    m_HeatMode = 0;
}

cHeatSys::~cHeatSys() {
}

void cHeatSys::Initialize() {
    m_HeatGageMax = 0.0f;
    m_HeatGage = 0.0f;
    m_HeatLvGage = 0.0f;
    m_HeatGageMin = 0.0f;
    m_HeatLv = 0;
    g_HeatSys.SetHeatGageMax(120.0f);
    g_HeatSys.SetHeatGage(0.0f);
    g_HeatSys.SetHeatLvGage(120.0f);
}

void cHeatSys::AddHeatGage(f32 value, u32 force) {
    f32 old = m_HeatGage;
    if (!force && m_HeatMode && value > 0.0f) {
        return;
    }
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) && CoreSave.getGameDifficulty() == DIFFICULTY_EASY) {
        value *= 1.25f;
    }
    if (value >= 120.0f) {
        Cockpit->m_PlBar.m_Flag |= cCockPlBar::FLAG_HEAT_UP;
    }
    if (Sys.m_RoomNo == 0x801) {
        value *= 1.25f;
    }
    m_HeatGage += value;
    if (m_HeatGage > m_HeatGageMax) {
        m_HeatGage = m_HeatGageMax;
    }
    if (value > 0.0f) {
        m_HeatGageMin += m_HeatGage - old;
        if (m_HeatGageMin > m_HeatGageMax) {
            m_HeatGageMin = m_HeatGageMax;
        }
    }
    UpdateHeatLv();
}

int cHeatSys::SubHeatGage(f32 value, u32 isCkEmpty) {
    m_HeatGage -= value;
    if (m_HeatGage < m_HeatGageMin) {
        m_HeatGage = m_HeatGageMin;
    }
    UpdateHeatLv();
    if (isCkEmpty && m_HeatGage <= m_HeatGageMin) {
        m_HeatGage = m_HeatGageMin;
        return 1;
    }
    return 0;
}

void cHeatSys::UpdateHeatLv() {
    f32 rate = GetHeatGageRate();
    if (rate < 0.5f) {
        m_HeatLv = 0;
    } else if (rate <= 0.75f) {
        m_HeatLv = 1;
    } else {
        m_HeatLv = 2;
    }
}

int cHeatSys::GetHeatLv() {
    if (m_HeatGage < m_HeatLvGage) {
        m_HeatLv = 0;
    } else {
        m_HeatLv = 1;
    }
    return m_HeatLv;
}

void cHeatSys::SetHeatGageMax(f32 value) {
    m_HeatGageMax = CoreSave.getTensionItem() * 30 + 120;
    if (m_HeatGage > m_HeatGageMax) {
        m_HeatGage = m_HeatGageMax;
    }
    UpdateHeatLv();
}

void cHeatSys::SetHeatGage(f32 value) {
    if (value > m_HeatGageMax) {
        m_HeatGage = m_HeatGageMax;
    } else {
        m_HeatGage = value;
    }
    UpdateHeatLv();
}

void cHeatSys::SetHeatLvGage(f32 value) {
    m_HeatLvGage = value;
}

f32 cHeatSys::GetHeatGageRate() {
    f32 rate = 0.0f;
    if (m_HeatGageMax != 0.0f) {
        rate = m_HeatGage / m_HeatGageMax;
    }
    return rate;
}

void cHeatSys::SetHeatMode(u8 mode) {
    m_HeatMode = mode;
    m_HeatGageMin = m_HeatGage - m_HeatLvGage;
    if (m_HeatGageMin < 0.0f) {
        m_HeatGageMin = 0.0f;
    }
    if (mode) {
        KillEffect(Getplayer(), 3, eEspEraseMode_Both);
    }
}

f32 cHeatSys::GetHeatGageMin() {
    return m_HeatGageMin;
}
