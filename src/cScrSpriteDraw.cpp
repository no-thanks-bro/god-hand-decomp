#include "cScrSpriteDraw.h"
#include "cIDManager.h"
#include "cScrArray.h"
#include "cSubScr.h"
#include "capVu0.h"
#include "display.h"
#include "fpu.h"
#include "gp.h"
#include "objScroll.h"
#include "packet.h"
#include "Sys.h"

/* the characters behind the ten digits. GUESS: the name */
enum { DIGIT_MINUS = -1 };

enum { TIM2_FILE_ID = 0x324D4954 }; /* "TIM2" */

static cScrSpriteDraw ScrSpriteDraw;
cScrSpriteDraw *ScrDraw = &ScrSpriteDraw;

/* a number below zero gives 0 */
static inline u32 toColor(f32 x) {
    return x < 0.0f ? 0 : ftoi(x);
}

cScrArray::cScrArray() {
    m_SpeedRate = 1.0f;
    m_IsDark = 0;
    m_DispSet = 0;
}

void cScrArray::move() {
    if (m_DarkTimeMax > 0) {
        if (m_IsDark) {
            m_DarkTime++;
            if (m_DarkTime >= m_DarkTimeMax) {
                m_DarkTimeMax = 0;
                m_DarkTime = 0;
            }
        } else {
            m_DarkTime--;
            if (m_DarkTime < 0) {
                m_DarkTimeMax = 0;
                m_DarkTime = 0;
            }
        }
    }
}

cObj *cScrArray::SearchScroll(unsigned long name) {
    for (cObj **ppObj = scrArray.begin(); ppObj < scrArray.end(); ppObj++) {
        objScroll *pObj = (objScroll *)*ppObj;
        if (pObj->m_pInfo->m_Name == name) {
            return pObj;
        }
    }
    return 0;
}

void cObjPtrArrayWrapper::turnToCamera() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_SCROLL) {
        return;
    }
    for (cObj **ppObj = begin(); ppObj < end(); ppObj++) {
        ((objScroll *)*ppObj)->turnToCamera();
    }
}

void cScrSpriteDraw::drawInit() {
    m_OfsX = m_OfsY = m_ScaleX = m_ScaleY = m_RateA = m_RateR = m_RateG = m_RateB = 1.0f;
    m_OtNo = 5;
    m_OtType = OT_TYPE_6;
    m_Z = 0xFFFF;
}

void cScrSpriteDraw::drawSprite(int no, u32 color, eSpriteRot rotType, f32 x, f32 y, f32 ang, f32 rate) {
    f32 pos[4][4];
    SPRITE_DATA *pData = &m_pData[no];
    x += m_OfsX;
    y += m_OfsY;
    f32 c = capVu0Cos(ang);
    f32 s = capVu0Sin(ang);
    f32 w2 = pData->m_W * m_ScaleX;
    f32 h2 = pData->m_H * m_ScaleY;
    f32 wx = w2 * c;
    f32 wy = -w2 * s;
    f32 hx = h2 * s;
    f32 hy = h2 * c;
    switch (rotType) {
    case SPRITE_ROT_CENTER:
        w2 = pData->m_W * m_ScaleX * 0.5f;
        h2 = pData->m_H * m_ScaleY * 0.5f;
        wx = w2 * c;
        wy = -w2 * s;
        hx = h2 * s;
        hy = h2 * c;
        pos[0][0] = x - wx - hx;
        pos[0][1] = y - wy - hy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx - hx;
        pos[1][1] = y + wy - hy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx + hx;
        pos[2][1] = y - wy + hy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx + hx;
        pos[3][1] = y + wy + hy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_TOP:
        pos[0][0] = x;
        pos[0][1] = y;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx;
        pos[1][1] = y - wy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - hx;
        pos[2][1] = y + hy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx - hx;
        pos[3][1] = y - wy + hy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_BOTTOM:
        pos[0][0] = x + hx;
        pos[0][1] = y - hy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx + hx;
        pos[1][1] = y - wy - hy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x;
        pos[2][1] = y;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx;
        pos[3][1] = y - wy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_TOP:
        pos[0][0] = x - wx;
        pos[0][1] = y + wy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x;
        pos[1][1] = y;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx - hx;
        pos[2][1] = y + wy + hy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x - hx;
        pos[3][1] = y + hy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_BOTTOM:
        pos[0][0] = x - wx + hx;
        pos[0][1] = y + wy - hy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + hx;
        pos[1][1] = y - hy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx;
        pos[2][1] = y + wy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x;
        pos[3][1] = y;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    }
    for (int i = 0; i < ARRAY_NUM(pos); i++) {
        pos[i][0] = pos[i][0] * rate + DISPLAY_WF * (1.0f - rate) * 0.5f;
    }
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    info.m_Uv[0] = pData->m_U0;
    info.m_Uv[1] = pData->m_V0;
    info.m_Uv[2] = pData->m_U1;
    info.m_Uv[3] = pData->m_V1;
    u32 a = (u32)((color >> 24 & 0xFF) * m_RateA);
    u32 b = (u32)((color >> 16 & 0xFF) * m_RateB);
    u32 g = (u32)((color >> 8 & 0xFF) * m_RateG);
    u32 r = (u32)((color & 0xFF) * m_RateR);
    color = a << 24 | b << 16 | g << 8 | r;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4(pos, color, 1, (u32 *)(m_pTex[pData->m_TexNo] + (u32)m_pTex), STENCIL_COCKPIT_ADDR, 0x1CF0, &info, (eOtType)m_OtType, m_OtNo);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
}

