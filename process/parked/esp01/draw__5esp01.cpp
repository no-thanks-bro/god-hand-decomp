/* draw__5esp01: 95.2%, 721 instructions for 723, same blocks, calls and frame; the names of the members are in espWork.h.
   Needs in front of it:
     static sceVu0IVECTOR s_Corner[4];   the place of each corner on the screen, 0x61b500 (.bss of this file)
     inline bool isFlagClear(int flag, int bit) { return (flag & bit) == 0; }   gives `and; sltiu 1` for ZBUF; written out it becomes `sra 19; xori` or movn
   Open: 1. m_FadeWidth: the game has `lbu $v0; daddu $a2, $v0` and adds with $v0, ours has one register $a0. int, u8, s16, f32, before or behind nearEnd, as a parameter
   of an inline: no change. 2. `abs.s` stands behind the conversion of width in ours; an own inline puts it right but adds `nop; nop` in front of div.s. 3. a `nop` in front of
   the loop over the corners. The rest are registers of the two.
   Proven: the packet is written through a u64 pointer (setPacketReg, setGifTag), not through PACKET_REG: as members of a structure the loads of globals move in front of the stores;
   perhaps also what is wrong in espStrip::Trans. setAlphaReg gets the same pointer.
   esp22 (0x2f34b0), esp18 (0x2f02b8), esp07 and esp08 have the same head and packet: copy this. */
#include "esp01.h"
#include "cObj.h"
#include "display.h"
#include "gp.h"
#include "math.h"
#include "packet.h"
#include "texture.h"

void esp01::draw() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(FLAG_OWN_ALPHA)) {
        return;
    }
    int z;
    {
        int isScaled = 0;
        cVec scale;
        if (isControlled() == 1 && m_pControl->m_Flag & 1) {
            isScaled = 1;
            scale = getLocalScale();
            cVec next = scale;
            next *= m_pControl->m_Scale;
            setLocalScale(next);
        }
        if (!(m_Flag & FLAG_DEPTH)) {
            z = calcCornerFlat(s_Corner);
        } else {
            z = calcCorner(s_Corner);
        }
        if (isScaled == 1) {
            setLocalScale(scale);
        }
    }
    if (z < 0) {
        return;
    }
    f32 rate = 1.0f;
    int nearEnd = (m_NearFade + m_FadeWidth) * 2;
    int width = m_FadeWidth;
    if (m_NearFade) {
        if (z < m_NearFade * 2) {
            return;
        }
        if (z < nearEnd) {
            rate = (f32)(z - m_NearFade * 2) / (f32)(width * 2);
        }
    }
    int farStart = (m_FarFade - width) * 2;
    if (m_FarFade) {
        if (z > m_FarFade * 2) {
            return;
        }
        if (z > farStart) {
            rate = fabsf(z - m_FarFade * 2) / (width * 2);
        }
    }
    if (m_VanishFrame) {
        rate *= (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    if (isControlled() == 1 && (m_pControl->m_Flag >> 1) & 1) {
        rate *= m_pControl->m_Alpha;
    }
    int type = 1;
    if (field_0x101 >= 3) {
        type = 2;
    }
    int texNo = cVram_work.load(m_pTim2, type);
    int texW;
    int texH;
    getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1], &texW, &texH);
    f32 du = (f32)(texW / m_PatCols) / (f32)texW;
    f32 dv = (f32)(texH / m_PatRows) / (f32)texH;
    f32 u = (f32)(m_PatPicNo % m_PatCols) * du;
    f32 v = (f32)(m_PatPicNo / m_PatCols) * dv;
    if (m_Flag & FLAG_FLIP_S) {
        u += du;
        du = -du;
    }
    if (m_Flag & FLAG_FLIP_T) {
        v += dv;
        dv = -dv;
    }
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    int r = (u8)color.r;
    int g = (u8)color.g;
    int b = (u8)color.b;
    int a = (u8)color.a;
    u8 cornerR[4];
    u8 cornerG[4];
    u8 cornerB[4];
    u8 cornerA[4];
    for (int i = 0; i < 4; i++) {
        cornerR[i] = (int)(r * m_CornerRate[i]);
        cornerG[i] = (int)(g * m_CornerRate[i]);
        cornerB[i] = (int)(b * m_CornerRate[i]);
        if (m_IsCornerAlpha) {
            cornerA[i] = (int)(a * m_CornerRate[i]);
        } else {
            cornerA[i] = a;
        }
    }
    PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc(0x180);
    if (!pPacket) {
        return;
    }
    pPacket->dma = DMA_TAG_CNT | 0x17;
    pPacket->vif[1] = VIF1_DIRECT | 0x17;
    pPacket->vif[0] = VIF1_NOP;
    g_pEspGifTag = 0;
    u64 *pReg = &pPacket->gif;
    setGifTag(pReg, SCE_GIF_SET_TAG(6, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    pReg += 2;
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_1000) {
        setPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    } else {
        setPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000), SCE_GS_FRAME_1);
    }
    pReg += 2;
    setPacketReg(pReg, 0, SCE_GS_CLAMP_1);
    pReg += 2;
    if (m_Flag & 0x1000 || field_0x101 == 4) {
        setPacketReg(pReg, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    } else {
        setPacketReg(pReg, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    }
    pReg += 2;
    bool isMasked = isFlagClear(m_Flag, 0x80000);
    setPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, isMasked), SCE_GS_ZBUF_1);
    pReg += 2;
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    setPacketReg(pReg, cVram_work.getTex0(texNo), SCE_GS_TEX0_1);
    pReg += 2;
    closeGifTag();
    setGifTag(pReg, SCE_GIF_SET_TAG(12, 1, 0, 0, SCE_GIF_PACKED, 1));
    pReg += 2;
    setPacketSt(pReg, u * g_EspCornerQ[0], v * g_EspCornerQ[0]);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_RGBAQ(cornerR[0], cornerG[0], cornerB[0], cornerA[0], *(u32 *)&g_EspCornerQ[0]), SCE_GS_RGBAQ);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[0][0], s_Corner[0][1], s_Corner[0][2] >> 4), SCE_GS_XYZ2);
    pReg += 2;
    setPacketSt(pReg, (u + du) * g_EspCornerQ[1], v * g_EspCornerQ[1]);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_RGBAQ(cornerR[1], cornerG[1], cornerB[1], cornerA[1], *(u32 *)&g_EspCornerQ[1]), SCE_GS_RGBAQ);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[1][0], s_Corner[1][1], s_Corner[1][2] >> 4), SCE_GS_XYZ2);
    pReg += 2;
    setPacketSt(pReg, u * g_EspCornerQ[2], (v + dv) * g_EspCornerQ[2]);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_RGBAQ(cornerR[2], cornerG[2], cornerB[2], cornerA[2], *(u32 *)&g_EspCornerQ[2]), SCE_GS_RGBAQ);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[2][0], s_Corner[2][1], s_Corner[2][2] >> 4), SCE_GS_XYZ2);
    pReg += 2;
    setPacketSt(pReg, (u + du) * g_EspCornerQ[3], (v + dv) * g_EspCornerQ[3]);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_RGBAQ(cornerR[3], cornerG[3], cornerB[3], cornerA[3], *(u32 *)&g_EspCornerQ[3]), SCE_GS_RGBAQ);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[3][0], s_Corner[3][1], s_Corner[3][2] >> 4), SCE_GS_XYZ2);
    pReg += 2;
    closeGifTag();
    setGifTag(pReg, SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1));
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 0), SCE_GS_ZBUF_1);
    pReg += 2;
    setPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
