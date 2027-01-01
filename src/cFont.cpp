#include "cFont.h"
#include "display.h"
#include "moji.h"
#include "libvu0.h"
#include "packet.h"
#include "stageData.h"
#include "Sys.h"

static cFont TheFont;
cFont *Font = &TheFont;

void cFont::systemInit() {
    switch (Sys.m_Language) {
    case cSys::LANGUAGE_JP:
        setTextureAddr(FONT_KIND_0, SearchData(Sys.m_pSysData, "MST", 0), SearchData(Sys.m_pSysData, "MSA", 0));
        setTextureAddr(FONT_KIND_1, SearchData(Sys.m_pSysData, "MST", 1), SearchData(Sys.m_pSysData, "MSA", 1));
        setTextureAddr(FONT_KIND_4, SearchData(Sys.m_pSysData, "MST", 2), SearchData(Sys.m_pSysData, "MSA", 2));
        break;
    case cSys::LANGUAGE_US:
    case cSys::LANGUAGE_EN:
    case cSys::LANGUAGE_FR:
    case cSys::LANGUAGE_GE:
    case cSys::LANGUAGE_IT:
    case cSys::LANGUAGE_SP:
        setTextureAddr(FONT_KIND_0, SearchData(Sys.m_pSysData, "MST", 0), SearchData(Sys.m_pSysData, "MSA", 0));
        setTextureAddr(FONT_KIND_4, SearchData(Sys.m_pSysData, "MST", 0), SearchData(Sys.m_pSysData, "MSA", 1));
        break;
    }
    m_PacketMax = 0;
}

s16 cFont::getWidth(u16 code) {
    if (code == 0) {
        return Sys.m_Language == cSys::LANGUAGE_JP ? SPACE_WIDTH_JP : SPACE_WIDTH;
    }
    FONT_CHAR *pChar = &m_Font[(code & CODE_KIND_MASK) >> CODE_KIND_SHIFT].m_pTable->chars[code & CODE_NO_MASK];
    return pChar->right - pChar->left + 1;
}

s16 cFont::getHeight(u16 code) {
    return m_Font[(code & CODE_KIND_MASK) >> CODE_KIND_SHIFT].m_CellH;
}

s16 cFont::getLetterHeight(u16 code) {
    if (code == 0) {
        return 0;
    }
    FONT_CHAR *pChar = &m_Font[(code & CODE_KIND_MASK) >> CODE_KIND_SHIFT].m_pTable->chars[code & CODE_NO_MASK];
    return m_Font[(code & CODE_KIND_MASK) >> CODE_KIND_SHIFT].m_CellH - pChar->top;
}

u8 cFont::getAttr(u16 code) {
    FONT_CHAR *pChar = &m_Font[(code & CODE_KIND_MASK) >> CODE_KIND_SHIFT].m_pTable->chars[code & CODE_NO_MASK];
    return pChar->attr;
}

void cFont::roomInit() {
    setTextureAddr(FONT_KIND_ROOM, SearchData(Sys.m_pRoomData, "MST", Sys.m_Language), SearchData(Sys.m_pRoomData, "MSA", Sys.m_Language));
}

void cFont::setTextureAddr(eFontKind kind, u32 *pTexData, u32 *pTableData) {
    TEX_PACK *pTex = (TEX_PACK *)pTexData;
    FONT_TABLE *pTable = (FONT_TABLE *)pTableData;
    if (!pTex) {
        return;
    }
    if (!pTable) {
        return;
    }
    if (pTable->num == 0 || pTable->w == 0 || pTable->h == 0 || pTable->cellW == 0 || pTable->cellH == 0) {
        return;
    }
    if (pTex->num == 0 || pTex->w == 0 || pTex->h == 0 || pTex->ofsImage == 0 || pTex->ofsClut == 0) {
        return;
    }
    m_Font[kind].m_pTex = pTex;
    m_Font[kind].m_pTable = pTable;
    m_Font[kind].m_W = pTable->w;
    m_Font[kind].m_H = pTable->h;
    m_Font[kind].m_CellW = pTable->cellW;
    m_Font[kind].m_CellH = pTable->cellH;
    if (!(pTex->num & TEX_PACK::READY)) {
        u8 *pBase = (u8 *)pTex + pTex->ofsImage;
        TEX_PACK::TRANS *pTrans;
        u32 i;
        for (i = 0, pTrans = (TEX_PACK::TRANS *)pBase; i < pTex->imageNum; i++) {
            pTrans->addr += (u32)pBase;
            pTrans++;
        }
        pTrans = (TEX_PACK::TRANS *)((u8 *)pTex + pTex->ofsClut);
        pBase = (u8 *)pTrans;
        for (i = 0; i < pTex->clutNum; i++) {
            pTrans->addr += (u32)pBase;
            pTrans++;
        }
        pTex->num |= TEX_PACK::READY;
    }
}

