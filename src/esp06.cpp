#include "esp06.h"
#include "alphaReg.h"
#include "display.h"
#include "espPacket.h"
#include "gp.h"
#include "math.h"

/* the small pictures in the memory of the GS */
enum {
    GLOW_W = 128,
    GLOW_H = 112,
    GLOW_ADDR = 0x3900,
    GLOW_ADDR_BLUR_X = 0x3A00,
    GLOW_ADDR_BLUR_XY = 0x3B00,
    GLOW_PRIM = SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST
};

enum {
    WEIGHT_MAX = 32,
    WEIGHT_USUAL = 25
};

static int s_Offset[WEIGHT_MAX]; /* how far each copy is moved */
static f32 s_Weight[WEIGHT_MAX]; /* how strong it is, all together 1 */

/* GUESS: the names of all below */
struct GLOW_QUAD {
    u64 tag;
    u64 regs;
    u64 prim;
    u64 tex0;
    struct {
        u64 uv;
        u64 rgbaq;
        u64 xyz;
    } vertex[4];
};

struct GLOW_SPRITE {
    u64 tag;
    u64 regs;
    u64 prim;
    u64 rgbaq;
    u64 xyz[2];
};

struct GLOW_END {
    u64 tag;
    u64 regs;
};

/* the registers of the two in order, four bits for each */
#define GLOW_QUAD_REGS 0x513513D13D1360
#define GLOW_SPRITE_REGS 0x5510

inline int calcGsX(int x) { return (x - DisplayW() / 2) * 16; }
inline int calcGsY(int y) { return (y - DisplayH() / 2) * 16; }
#define SCREEN_XYZ(x, y, z) SCE_GS_SET_XYZ(calcGsX(x), calcGsY(y), z)
#define TEXEL_UV(u, v) SCE_GS_SET_UV((u) * 16 + 8, (v) * 16 + 8)

/* the tag that ends a packet of the GIF */
#define PUT_END(p, pEnd)                                                                                   \
    {                                                                                                      \
        pEnd = (GLOW_END *)p;                                                                              \
        p += sizeof(GLOW_END) / sizeof(u64);                                                               \
        pEnd->tag = SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_REGLIST, 0);                                       \
        pEnd->regs = 0;                                                                                    \
    }

/* A picture in the rectangle x0, y0 to x1, y1 of the screen, u0, v0 to u1, v1 of the texture. */
#define PUT_QUAD(p, pQuad, pEnd, primitive, texture, x0, y0, x1, y1, u0, v0, u1, v1, r, g, b)              \
    {                                                                                                      \
        *p++ = 0;                                                                                          \
        *p++ = VIF1_PAIR(VIF1_FLUSH, VIF1_DIRECT | 9);                                                     \
        pQuad = (GLOW_QUAD *)p;                                                                            \
        p += sizeof(GLOW_QUAD) / sizeof(u64);                                                              \
        pQuad->tag = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 14);                                     \
        pQuad->regs = GLOW_QUAD_REGS;                                                                    \
        pQuad->prim = primitive;                                                                           \
        pQuad->tex0 = texture;                                                                             \
        u32 red = (u8)(r);                                                                                 \
        u32 green = (u8)(g);                                                                               \
        u32 blue = (u8)(b);                                                                                \
        u64 rgbaq = SCE_GS_SET_RGBAQ(red, green, blue, 0x80, PACKET_Q_ONE);                                \
        pQuad->vertex[0].rgbaq = rgbaq;                                                                    \
        pQuad->vertex[1].rgbaq = rgbaq;                                                                    \
        pQuad->vertex[2].rgbaq = rgbaq;                                                                    \
        pQuad->vertex[3].rgbaq = rgbaq;                                                                    \
        pQuad->vertex[0].xyz = SCREEN_XYZ((s16)(x0) + 0x800, (s16)(y0) + 0x800, 0);                        \
        pQuad->vertex[1].xyz = SCREEN_XYZ((s16)(x1) + 0x800, (s16)(y0) + 0x800, 0);                        \
        pQuad->vertex[2].xyz = SCREEN_XYZ((s16)(x0) + 0x800, (s16)(y1) + 0x800, 0);                        \
        pQuad->vertex[3].xyz = SCREEN_XYZ((s16)(x1) + 0x800, (s16)(y1) + 0x800, 0);                        \
        pQuad->vertex[0].uv = TEXEL_UV((u16)(u0), (u16)(v0));                                              \
        pQuad->vertex[1].uv = TEXEL_UV((u16)(u1), (u16)(v0));                                              \
        pQuad->vertex[2].uv = TEXEL_UV((u16)(u0), (u16)(v1));                                              \
        pQuad->vertex[3].uv = TEXEL_UV((u16)(u1), (u16)(v1));                                              \
        PUT_END(p, pEnd);                                                                                  \
    }