void cScrSpriteDraw::drawTex(u32 tex, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 color) {
    f32 pos[2][4];
    f32 scale = DISPLAY_H / 448.0f;
    x += m_OfsX;
    y = (y + m_OfsY) * scale;
    w *= m_ScaleX;
    h = h * m_ScaleY * scale;
    pos[0][0] = x;
    pos[0][1] = y;
    pos[0][2] = m_Z;
    pos[0][3] = 1.0f;
    pos[1][0] = x + w;
    pos[1][1] = y + h;
    pos[1][2] = m_Z;
    pos[1][3] = 1.0f;
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    info.m_Uv[0] = u0;
    info.m_Uv[1] = v0;
    info.m_Uv[2] = u1;
    info.m_Uv[3] = v1;
    u32 a = (u32)((color >> 24 & 0xFF) * m_RateA);
    u32 b = (u32)((color >> 16 & 0xFF) * m_RateB);
    u32 g = (u32)((color >> 8 & 0xFF) * m_RateG);
    u32 r = (u32)((color & 0xFF) * m_RateR);
    color = a << 24 | b << 16 | g << 8 | r;
    GP_FT4_WORK *p;
    if (*(u32 *)tex == TIM2_FILE_ID) {
        p = Gp_draw_spriteTim2(pos, color, 0, (u32 *)tex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, (eOtType)m_OtType, m_OtNo);
    } else {
        p = Gp_draw_spriteFT4(pos, color, 0, (u32 *)tex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, (eOtType)m_OtType, m_OtNo);
    }
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
}