void cFont::move() {
    resetPacket();
    Moji_size_set(0, 0);
    printf(40, 300, 0, 6, "FONT USED  : 0x%08x", m_PacketMax);
}

void cFont::setParam(u32 color, u16 a, f32 x, f32 y, f32 z, eOtType type, u32 no) {
    field_0x2a074 = color;
    field_0x2a078 = a;
    field_0x2a07c = field_0x2a080 = x;
    field_0x2a084 = y;
    field_0x2a088 = z;
    setOtType(type);
    setOtNo(no);
}

void cFont::resetPacket() {
    m_pPacket = m_Packet[Sys.m_FrameNo & 1];
    m_pPacketEnd = m_Packet[Sys.m_FrameNo & 1] + PACKET_SIZE;
}

void *cFont::allocPacket(u32 size) {
    u8 *pPacket = m_pPacket;
    u8 *pNext = pPacket + size;
    if (pNext >= m_pPacketEnd) {
        m_pPacket = m_pPacketEnd;
        return 0;
    }
    m_pPacket = pNext;
    u32 used = pNext - m_Packet[Sys.m_FrameNo & 1];
    if (used > m_PacketMax) {
        m_PacketMax = used;
    }
    return pPacket;
}

void cFont::startPacket() {
    m_pPacketStart = m_pPacket = (u8 *)(((u32)m_pPacket + 15) & ~15);
    m_Kind = FONT_KIND_NUM;
}

/* a quadword that is copied at once */
struct PACKET_QUAD {
    union {
        u32 w[4];
        u64 d[2];
    };
} __attribute__((aligned(16)));