void esp06::calcWeight(f32 dispersion) {
    f32 sum = 0.0f;
    u32 i;
    for (i = 0; i < m_Num; i++) {
        f32 weight = expf(-0.5f * (i * i) / dispersion);
        s_Weight[i] = weight;
        sum += i == 0 ? s_Weight[0] : weight * 2.0f;
    }
    for (i = 0; i < m_Num; i++) {
        s_Weight[i] /= sum;
    }
}

void esp06::calcOffset(f32 step) {
    f32 offset = 0.0f;
    s_Offset[0] = 0;
    for (u32 i = 1; i < m_Num; i++) {
        if ((i & 1) == 0) {
            s_Offset[i] = (int)-offset;
        } else {
            s_Offset[i] = (int)offset;
            offset += step;
        }
    }
}

esp06::esp06() {
}

int esp06::setup(tagEFF_PARAM *pParam) {
    m_IsCompare = m_pEst->m_ParamI[0];
    m_Num = m_pEst->m_ParamI[1];
    m_Dispersion = m_pEst->m_ParamF[0];
    m_Step = m_pEst->m_ParamF[1];
    if ((int)m_Num <= 0) {
        m_Num = WEIGHT_USUAL;
    }
    if ((int)m_Num > WEIGHT_MAX) {
        m_Num = WEIGHT_MAX;
    }
    if (m_Dispersion != 0.0f) {
        calcWeight(m_Dispersion * m_Dispersion);
    } else {
        calcWeight(25.0f);
    }
    if (m_Step != 0.0f) {
        calcOffset(m_Step);
    } else {
        calcOffset(1.0f);
    }
    return 1;
}

void esp06::update() {
    espBase::update();
}

void esp06::Trans() {
    if (!(m_Flag & FLAG_HIDE)) {
        clearBuffer(OT_TYPE_4, 12, BUFFER_BLUR_XY);
        clearBuffer(OT_TYPE_4, 12, BUFFER_BLUR_X);
        clearBuffer(OT_TYPE_4, 12, BUFFER_SMALL);
        copyScreen(OT_TYPE_4, 11);
        blur(10, GLOW_ADDR_BLUR_XY, GLOW_ADDR_BLUR_X, 0, 1);
        blur(10, GLOW_ADDR_BLUR_X, GLOW_ADDR, 1, 0);
        drawGlow(OT_TYPE_4, 9, 1);
    }
}

void esp06::blur(int no, u32 dst, u32 src, int isX, int isY) {
    int i;
    f32 scale = 256.0f;
    int w = GLOW_W;
    int h = GLOW_H;
    u64 *p = (u64 *)Gp_alloc(0x1050);
    if (p == 0) {
        return;
    }
    u64 *pTop = p;
    GLOW_QUAD *pQuad;
    GLOW_END *pEnd;
    PUT_START(p, 4);
    PUT_REG(p, SCE_GS_SET_FRAME(dst >> 5, GLOW_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
    PUT_REG(p, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_1);
    if (isX) {
        for (i = 0; i < WEIGHT_USUAL; i++) {
            int y0 = 0;
            int y1 = h;
            int v0 = 0;
            int v1 = h;
            int x0 = s_Offset[i];
            int x1 = x0 + w - 1;
            int u0;
            int u1;
            if (x0 < 0) {
                u0 = -x0;
                u1 = w - 1;
                x0 = 0;
            } else {
                u0 = 0;
                u1 = GLOW_W - 1 - x0;
                x1 = w - 1;
            }
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), x0, y0, x1, y1, u0, v0, u1, v1,
                    s_Weight[i] * scale, s_Weight[i] * scale, s_Weight[i] * scale);
        }
    } else if (isY) {
        for (i = 0; i < WEIGHT_USUAL; i++) {
            int x0 = 0;
            int x1 = w - 1;
            int u0 = 0;
            int u1 = w - 1;
            int y0 = s_Offset[i];
            int y1 = y0 + h;
            int v0;
            int v1;
            if (y0 < 0) {
                v0 = -y0;
                v1 = h;
                y0 = 0;
            } else {
                v0 = 0;
                v1 = GLOW_H - y0;
                y1 = h;
            }
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), x0, y0, x1, y1, u0, v0, u1, v1,
                    s_Weight[i] * scale, s_Weight[i] * scale, s_Weight[i] * scale);
        }
    }
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(OT_TYPE_4, no, pTop, 0);
}