void cScrSpriteDraw::drawTexRot(u32 *pTex, f32 x, f32 y, f32 w, f32 h, f32 ang, f32 u0, f32 v0, f32 u1, f32 v1, u32 color, f32 rate, eSpriteRot rotType) {
    f32 pos[4][4];
    if (!pTex) {
        return;
    }
    x += m_OfsX;
    y += m_OfsY;
    f32 c = capVu0Cos(ang);
    f32 s = capVu0Sin(ang);
    f32 w2 = w * m_ScaleX;
    f32 h2 = h * m_ScaleY;
    f32 wx = w2 * c;
    f32 wy = -w2 * s;
    f32 hx = h2 * s;
    f32 hy = h2 * c;
    switch (rotType) {
    case SPRITE_ROT_CENTER:
        wx *= 0.5f;
        wy *= 0.5f;
        hx *= 0.5f;
        hy *= 0.5f;
        pos[0][0] = x - wx + hx;
        pos[0][1] = y + wy - hy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx + hx;
        pos[1][1] = y - wy - hy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx - hx;
        pos[2][1] = y + wy + hy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx - hx;
        pos[3][1] = y - wy + hy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_TOP:
        pos[0][0] = x;
        pos[0][1] = y;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx;
        pos[1][1] = y - wy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - hx;
        pos[2][1] = y + hy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx - hx;
        pos[3][1] = y - wy + hy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_BOTTOM:
        pos[0][0] = x + hx;
        pos[0][1] = y - hy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx + hx;
        pos[1][1] = y - wy - hy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x;
        pos[2][1] = y;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx;
        pos[3][1] = y - wy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_TOP:
        pos[0][0] = x - wx;
        pos[0][1] = y + wy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x;
        pos[1][1] = y;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx - hx;
        pos[2][1] = y + wy + hy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x - hx;
        pos[3][1] = y + hy;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_BOTTOM:
        pos[0][0] = x - wx + hx;
        pos[0][1] = y + wy - hy;
        pos[0][2] = m_Z;
        pos[0][3] = 1.0f;
        pos[1][0] = x + hx;
        pos[1][1] = y - hy;
        pos[1][2] = m_Z;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx;
        pos[2][1] = y + wy;
        pos[2][2] = m_Z;
        pos[2][3] = 1.0f;
        pos[3][0] = x;
        pos[3][1] = y;
        pos[3][2] = m_Z;
        pos[3][3] = 1.0f;
        break;
    }
    for (int i = 0; i < ARRAY_NUM(pos); i++) {
        pos[i][0] = pos[i][0] * rate + DISPLAY_WF * (1.0f - rate) * 0.5f;
    }
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    info.m_Uv[0] = u0;
    info.m_Uv[1] = v0;
    info.m_Uv[2] = u1;
    info.m_Uv[3] = v1;
    u32 a = toColor((color >> 24 & 0xFF) * m_RateA);
    u32 b = toColor((color >> 16 & 0xFF) * m_RateB);
    u32 g = toColor((color >> 8 & 0xFF) * m_RateG);
    u32 r = toColor((color & 0xFF) * m_RateR);
    color = a << 24 | b << 16 | g << 8 | r;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4(pos, color, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, (eOtType)m_OtType, m_OtNo);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
}

void cScrSpriteDraw::drawTexCenter(u32 *pTex, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 color) {
    drawTex((u32)pTex, x - w * m_ScaleX * 0.5f, y - h * m_ScaleY * 0.5f, w, h, u0, v0, u1, v1, color);
}

void cScrSpriteDraw::drawPolyF(f32 x, f32 y, f32 w, f32 h, u32 color) {
    f32 pos[4][4];
    f32 scale = DISPLAY_H / 448.0f;
    x += m_OfsX;
    y = (y + m_OfsY) * scale;
    w *= m_ScaleX;
    h *= m_ScaleY * DISPLAY_H / 448.0f;
    pos[0][0] = x;
    pos[0][1] = y;
    pos[0][2] = m_Z;
    pos[0][3] = 1.0f;
    pos[1][0] = x;
    pos[1][1] = y + h;
    pos[1][2] = m_Z;
    pos[1][3] = 1.0f;
    pos[2][0] = x + w;
    pos[2][1] = y;
    pos[2][2] = m_Z;
    pos[2][3] = 1.0f;
    pos[3][0] = x + w;
    pos[3][1] = y + h;
    pos[3][2] = m_Z;
    pos[3][3] = 1.0f;
    u32 a = (u32)((color >> 24 & 0xFF) * m_RateA);
    u32 b = (u32)((color >> 16 & 0xFF) * m_RateB);
    u32 g = (u32)((color >> 8 & 0xFF) * m_RateG);
    u32 r = (u32)((color & 0xFF) * m_RateR);
    color = a << 24 | b << 16 | g << 8 | r;
    u32 colors[4];
    colors[0] = colors[1] = colors[2] = colors[3] = color;
    GP_G4_WORK *p = (GP_G4_WORK *)Gp_draw_polyG4(pos, colors, 1, (eOtType)m_OtType, m_OtNo);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
}