void cFont::setTexture(u32 kind) {
    /* a picture or its palette goes to the GS; the start comes from the file, the pixels are taken from there */
    struct LOAD_PACKET {
        PACKET_TAG tag;
        PACKET_QUAD head[5]; /* a tag for the GIF, BITBLTBUF, TRXPOS, TRXREG, TRXDIR */
        PACKET_TAG image;
        PACKET_TAG flushTag;
        u64 flushGif[2];
        PACKET_REG texflush;
    };
    struct TEXTURE_PACKET {
        LOAD_PACKET image;
        LOAD_PACKET clut;
        PACKET_HEAD head;
        PACKET_REG texflush;
        PACKET_REG alpha;
        PACKET_REG test;
        PACKET_REG clamp;
        PACKET_REG tex0;
        PACKET_REG tex1;
    };
    TEXTURE_PACKET *pPacket = (TEXTURE_PACKET *)allocPacket(sizeof(TEXTURE_PACKET));
    if (!pPacket) {
        return;
    }
    TEX_PACK *pTex = m_Font[kind].m_pTex;
    TEX_PACK::TRANS *pImage = (TEX_PACK::TRANS *)((u8 *)pTex + pTex->ofsImage);
    TEX_PACK::TRANS *pClut = (TEX_PACK::TRANS *)((u8 *)pTex + pTex->ofsClut);
    PACKET_QUAD *pData;

    pData = (PACKET_QUAD *)pImage->addr;
    pPacket->image.tag.dma = DMA_TAG_CNT | 5;
    pPacket->image.tag.vif[0] = VIF1_FLUSH;
    pPacket->image.tag.vif[1] = VIF1_DIRECT | 5;
    pPacket->image.head[0] = pData[0];
    pPacket->image.head[0].d[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->image.head[1] = pData[1];
    pPacket->image.head[1].w[1] += TEXTURE_ADDR;
    pPacket->image.head[2] = pData[2];
    pPacket->image.head[3] = pData[3];
    pPacket->image.head[4] = pData[4];
    pPacket->image.image.dma = DMA_TAG_REF | ((pData[5].w[0] & 0x7FFF) + 1) | (u64)((u32)&pData[5] & 0x0FFFFFFF) << 32;
    pPacket->image.image.vif[0] = VIF1_FLUSH;
    pPacket->image.image.vif[1] = VIF1_DIRECT | ((pData[5].w[0] & 0x7FFF) + 1);
    pPacket->image.flushTag.dma = DMA_TAG_CNT | 2;
    pPacket->image.flushTag.vif[0] = VIF1_NOP;
    pPacket->image.flushTag.vif[1] = VIF1_DIRECT | 2;
    pPacket->image.flushGif[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->image.flushGif[1] = SCE_GIF_PACKED_AD;
    pPacket->image.texflush.set(0xFF, SCE_GS_TEXFLUSH);

    pData = (PACKET_QUAD *)pClut->addr;
    pPacket->clut.tag.dma = DMA_TAG_CNT | 5;
    pPacket->clut.tag.vif[0] = VIF1_FLUSH;
    pPacket->clut.tag.vif[1] = VIF1_DIRECT | 5;
    pPacket->clut.head[0] = pData[0];
    pPacket->clut.head[0].d[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->clut.head[1] = pData[1];
    pPacket->clut.head[1].w[1] = CLUT_ADDR;
    pPacket->clut.head[2] = pData[2];
    pPacket->clut.head[3] = pData[3];
    pPacket->clut.head[4] = pData[4];
    pPacket->clut.image.dma = DMA_TAG_REF | ((pData[5].w[0] & 0x7FFF) + 1) | (u64)((u32)&pData[5] & 0x0FFFFFFF) << 32;
    pPacket->clut.image.vif[0] = VIF1_FLUSH;
    pPacket->clut.image.vif[1] = VIF1_DIRECT | ((pData[5].w[0] & 0x7FFF) + 1);
    pPacket->clut.flushTag.dma = DMA_TAG_CNT | 2;
    pPacket->clut.flushTag.vif[0] = VIF1_NOP;
    pPacket->clut.flushTag.vif[1] = VIF1_DIRECT | 2;
    pPacket->clut.flushGif[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->clut.flushGif[1] = SCE_GIF_PACKED_AD;
    pPacket->clut.texflush.set(0xFF, SCE_GS_TEXFLUSH);

    sceGsTex0 tex0 = pTex->tex[0].tex0;
    tex0.TBP0 += TEXTURE_ADDR;
    tex0.CBP = CLUT_ADDR;
    tex0.TCC = 1;
    pPacket->head.dma = DMA_TAG_CNT | 7;
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | 7;
    pPacket->head.gif = SCE_GIF_SET_TAG(6, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->texflush.set(0xFF, SCE_GS_TEXFLUSH);
    pPacket->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    pPacket->test.set(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
    pPacket->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
    pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0), SCE_GS_TEX1_1);
    m_Kind = kind;
}

void cFont::setColor(u32 color) {
    struct COLOR_PACKET {
        PACKET_HEAD head;
        PACKET_REG rgbaq;
    };
    COLOR_PACKET *pPacket = (COLOR_PACKET *)allocPacket(sizeof(COLOR_PACKET));
    if (pPacket) {
        f32 q = 1.0f;
        pPacket->head.setDma(2);
        pPacket->head.setGif(SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
        pPacket->rgbaq.set(SCE_GS_SET_RGBAQ(color & 0xFF, color >> 8 & 0xFF, color >> 16 & 0xFF, color >> 24 & 0xFF, *(u32 *)&q), SCE_GS_RGBAQ);
    }
}

u16 cFont::draw(u16 code, f32 x, f32 y, f32 z) {
    struct CHAR_PACKET {
        PACKET_HEAD head;
        PACKET_REG tex0;
        PACKET_REG tex1;
        u64 gif;
        u64 gifRegs;
        PACKET_REG uv0;
        PACKET_REG xyz0;
        PACKET_REG uv1;
        PACKET_REG xyz1;
    };
    u32 kind = (code & CODE_KIND_MASK) >> CODE_KIND_SHIFT;
    if (m_Kind != kind) {
        setTexture(kind);
    }
    CHAR_PACKET *pPacket = (CHAR_PACKET *)allocPacket(sizeof(CHAR_PACKET));
    u32 no = code & CODE_NO_MASK;
    if (!pPacket) {
        return 0;
    }
    sceGsTex0 tex0 = m_Font[m_Kind].m_pTex->tex[0].tex0;
    tex0.TBP0 += TEXTURE_ADDR;
    tex0.CBP = CLUT_ADDR + (no & 1); /* two letters share a cell */
    tex0.TCC = 1;
    FONT_CHAR *pChar = &m_Font[kind].m_pTable->chars[no];
    pPacket->head.setDma(8);
    pPacket->head.setGif(SCE_GIF_SET_TAG(2, 0, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
    pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    u32 cellW = m_Font[kind].m_CellW;
    u32 cellH = m_Font[kind].m_CellH;
    u32 num = m_Font[kind].m_W / cellW;
    u32 width = getWidth(code);
    u32 u0 = (no >> 1) % num * cellW + pChar->left;
    u32 v0 = (no >> 1) / num * cellH;
    u32 u1 = u0 + width;
    u32 v1 = v0 + cellH;
    f32 w = width * m_ScaleX;
    f32 h = cellH * m_ScaleY;
    if (m_Align & ALIGN_LEFT) {
    } else if (m_Align & ALIGN_CENTER) {
        x -= w * 0.5f;
    } else if (m_Align & ALIGN_RIGHT) {
        x -= w;
    }
    if (m_Align & ALIGN_TOP) {
    } else if (m_Align & ALIGN_MIDDLE) {
        y -= h * 0.5f;
    } else if (m_Align & ALIGN_BOTTOM) {
        y -= h;
    }
    f32 x1 = x + w;
    f32 y1 = y + h;
    f32 scale = DISPLAY_H / 448.0f;
    y *= scale;
    y1 *= scale;
    f32 pos0[4];
    f32 pos1[4];
    int xyz0[4];
    int xyz1[4];
    pPacket->gif = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST, SCE_GIF_PACKED, 1);
    pPacket->gifRegs = SCE_GIF_PACKED_AD;
    pos0[0] = x;
    pos0[1] = y;
    pos0[2] = z;
    pos0[3] = 1.0f;
    pos1[0] = x1;
    pos1[1] = y1;
    pos1[2] = z;
    pos1[3] = 1.0f;
    sceVu0FTOI4Vector(xyz0, pos0);
    sceVu0FTOI4Vector(xyz1, pos1);
    xyz0[0] += (0x800 - DISPLAY_W / 2) << 4;
    xyz0[1] += DISPLAY_TOP << 4;
    xyz1[0] += (0x800 - DISPLAY_W / 2) << 4;
    xyz1[1] += DISPLAY_TOP << 4;
    pPacket->uv0.set((u64)(u0 * 16 + 8) | (u64)(v0 * 16 + 8) << 16, SCE_GS_UV);
    pPacket->xyz0.set(SCE_GS_SET_XYZ(xyz0[0], xyz0[1], xyz0[2] >> 4), SCE_GS_XYZ3);
    pPacket->uv1.set((u64)(u1 * 16 + 8) | (u64)(v1 * 16 + 8) << 16, SCE_GS_UV);
    pPacket->xyz1.set(SCE_GS_SET_XYZ(xyz1[0], xyz1[1], xyz1[2] >> 4), SCE_GS_XYZ2);
    return (u16)(width * m_ScaleX);
}

void cFont::setOtType(eOtType type) {
    m_OtType = type;
    setOtNo(OT_NO_AUTO);
}

void cFont::setOtNo(u32 no) {
    if (no == OT_NO_AUTO) {
        switch (m_OtType) {
        default:
            m_OtNo = 1;
            break;
        case OT_TYPE_4:
            m_OtNo = 2;
            break;
        case OT_TYPE_6:
            m_OtNo = 2;
            break;
        }
    } else {
        m_OtNo = no;
    }
}

void cFont::endPacket() {
    PACKET_TAG *pTag = (PACKET_TAG *)allocPacket(sizeof(PACKET_TAG));
    if (pTag) {
        pTag->dma = DMA_TAG_END;
        pTag->vif[0] = VIF1_FLUSH;
        pTag->vif[1] = VIF1_NOP;
        OtManager.add(m_OtType, m_OtNo, m_pPacketStart, pTag);
    }
}