void esp06::copyScreen(eOtType type, int no) {
    u64 *pTop = (u64 *)Gp_alloc(0x150);
    if (pTop == 0) {
        return;
    }
    u64 *p = pTop;
    GLOW_QUAD *pQuad;
    GLOW_END *pEnd;
    PUT_START(p, 4);
    PUT_REG(p, SCE_GS_SET_FRAME(GLOW_ADDR >> 5, GLOW_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
    PUT_REG(p, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    PUT_REG(p, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0x80, 0, 0, 0, 1, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80), SCE_GS_ALPHA_1);
    PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(DISP_TEX_ADDR, 8, SCE_GS_PSMCT32, 9, 9, 1, 0, 0, 0, 0, 0, 1), 0, 0, GLOW_W - 1, GLOW_H, 0, 0, DisplayW(), DisplayH(), 0x80, 0x80,
            0x80);
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(type, no, pTop, 0);
}

void esp06::drawGlow(eOtType type, int no, int isBlurred) {
    u32 addr;
    u32 addr2;
    int size = 0x15; /* of the packet, in units of 16 bytes */
    if (m_IsCompare) {
        addr = GLOW_ADDR_BLUR_XY;
        addr2 = GLOW_ADDR;
        size = 0x1F;
    } else {
        addr = isBlurred ? GLOW_ADDR_BLUR_XY : GLOW_ADDR;
        addr2 = 0;
    }
    u64 color = (u8)(m_Color.a * 128.0f);
    u64 *p = (u64 *)Gp_alloc(size * 16);
    u64 *pTop = p;
    if (p == 0) {
        return;
    }
    GLOW_QUAD *pQuad;
    GLOW_END *pEnd;
    PUT_START(p, 4);
    *p++ = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DisplayW() / 64, SCE_GS_PSMCT32, 0xFF000000);
    PUT(p, SCE_GS_FRAME_1);
    PUT_REG(p, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    PUT_REG(p, SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GEQUAL, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
    putAlphaReg(p, BLEND_ADD_FULL);
    if (m_IsCompare == 0) {
        PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(addr, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), 0, 0, DisplayW(), DisplayH(), 0, 0, GLOW_W - 1, GLOW_H,
                color, color, color);
    } else {
        PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(addr, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), 0, (int)(DisplayH() - 224.0f), DisplayW() / 2, DisplayH(), 0, 0,
                GLOW_W - 1, GLOW_H, color, color, color);
        PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM & ~SCE_GS_PRIM_ABE, SCE_GS_SET_TEX0(addr2, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), 0, 0, DisplayW() / 2, 224, 0, 0, GLOW_W - 1, GLOW_H,
                color, color, color);
    }
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(type, no, pTop, 0);
}

void esp06::clearBuffer(eOtType type, int no, int buffer) {
    u32 addr;
    u32 r;
    u32 g;
    u32 b;
    int size;
    switch (buffer) {
    default:
        addr = GLOW_ADDR;
        r = g = b = 0;
        size = 0x10;
        break;
    case BUFFER_BLUR_X:
        addr = GLOW_ADDR_BLUR_X;
        r = g = b = 0;
        size = 0x10;
        break;
    case BUFFER_BLUR_XY:
        addr = GLOW_ADDR_BLUR_XY;
        r = g = b = 0;
        size = 0x10;
        break;
    }
    u64 *pTop = (u64 *)Gp_alloc(size * 16);
    if (pTop == 0) {
        return;
    }
    u64 *p = pTop;
    GLOW_END *pEnd;
    PUT_START(p, 4);
    PUT_REG(p, SCE_GS_SET_FRAME((addr >> 5), GLOW_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
    PUT_REG(p, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    PUT(p, 0);
    PUT(p, VIF1_PAIR(VIF1_NOP, VIF1_DIRECT | 4));
    GLOW_SPRITE *pSprite = (GLOW_SPRITE *)p;
    p += sizeof(GLOW_SPRITE) / sizeof(u64);
    pSprite->tag = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 4);
    pSprite->regs = GLOW_SPRITE_REGS;
    pSprite->prim = SCE_GS_PRIM_SPRITE;
    pSprite->rgbaq = SCE_GS_SET_RGBAQ((u8)r, (u8)g, (u8)b, 0, PACKET_Q_ONE);
    pSprite->xyz[0] = SCREEN_XYZ(0x800, 0x800, 0xFFFF);
    pSprite->xyz[1] = SCREEN_XYZ(0x800 + 128, 0x800 + 128, 0xFFFF);
    PUT_END(p, pEnd);
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(type, no, pTop, 0);
}