void cScrSpriteDraw::drawRectLine(f32 x, f32 y, f32 w, f32 h, f32 ang, u32 color, f32 rate, eSpriteRot rotType) {
    f32 pos[4][4];
    x += m_OfsX;
    y += m_OfsY;
    f32 c = capVu0Cos(ang);
    f32 s = capVu0Sin(ang);
    f32 wx = w * c;
    f32 wy = -w * s;
    f32 hx = h * s;
    f32 hy = h * c;
    switch (rotType) {
    case SPRITE_ROT_CENTER:
        wx *= 0.5f;
        wy *= 0.5f;
        hx *= 0.5f;
        hy *= 0.5f;
        pos[0][0] = x - wx + hx;
        pos[0][1] = y + wy - hy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx + hx;
        pos[1][1] = y - wy - hy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[3][0] = x - wx - hx;
        pos[3][1] = y + wy + hy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        pos[2][0] = x + wx - hx;
        pos[2][1] = y - wy + hy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_TOP:
        pos[0][0] = x;
        pos[0][1] = y;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx;
        pos[1][1] = y - wy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[3][0] = x - hx;
        pos[3][1] = y + hy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        pos[2][0] = x + wx - hx;
        pos[2][1] = y - wy + hy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_BOTTOM:
        pos[0][0] = x + hx;
        pos[0][1] = y - hy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx + hx;
        pos[1][1] = y - wy - hy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[3][0] = x;
        pos[3][1] = y;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        pos[2][0] = x + wx;
        pos[2][1] = y - wy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_TOP:
        pos[0][0] = x - wx;
        pos[0][1] = y + wy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x;
        pos[1][1] = y;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[3][0] = x - wx - hx;
        pos[3][1] = y + wy + hy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        pos[2][0] = x - hx;
        pos[2][1] = y + hy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_BOTTOM:
        pos[0][0] = x - wx + hx;
        pos[0][1] = y + wy - hy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + hx;
        pos[1][1] = y - hy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[3][0] = x - wx;
        pos[3][1] = y + wy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        pos[2][0] = x;
        pos[2][1] = y;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        break;
    }
    f32 old[4]; /* not used */
    old = pos[0];
    for (int i = 0; i < ARRAY_NUM(pos); i++) {
        pos[i][0] = pos[i][0] * rate + DISPLAY_WF * (1.0f - rate) * 0.5f;
    }
    u32 a = (u32)((color >> 24 & 0xFF) * m_RateA);
    u32 b = (u32)((color >> 16 & 0xFF) * m_RateB);
    u32 g = (u32)((color >> 8 & 0xFF) * m_RateG);
    u32 r = (u32)((color & 0xFF) * m_RateR);
    color = a << 24 | b << 16 | g << 8 | r;
    Draw_Line_sc(pos, 4, color, true);
}

void cScrSpriteDraw::drawDigit(int no, f32 x, f32 y, f32 w, f32 h, u32 color, s16 texNo, u16 data) {
    u32 *pTex;
    if (texNo == 0) {
        pTex = IDManager->getTexAddr(ID_DATA_COMMON, 28);
    } else {
        pTex = IDManager->getTexAddr((eIdData)data, texNo + 1);
    }
    if (!pTex) {
        pTex = IDManager->getTexAddr(ID_DATA_COMMON, 28);
    }
    switch (no) {
    case 0:
        drawTexCenter(pTex, x, y, w, h, 0.0f, 0.0f, 0.25f, 0.25f, color);
        break;
    case 1:
        drawTexCenter(pTex, x, y, w, h, 0.25f, 0.0f, 0.5f, 0.25f, color);
        break;
    case 2:
        drawTexCenter(pTex, x, y, w, h, 0.5f, 0.0f, 0.75f, 0.25f, color);
        break;
    case 3:
        drawTexCenter(pTex, x, y, w, h, 0.75f, 0.0f, 1.0f, 0.25f, color);
        break;
    case 4:
        drawTexCenter(pTex, x, y, w, h, 0.0f, 0.25f, 0.25f, 0.5f, color);
        break;
    case 5:
        drawTexCenter(pTex, x, y, w, h, 0.25f, 0.25f, 0.5f, 0.5f, color);
        break;
    case 6:
        drawTexCenter(pTex, x, y, w, h, 0.5f, 0.25f, 0.75f, 0.5f, color);
        break;
    case 7:
        drawTexCenter(pTex, x, y, w, h, 0.75f, 0.25f, 1.0f, 0.5f, color);
        break;
    case 8:
        drawTexCenter(pTex, x, y, w, h, 0.0f, 0.5f, 0.25f, 0.75f, color);
        break;
    case 9:
        drawTexCenter(pTex, x, y, w, h, 0.25f, 0.5f, 0.5f, 0.75f, color);
        break;
    case DIGIT_MINUS:
        drawTexCenter(pTex, x, y, w, h, 0.5f, 0.75f, 0.75f, 1.0f, color);
        break;
    case -2:
        drawTexCenter(pTex, x, y, w, h, 0.5f, 0.5f, 0.75f, 0.75f, color);
        break;
    case -3:
        drawTexCenter(pTex, x, y, w, h, 0.75f, 0.5f, 1.0f, 0.75f, color);
        break;
    default:
        drawTexCenter(pTex, x, y, w, h, 0.75f, 0.5f, 1.0f, 0.75f, color);
        break;
    }
}

