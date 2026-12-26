#include "esp01.h"
#include "cObj.h"
#include "capVu0.h"
#include "include_asm.h"

INCLUDE_ASM(func_002E0AD8);

INCLUDE_ASM(func_002E0AE0);

INCLUDE_ASM(func_002E0B18);

INCLUDE_ASM(func_002E0B78);

INCLUDE_ASM(func_002E0C80);

INCLUDE_ASM(printf__FiiiiiiPCce);

INCLUDE_ASM(printf__FiiiiPCce);

INCLUDE_ASM(DebugPrintf__FssiPCce);

INCLUDE_ASM(func_002E0F18);

INCLUDE_ASM(func_002E12D8);

INCLUDE_ASM(func_002E1348);

INCLUDE_ASM(Moji_size_set__FUcUc);

INCLUDE_ASM(func_002E1468);

INCLUDE_ASM(ESHermite__5ESLibfffff);

INCLUDE_ASM(ESCatMullRom__5ESLibfffff);

esp01::~esp01() {
}

int esp01::setup(tagEFF_PARAM *pParam) {
    m_CornerRate[0] = m_pEst->m_ParamF[0];
    m_CornerRate[1] = m_pEst->m_ParamF[1];
    m_CornerRate[2] = m_pEst->m_ParamF[2];
    m_CornerRate[3] = m_pEst->m_ParamF[3];
    m_IsCornerAlpha = m_pEst->m_ParamI[0];
    return 1;
}

void esp01::update() {
    espBase::update();
}

void esp01::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB) {
        if (!(m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_BEHIND)) {
            draw();
        }
        cVec scale = getLocalScale();
        u8 blendId = m_BlendId;
        void *pTim2 = m_pTim2;
        ESP_COLOR color = m_Color;
        cVec subScale = scale;
        f32 rate = m_pEst->m_SubScale;
        if (m_pEst->m_SubFlickSpeed) {
            rate += capVu0Sin(m_SubFlickAng) * m_pEst->m_SubFlick * (20.0f / 255.0f);
        }
        f32 size = rate * 0.05f + 1.0f;
        subScale.x *= size;
        subScale.y *= size;
        setLocalScale(subScale);
        m_BlendId = m_pEst->m_SubBlendId;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_TIM2) {
            m_pTim2 = m_pTim2Sub;
        }
        f32 r;
        f32 g;
        f32 b;
        f32 a;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_COLOR) {
            b = r = g = 1.0f;
        } else {
            r = color.r;
            g = color.g;
            b = color.b;
        }
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_ALPHA) {
            a = 1.0f;
        } else {
            a = color.a;
        }
        m_Color.r = m_pEst->m_SubColor[0] * (1.0f / 255.0f) * r;
        m_Color.g = m_pEst->m_SubColor[1] * (1.0f / 255.0f) * g;
        m_Color.b = m_pEst->m_SubColor[2] * (1.0f / 255.0f) * b;
        if (m_pEst->m_SubColor[3] == 0) {
            m_Color.a = a;
        } else {
            m_Color.a = a * m_pEst->m_SubColor[3] * (1.0f / 255.0f);
        }
        draw();
        setLocalScale(scale);
        m_Color = color;
        m_BlendId = blendId;
        m_pTim2 = pTim2;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_BEHIND) {
            draw();
        }
    } else {
        draw();
    }
}

INCLUDE_ASM(draw__5esp01);