void cScrSpriteDraw::drawNumber(u32 digitNum, int num, f32 x, f32 y, f32 w, f32 h, u32 color, int isZero, int posType, s16 texNo, u16 data, f32 space) {
    u32 maxLen = digitNum ? (digitNum >= 10 ? 9 : digitNum) : 1;
    int max = 1;
    for (u32 i = 0; i < maxLen; i++) {
        max *= 10;
    }
    num = num >= max ? max - 1 : num;
    bool isMinus = false;
    if (num < 0) {
        num = -num;
        isMinus = true;
    }
    u32 len = 0;
    s8 d9, d8, d7, d6, d5, d4, d3, d2, d1;
    if (num >= 0) {
        d9 = num / 100000000;
        d8 = num % 100000000 / 10000000;
        d7 = num % 10000000 / 1000000;
        d6 = num % 1000000 / 100000;
        d5 = num % 100000 / 10000;
        d4 = num % 10000 / 1000;
        d3 = num % 1000 / 100;
        d2 = num % 100 / 10;
        d1 = num % 10;
        if (isZero == 0) {
            if (d9 != 0) {
                len = 9;
            } else if (d8 != 0) {
                len = 8;
            } else if (d7 != 0) {
                len = 7;
            } else if (d6 != 0) {
                len = 6;
            } else if (d5 != 0) {
                len = 5;
            } else if (d4 != 0) {
                len = 4;
            } else if (d3 != 0) {
                len = 3;
            } else if (d2 != 0) {
                len = 2;
            } else if (d1 != 0) {
                len = 1;
            } else {
                len = 1;
            }
        } else {
            len = maxLen;
        }
    } else {
        d9 = num;
        d8 = num;
        d7 = num;
        d6 = num;
        d5 = num;
        d4 = num;
        d3 = num;
        d2 = num;
        d1 = num;
    }
    f32 posX = x;
    f32 posY = y;
    switch (posType) {
    case SPRITE_ROT_CENTER:
        posX = x - w * (len * 0.5f - 0.5f);
        posY = y;
        break;
    case SPRITE_ROT_RIGHT_BOTTOM:
        posX = x - (w + space) * (len - 0.5f);
        posY = y - h * 0.5f;
        break;
    case SPRITE_ROT_RIGHT_TOP:
        posX = x - (w + space) * (len - 0.5f);
        posY = y + h * 0.5f;
        break;
    case SPRITE_ROT_LEFT_BOTTOM:
        posX = x + w * 0.5f;
        posY = y - h * 0.5f;
        break;
    case SPRITE_ROT_LEFT_TOP:
        posX = x + w * 0.5f;
        posY = y + h * 0.5f;
        break;
    }
    u8 no = 0;
    if (isMinus) {
        drawDigit(DIGIT_MINUS, posX + (w + space) * -1.0f, posY, w, h, color, texNo, data);
    }
    switch (len) {
    case 9:
        if (num >= 100000000 || isZero != 0) {
            drawDigit(d9, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 8:
        if (num >= 10000000 || isZero != 0) {
            drawDigit(d8, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 7:
        if (num >= 1000000 || isZero != 0) {
            drawDigit(d7, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 6:
        if (num >= 100000 || isZero != 0) {
            drawDigit(d6, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 5:
        if (num >= 10000 || isZero != 0) {
            drawDigit(d5, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 4:
        if (num >= 1000 || isZero != 0) {
            drawDigit(d4, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 3:
        if (num >= 100 || isZero != 0) {
            drawDigit(d3, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 2:
        if (num >= 10 || isZero != 0) {
            drawDigit(d2, posX + (w + space) * no++, posY, w, h, color, texNo, data);
        }
    case 1:
        drawDigit(d1, posX + (w + space) * no, posY, w, h, color, texNo, data);
        break;
    }
}

void cScrSpriteDraw::clearZ(eOtType type, u32 no) {
    GP_INFO info;
    info.m_Flag = GP_INFO::TEST;
    info.m_Test = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_NEVER, 0, 2, 0, 0, 1, SCE_GS_ZALWAYS);
    f32 pos[4][4];
    pos[0][0] = 0.0f;
    pos[0][1] = 0.0f;
    pos[0][2] = 0.0f;
    pos[0][3] = 1.0f;
    pos[1][0] = 512.0f;
    pos[1][1] = 0.0f;
    pos[1][2] = 0.0f;
    pos[1][3] = 1.0f;
    pos[2][0] = 0.0f;
    pos[2][1] = 448.0f;
    pos[2][2] = 0.0f;
    pos[2][3] = 1.0f;
    pos[3][0] = 512.0f;
    pos[3][1] = 448.0f;
    pos[3][2] = 0.0f;
    pos[3][3] = 1.0f;
    Gp_draw_poly4(pos, 0x80808080, 1, &info, type, no);
}

void drawTexRot(u32 *pTex, f32 x, f32 y, f32 w, f32 h, f32 ang, f32 u0, f32 v0, f32 u1, f32 v1, u32 color, f32 rate, eSpriteRot rotType, eOtType otType, u32 otNo) {
    f32 pos[4][4];
    f32 c = capVu0Cos(ang);
    f32 s = capVu0Sin(ang);
    f32 wx = w * c;
    f32 wy = -w * s;
    f32 hx = h * s;
    f32 hy = h * c;
    switch (rotType) {
    case SPRITE_ROT_CENTER:
        wx *= 0.5f;
        wy *= 0.5f;
        hx *= 0.5f;
        hy *= 0.5f;
        pos[0][0] = x - wx + hx;
        pos[0][1] = y + wy - hy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx + hx;
        pos[1][1] = y - wy - hy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx - hx;
        pos[2][1] = y + wy + hy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx - hx;
        pos[3][1] = y - wy + hy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_TOP:
        pos[0][0] = x;
        pos[0][1] = y;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx;
        pos[1][1] = y - wy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[2][0] = x - hx;
        pos[2][1] = y + hy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx - hx;
        pos[3][1] = y - wy + hy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_LEFT_BOTTOM:
        pos[0][0] = x + hx;
        pos[0][1] = y - hy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + wx + hx;
        pos[1][1] = y - wy - hy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[2][0] = x;
        pos[2][1] = y;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        pos[3][0] = x + wx;
        pos[3][1] = y - wy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_TOP:
        pos[0][0] = x - wx;
        pos[0][1] = y + wy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x;
        pos[1][1] = y;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx - hx;
        pos[2][1] = y + wy + hy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        pos[3][0] = x - hx;
        pos[3][1] = y + hy;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_BOTTOM:
        pos[0][0] = x - wx + hx;
        pos[0][1] = y + wy - hy;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = x + hx;
        pos[1][1] = y - hy;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[2][0] = x - wx;
        pos[2][1] = y + wy;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        pos[3][0] = x;
        pos[3][1] = y;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        break;
    }
    for (int i = 0; i < ARRAY_NUM(pos); i++) {
        pos[i][0] = pos[i][0] * rate + DISPLAY_WF * (1.0f - rate) * 0.5f;
    }
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    info.m_Uv[0] = u0;
    info.m_Uv[1] = v0;
    info.m_Uv[2] = u1;
    info.m_Uv[3] = v1;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4(pos, color, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, otType, otNo);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
}
